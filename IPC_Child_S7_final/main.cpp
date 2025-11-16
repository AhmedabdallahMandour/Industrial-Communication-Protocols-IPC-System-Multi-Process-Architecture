#include "CompleteS7.h"

int main(int argc, char* argv[])
{
    // Step 1: Set thread priority to highest
    HANDLE threadHandle = GetCurrentThread();
    if (!SetThreadPriority(threadHandle, THREAD_PRIORITY_HIGHEST)) {
        cerr << "Failed to set thread priority" << endl;
        return -1;
    }

    // Step 2: Check if the required arguments are provided
    if (argc < 3) {
        std::cerr << "Usage: IPC_Child <parameter>" << std::endl;
        return 1;
    }

    // Step 3: Initialize shared memory and event names
    shmConfigName = argv[1];
    childId = argv[2];
    shmDiagName = argv[3];

    std::wstring shmConfigNameW(shmConfigName.begin(), shmConfigName.end());
    std::wstring shmDiagNameW(shmDiagName.begin(), shmDiagName.end());
    std::wstring childIdW(childId.begin(), childId.end());

    std::wstring SHMNameW = L"Global\\MySharedMemoryS7" + childIdW;
    std::wstring EventStartW = L"Global\\MyEventStartS7" + childIdW;
    std::wstring EventEndW = L"Global\\MyEventEndS7" + childIdW;
    std::wstring EventAckW = L"Global\\MyEventAckS7" + childIdW;

    // Define global constant pointers for shared memory names
    SHM_NAME = (LPCWSTR)SHMNameW.c_str();
    S7_EVENT_START = (LPCWSTR)EventStartW.c_str();
    S7_EVENT_END = (LPCWSTR)EventEndW.c_str();
    S7_EVENT_ACK = (LPCWSTR)EventAckW.c_str();

    // Step 4: Open file mapping for shared configuration data
    hMapFileConfig = OpenFileMapping(FILE_MAP_ALL_ACCESS, FALSE, (LPCWSTR)shmConfigNameW.c_str());
    if (hMapFileConfig == NULL) {
        std::cerr << "Could not open file mapping object (" << GetLastError() << ")" << std::endl;
        return -1;
    }

    // Step 5: Map the shared configuration memory to address space
    sharedDataConfig = (byte*)MapViewOfFile(hMapFileConfig, FILE_MAP_ALL_ACCESS, 0, 0, SHM_SIZE_CONFIG);
    if (sharedDataConfig == NULL) {
        std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
        CloseHandle(hMapFileConfig);
        return -1;
    }

    // Step 6: Read and parse the JSON string from shared memory
    std::string jsonString(reinterpret_cast<char*>(sharedDataConfig)); // Read as string
    json jsonData;
    try {
        jsonData = json::parse(jsonString);  // Parse JSON string into JSON object
    }
    catch (const json::parse_error& e) {
        std::cerr << "JSON parse error (Config): " << e.what() << std::endl;
    }

    // Step 7: Cleanup after reading JSON
    UnmapViewOfFile(sharedDataConfig);
    CloseHandle(hMapFileConfig);

    // Extract servers and operations from parsed JSON
    serJson = jsonData["servers"];
    opJson = jsonData["operations"];

    // Step 8: Initialize diagnostic queue
    diagQueuep = new SharedMemoryQueue(shmDiagNameW, 0);
    if (diagQueuep->hasError()) return -1; // Exit if shared memory setup failed

    // Step 9: Create a thread to sync with the parent
    thread t1(syncWithTheParent);
    Sleep(100);
    // Step 10: Initialize server names and IPs from JSON data
    serverNames = new std::string[serJson.size()];
    serverIps = new std::string[serJson.size()];
    s7_init_umaps_json(serJson, opJson, &serverIps, &serverNames);

    // Step 11: Validate server configuration and operations
    vector<string> s7_invalidConfig_ServerKeys = s7_is_valid_umapServerConfig();
    vector<string> s7_invalidConfig_OperationsKeys = s7_is_valid_umapServerOperation();
    if (s7_invalidConfig_ServerKeys.size() > 0 || s7_invalidConfig_OperationsKeys.size() > 0) {
        cout << "Validation error" << endl;
        return -1;
    }

    // Step 12: Initialize servers and connect them
    s7_init_servers_and_connect_json(serJson);
    s7_init_operations_json(opJson);
    sharedData[SHM_DIAG_MASTER_CONN_STATUS_INDEX] = MASTER_CONNECTED;
    readyToOperate = true;

    // Log process start
    diagLogJson("Process ID" + childId, "Process Started");

    // Step 13: Create thread to monitor server connections
    thread t2(watchServersConnection, ALL_SERVERS);
    // Cyclic requests handling (Processing loop)
    byte previousProcessStatus = S7_GetByteAt(sharedData, SHM_DIAG_PROCESS_CONTROL_INDEX);
    bool exitFlag = false;
    while (!exitFlag) {
        switch (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX]) {
        case PROCESS_CONTROL_START:
            if (readyToOperate) {
                updateOperationsStartState();
                s7_client_all_operations_modes_async(READ_WRITE);
            }
            if (previousProcessStatus == PROCESS_CONTROL_STOP) {
                previousProcessStatus = PROCESS_CONTROL_START;
                std::lock_guard<std::mutex> guard(myMutex);
                diagLogJson("Process ID"+ childId, "Process Restarted");
            }
            break;
        case PROCESS_CONTROL_STOP:
            readyToOperate = false;
            if (previousProcessStatus == PROCESS_CONTROL_START) {
                previousProcessStatus = PROCESS_CONTROL_STOP;
                std::lock_guard<std::mutex> guard(myMutex);
                diagLogJson("Process ID" + childId, "Process Stopped");
            }
            break;
        case PROCESS_CONTROL_RECONFIG:
        {
            readyToOperate = false;
            previousProcessStatus = PROCESS_CONTROL_STOP;
            std::lock_guard<std::mutex> guard(myMutex);
            diagLogJson("Process ID" + childId, "Process Reconfigured");
            exitFlag = true;
        }
            break;
        case PROCESS_CONTROL_TERMINATE:
        {
            std::lock_guard<std::mutex> guard(myMutex);
            diagLogJson("Process ID" + childId, "Process Terminated");
            exitFlag = true;
        }
        break;
        default:
            std::cerr << "Unsupported Process control flag " << sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] << std::endl;
            break;
        }
    }

    // Cleanup and close resources
    s7_disconnect_servers_and_remove_json(serJson);
    t1.detach(); // Detach thread 1 to clean up handles
    t2.detach(); // Detach thread 2 to clean up handles

    SetEvent(startEvent);
    SetEvent(endEvent);

    // Close handles
    CloseHandle(startEvent);
    CloseHandle(endEvent);
    CloseHandle(ackEvent);
    UnmapViewOfFile(sharedData);
    UnmapViewOfFile(sharedDataConfig);
    CloseHandle(hMapFile);
    CloseHandle(hMapFileConfig);
    delete diagQueuep;

    // Clean up allocated memory
    delete[] serverNames;
    delete[] serverIps;

    return 0;
}

/// @brief Synchronizes with the parent process.
void syncWithTheParent() {
    // Define the shared memory size

    // Set the current thread's priority to the highest
    HANDLE threadHandle = GetCurrentThread();
    if (!SetThreadPriority(threadHandle, THREAD_PRIORITY_HIGHEST)) {
        cerr << "Failed to set thread priority" << endl;
        return;
    }

    // Open the memory-mapped file for shared data using the defined shared memory name
    hMapFile = OpenFileMapping(
        FILE_MAP_ALL_ACCESS,    // Read/write access
        FALSE,                  // Do not inherit the name
        SHM_NAME);              // Name of the mapping object

    // Check if file mapping is successful, otherwise print the error
    if (hMapFile == NULL) {
        std::cerr << "Could not open file mapping object (" << GetLastError() << ")" << std::endl;
        return;
    }

    // Map the file into the address space of the process
    sharedData = (byte*)MapViewOfFile(
        hMapFile,               // Handle to the mapped object
        FILE_MAP_ALL_ACCESS,    // Read/write permission
        0,
        0,
        SHM_SIZE);

    // If mapping fails, print error and clean up
    if (sharedData == NULL) {
        std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
        CloseHandle(hMapFile);
        CloseHandle(hMapFileConfig);
        delete diagQueuep;
        return;
    }

    // Open event objects for synchronization (Start, End, Acknowledgment)
    startEvent = OpenEvent(EVENT_MODIFY_STATE | SYNCHRONIZE, FALSE, S7_EVENT_START);
    if (startEvent == NULL) {
        std::cerr << "Could not open event object (" << GetLastError() << ")" << std::endl;
        UnmapViewOfFile(sharedData);
        CloseHandle(hMapFile);
        UnmapViewOfFile(sharedDataConfig);
        CloseHandle(hMapFileConfig);
        delete diagQueuep;
        return;
    }

    endEvent = OpenEvent(EVENT_MODIFY_STATE | SYNCHRONIZE, FALSE, S7_EVENT_END);
    if (endEvent == NULL) {
        std::cerr << "Could not open event object (" << GetLastError() << ")" << std::endl;
        CloseHandle(startEvent);
        UnmapViewOfFile(sharedData);
        CloseHandle(hMapFile);
        UnmapViewOfFile(sharedDataConfig);
        CloseHandle(hMapFileConfig);
        delete diagQueuep;
        return;
    }

    ackEvent = OpenEvent(EVENT_MODIFY_STATE | SYNCHRONIZE, FALSE, S7_EVENT_ACK);
    if (ackEvent == NULL) {
        std::cerr << "Could not open event object (" << GetLastError() << ")" << std::endl;
        CloseHandle(startEvent);
        CloseHandle(endEvent);
        UnmapViewOfFile(sharedData);
        CloseHandle(hMapFile);
        UnmapViewOfFile(sharedDataConfig);
        CloseHandle(hMapFileConfig);
        delete diagQueuep;
        return;
    }
    S7_SetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE, 0);
    S7_SetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL_SIZE, 0);

    // Set the start event to signal readiness
    SetEvent(startEvent);

    // Variables to manage data reading and writing operations
    long index = 0;
    uint8_t dataTypeReq = 0;
    uint8_t ReadWriteReq = 0;
    long noOfValues = 0;

    // Union type to handle different data types for read/write operations
    typedef union {
        int32_t int32_val;
        uint16_t uint16_val;
        int16_t int16_val;
        uint8_t uint8_val;
        float float_val;
    } multi_t;

    multi_t Value = { 0 };

    // Loop to check and handle the process control command
    while (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] != PROCESS_CONTROL_TERMINATE) {

        // Wait for acknowledgment signal (with timeout)
        WaitForSingleObject(ackEvent, 1000); // should be INFINITE
        ResetEvent(ackEvent);

        // Read control data from shared memory
        index = S7_GetDIntAt(sharedData, 0);
        dataTypeReq = S7_GetByteAt(sharedData, 4);
        ReadWriteReq = S7_GetByteAt(sharedData, 5); // 0 ==> read, 1 ==> write
        noOfValues = S7_GetDIntAt(sharedData, 6);

        // Process data based on read/write request and data type
        switch (ReadWriteReq) {
        case WRITE:
            // Handle writing different data types
            switch (dataTypeReq) {
            case PLC_DATA_TYPE_DINT:
                for (int i = 0; i < noOfValues; i++) {
                    // Read 32-bit integers and store them
                    Value.int32_val = S7_GetDIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 4));
                    s7_int32_myData[index + i].store(Value.int32_val);
                }
                break;
            case PLC_DATA_TYPE_UINT:
                for (int i = 0; i < noOfValues; i++) {
                    // Read unsigned 16-bit integers and store them
                    Value.uint16_val = S7_GetUIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2));
                    s7_uint16_myData[index + i].store(Value.uint16_val);
                }
                break;
            case PLC_DATA_TYPE_INT:
                for (int i = 0; i < noOfValues; i++) {
                    // Read signed 16-bit integers and store them
                    Value.int16_val = S7_GetIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2));
                    s7_int16_myData[index + i].store(Value.int16_val);
                }
                break;
            case PLC_DATA_TYPE_BYTE:
            case PLC_DATA_TYPE_BOOLEAN:
                for (int i = 0; i < noOfValues; i++) {
                    // Read 8-bit bytes and store them
                    Value.uint8_val = S7_GetByteAt(sharedData, SHM_VALUE_START_INDEX + i);
                    s7_uint8_myData[index + i].store(Value.uint8_val);
                }
                break;
            case PLC_DATA_TYPE_REAL:
                for (int i = 0; i < noOfValues; i++) {
                    // Read 32-bit floating point values and store them
                    Value.float_val = S7_GetRealAt(sharedData, SHM_VALUE_START_INDEX + (i * 4));
                    s7_float_myData[index + i].store(Value.float_val);
                }
                break;
            default:
                std::cerr << "Unsupported dataTypeReq for WRITE area " << dataTypeReq << std::endl;
                break;
            }
            break;
        case READ:
            // Handle reading different data types
            switch (dataTypeReq) {
            case PLC_DATA_TYPE_DINT:
                for (int i = 0; i < noOfValues; i++) {
                    // Read 32-bit integers and set them in shared memory
                    Value.int32_val = s7_int32_myData[index + i].load();
                    S7_SetDIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 4), Value.int32_val);
                }
                break;
            case PLC_DATA_TYPE_UINT:
                for (int i = 0; i < noOfValues; i++) {
                    // Read unsigned 16-bit integers and set them in shared memory
                    Value.uint16_val = s7_uint16_myData[index + i].load();
                    S7_SetUIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2), Value.uint16_val);
                }
                break;
            case PLC_DATA_TYPE_INT:
                for (int i = 0; i < noOfValues; i++) {
                    // Read signed 16-bit integers and set them in shared memory
                    Value.int16_val = s7_int16_myData[index + i].load();
                    S7_SetIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2), Value.int16_val);
                }
                break;
            case PLC_DATA_TYPE_BYTE:
            case PLC_DATA_TYPE_BOOLEAN:
                for (int i = 0; i < noOfValues; i++) {
                    // Read 8-bit bytes and set them in shared memory
                    Value.uint8_val = s7_uint8_myData[index + i].load();
                    S7_SetByteAt(sharedData, SHM_VALUE_START_INDEX + i, Value.uint8_val);
                }
                break;
            case PLC_DATA_TYPE_REAL:
                for (int i = 0; i < noOfValues; i++) {
                    // Read 32-bit floating point values and set them in shared memory
                    Value.float_val = s7_float_myData[index + i].load();
                    S7_SetRealAt(sharedData, SHM_VALUE_START_INDEX + (i * 4), Value.float_val);
                }
                break;
            default:
                std::cerr << "Unsupported dataTypeReq for READ area " << dataTypeReq << std::endl;
                break;
            }
            break;
        default:
            std::cerr << "Unsupported ReadWriteReq " << ReadWriteReq << std::endl;
            break;
        }

        // Set the end event to signal completion of the operation
        SetEvent(endEvent);
    }
}

/// @brief Updates the start state of operations.
void updateOperationsStartState() {
    for (const auto& key_operation : s7_umapServerOperation) {

        // Update operation_start state based on different modes
        switch (key_operation.second.operation_mode) {
        case MODE_REPEAT_CONTINUOUS:
            // If the mode is continuous, the operation will always start
            s7_umapServerOperation[key_operation.first].operation_start = 1;
            break;
        case MODE_REPEAT_CYCLIC:
        {
            // If the mode is cyclic, check if the required cyclic time has passed
            auto now_time = std::chrono::high_resolution_clock::now();
            auto previous_time = key_operation.second.current_time;
            if (key_operation.second.cyclic_time <= std::chrono::duration_cast<std::chrono::milliseconds>(now_time - previous_time).count()) {
                // If the cyclic time has passed, update current_time and set operation_start to 1
                s7_umapServerOperation[key_operation.first].current_time = now_time;
                s7_umapServerOperation[key_operation.first].operation_start = 1;
            }
            else {
                // Otherwise, operation_start remains 0
                s7_umapServerOperation[key_operation.first].operation_start = 0;
            }
        }
        break;
        case MODE_SYNC_WITH_PARENT:
        {
            // If the mode is sync with parent, check the boolean value change in shared data
            bool current_state = (sharedData[(key_operation.second.on_change_bool_index / 8)] >> (key_operation.second.on_change_bool_index % 8)) & 0x01;
            bool previous_state = key_operation.second.on_change_bool_value;
            // If the state has changed from 0 to 1, start the operation
            if ((current_state == 1) && (previous_state == 0)) {
                s7_umapServerOperation[key_operation.first].operation_start = 1;
            }
            else {
                s7_umapServerOperation[key_operation.first].operation_start = 0;
            }
            s7_umapServerOperation[key_operation.first].on_change_bool_value = current_state;
        }
        break;
        default:
            std::cerr << "Unsupported operation_mode " << key_operation.second.operation_mode << " - operation key: " << key_operation.first << std::endl;
            break;
        }

        // Update operation_start based on the on_write_new_value flag for WRITE operations
        if ((key_operation.second.operation_type == WRITE) && (key_operation.second.on_write_new_value == 1) && (key_operation.second.operation_start == 1)) {
            union {
                int32_t type_int32_t = 0;           // Placeholder to store current value for WRITE operation
                uint16_t type_uint16_t;         // Placeholder for uint16_t data type
                int16_t type_int16_t;           // Placeholder for int16_t data type
                uint8_t type_uint8_t;           // Placeholder for uint8_t data type
                float type_float;               // Placeholder for float data type
            } temp_value;
            s7_umapServerOperation[key_operation.first].operation_start = 0;
            // Loop through all addresses involved in the WRITE operation
            for (int i = 0; i < key_operation.second.no_of_addresses; i++) {
                // Based on data_size, load the appropriate data and check for changes
                switch (key_operation.second.data_size) {
                case PLC_DATA_TYPE_UINT:
                    temp_value.type_uint16_t = s7_uint16_myData[key_operation.second.s7_myData_index + i].load();
                    if (temp_value.type_uint16_t != key_operation.second.current_value[i].type_uint16_t || firstStart) {
                        s7_umapServerOperation[key_operation.first].current_value[i].type_uint16_t = temp_value.type_uint16_t;
                        s7_umapServerOperation[key_operation.first].operation_start = 1;
                    }
                    break;

                case PLC_DATA_TYPE_INT:
                    temp_value.type_int16_t = s7_int16_myData[key_operation.second.s7_myData_index + i].load();
                    if (temp_value.type_int16_t != key_operation.second.current_value[i].type_int16_t || firstStart) {
                        s7_umapServerOperation[key_operation.first].current_value[i].type_int16_t = temp_value.type_int16_t;
                        s7_umapServerOperation[key_operation.first].operation_start = 1;
                    }
                    break;

                case PLC_DATA_TYPE_BYTE:
                case PLC_DATA_TYPE_BOOLEAN:
                    temp_value.type_uint8_t = s7_uint8_myData[key_operation.second.s7_myData_index + i].load();
                    if (temp_value.type_uint8_t != key_operation.second.current_value[i].type_uint8_t || firstStart) {
                        s7_umapServerOperation[key_operation.first].current_value[i].type_uint8_t = temp_value.type_uint8_t;
                        s7_umapServerOperation[key_operation.first].operation_start = 1;
                    }
                    break;

                case PLC_DATA_TYPE_REAL:
                    temp_value.type_float = s7_float_myData[key_operation.second.s7_myData_index + i].load();
                    if (temp_value.type_float != key_operation.second.current_value[i].type_float || firstStart) {
                        s7_umapServerOperation[key_operation.first].current_value[i].type_float = temp_value.type_float;
                        s7_umapServerOperation[key_operation.first].operation_start = 1;
                    }
                    break;

                case PLC_DATA_TYPE_DINT:
                    temp_value.type_int32_t = s7_int32_myData[key_operation.second.s7_myData_index + i].load();
                    if (temp_value.type_int32_t != key_operation.second.current_value[i].type_int32_t || firstStart) {
                        s7_umapServerOperation[key_operation.first].current_value[i].type_int32_t = temp_value.type_int32_t;
                        s7_umapServerOperation[key_operation.first].operation_start = 1;
                    }
                    break;

                default:
                    std::cerr << "Unsupported data_size in on_write_new_value zone " << key_operation.second.data_size << " - operation key: " << key_operation.first << std::endl;
                    // Handle the error case if necessary
                    break;
                }
            }
        }
    }
    firstStart = false; // Reset the first start flag

    diag_operations_execution_control();
}

/// @brief Monitors the server connections.
/// @param mandatory Flag indicating mandatory reconnection.
void watchServersConnection(int mandatory) {
    HANDLE threadHandle = GetCurrentThread();
    // Set the highest thread priority for this operation
    if (!SetThreadPriority(threadHandle, THREAD_PRIORITY_HIGHEST)) {
        cerr << "Failed to set thread priority" << endl;
        return;
    }
    while (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] != PROCESS_CONTROL_TERMINATE) {
        // Perform actions based on the process control flag
        switch (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX]) {
        case PROCESS_CONTROL_START:
            s7_client_reconnect_lost_connection_servers(mandatory);
            s7_client_reconnect_disconnected_servers(mandatory);
            readyToOperate = true;  // Set flag to ready for operation
            break;
        case PROCESS_CONTROL_STOP:
            if (!readyToOperate) {
                s7_disconnect_servers_json(serJson);
            }
            break;
        case PROCESS_CONTROL_RECONFIG:
            readyToOperate = false;  // Set flag to not ready for operation
            break;
        default:
            std::cerr << "Unsupported Process control flag " << sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] << std::endl;
            break;
        }
        updateServersConnctionStatus();  // Update the connection status of the servers
    }
}

/// @brief Updates the status of server connections.
void updateServersConnctionStatus() {
    bool changeFlag = false;
    long connServers = 0, disconnServers = 0, lostConnServers = 0, totalServers = 0;
    string connectedServers = "", disconnectedServers = "", lostConnectionServers = "";

    // Get previous values of connection status for comparison
    long old_connServers = S7_GetDIntAt(sharedData, SHM_DIAG_CONN_SERVERS_INDEX);
    long old_disconnServers = S7_GetDIntAt(sharedData, SHM_DIAG_DISCONN_SERVERS_INDEX);
    long old_lostConnServers = S7_GetDIntAt(sharedData, SHM_DIAG_LOST_CONN_SERVERS_INDEX);
    long old_totalServers = S7_GetDIntAt(sharedData, SHM_DIAG_ALL_SERVERS_INDEX);
    json serversStatusesJson;
    string statusJsonString = R"( {"type": "connectionStatus", "statuses": {}} )";
    try {
        serversStatusesJson = json::parse(statusJsonString);
    }
    catch (const json::parse_error& e) {
        std::cerr << "JSON parse error: " << e.what() << std::endl;
    }

    diag_servers_connection_control();

    json singleStatus;
    // Iterate over the server connection status map to count each status
    for (const auto& key_conStatus : s7_umapServersConnectionStatus) {

        switch (key_conStatus.second) {
        case CONNECTED:
            singleStatus[key_conStatus.first] = "Connected";
            serversStatusesJson["statuses"].update(singleStatus, true);
            connServers++;
            totalServers++;
            connectedServers.append(key_conStatus.first + ',');
            break;
        case NOT_CONNECTED:
            singleStatus[key_conStatus.first] = "Disconnected";
            serversStatusesJson["statuses"].update(singleStatus, true);
            disconnServers++;
            totalServers++;
            disconnectedServers.append(key_conStatus.first + ',');
            break;
        case LOST_CONNECTION:
            singleStatus[key_conStatus.first] = "Lost Connection";
            serversStatusesJson["statuses"].update(singleStatus, true);
            lostConnServers++;
            totalServers++;
            lostConnectionServers.append(key_conStatus.first + ',');
            break;
        default:
            std::cerr << "Unsupported connection status: " << key_conStatus.second << std::endl;
        }
    }

    // Format strings to add information about servers in different connection states
    if (!connectedServers.empty()) { connectedServers.pop_back(); connectedServers.insert(0, " => "); }
    if (!disconnectedServers.empty()) { disconnectedServers.pop_back(); disconnectedServers.insert(0, " => "); }
    if (!lostConnectionServers.empty()) { lostConnectionServers.pop_back(); lostConnectionServers.insert(0, " => "); }

    // If any connection status has changed, update the shared memory and log the changes
    if (old_totalServers != totalServers) {
        S7_SetDIntAt(sharedData, SHM_DIAG_ALL_SERVERS_INDEX, totalServers);
        changeFlag = true;
    }
    if (old_connServers != connServers) {
        S7_SetDIntAt(sharedData, SHM_DIAG_CONN_SERVERS_INDEX, connServers);
        changeFlag = true;
    }
    if (old_disconnServers != disconnServers) {
        S7_SetDIntAt(sharedData, SHM_DIAG_DISCONN_SERVERS_INDEX, disconnServers);
        changeFlag = true;
    }
    if (old_lostConnServers != lostConnServers) {
        S7_SetDIntAt(sharedData, SHM_DIAG_LOST_CONN_SERVERS_INDEX, lostConnServers);
        changeFlag = true;
    }
    // If there was any change, log the updated status
    if (changeFlag) {
        int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_CONN_STATUS, serversStatusesJson, SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
        if (size) {
            S7_SetDIntAt(sharedData, SHM_DIAG_CONN_STATUS_SIZE, size);
        }
        // Ensure thread safety when logging
        std::lock_guard<std::mutex> guard(myMutex);
        diagLogJson("Process ID" + childId, "All Servers Connection Statuses: " + to_string(totalServers) + " * "
            + "Connected Servers: " + to_string(connServers) + connectedServers + " * "
            + "Disconnected Servers: " + to_string(disconnServers) + disconnectedServers + " * "
            + "Lost Connection Servers: " + to_string(lostConnServers) + lostConnectionServers);
    }
}
