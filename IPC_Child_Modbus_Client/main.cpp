#include "CompleteModbusTCPIPClient.h"

int main(int argc, char* argv[])
{

    HANDLE threadHandle = GetCurrentThread();
    if (!SetThreadPriority(threadHandle, THREAD_PRIORITY_HIGHEST)) {
        cerr << "Faild to set thread priority" << endl;
        return -1;
    }

    if (argc < 3) {
        std::cerr << "Usage: IPC_Child <parameter>" << std::endl;
        return 1;
    }
    shmConfigName = argv[1];
    childId = argv[2];
    shmDiagName = argv[3];


    std::wstring shmConfigNameW(shmConfigName.begin(), shmConfigName.end());
    std::wstring shmDiagNameW(shmDiagName.begin(), shmDiagName.end());
    std::wstring childIdW(childId.begin(), childId.end());

    std::wstring SHMNameW = L"Global\\MySharedMemoryMBTCPC" + childIdW;
    std::wstring EventStartW = L"Global\\MyEventStartMBTCPC" + childIdW;
    std::wstring EventEndW = L"Global\\MyEventEndMBTCPC" + childIdW;
    std::wstring EventAckW = L"Global\\MyEventAckMBTCPC" + childIdW;

    SHM_NAME = (LPCWSTR)SHMNameW.c_str();
    S7_EVENT_START = (LPCWSTR)EventStartW.c_str();
    S7_EVENT_END = (LPCWSTR)EventEndW.c_str();
    S7_EVENT_ACK = (LPCWSTR)EventAckW.c_str();

    hMapFileConfig = OpenFileMapping(
        FILE_MAP_ALL_ACCESS,    // Read/write access
        FALSE,                  // Do not inherit the name
        (LPCWSTR)shmConfigNameW.c_str());              // Name of mapping object

    if (hMapFileConfig == NULL) {
        std::cerr << "Could not open file mapping object (" << GetLastError() << ")" << std::endl;
        return -1;
    }

    // Map the file to the address space
    sharedDataConfig = (byte*)MapViewOfFile(
        hMapFileConfig,               // Handle to map object
        FILE_MAP_ALL_ACCESS,    // Read/write permission
        0,
        0,
        SHM_SIZE_CONFIG);

    if (sharedDataConfig == NULL) {
        std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
        CloseHandle(hMapFileConfig);
        return -1;
    }


    // Step 3: Read JSON string from shared memory
    std::string jsonString(reinterpret_cast<char*>(sharedDataConfig)); // Read as string
    json jsonData;
    // Step 4: Parse the JSON string back to JSON object
    try {
        jsonData = json::parse(jsonString);
    }
    catch (const json::parse_error& e) {
        std::cerr << "JSON parse error (Config): " << e.what() << std::endl;
    }

    // Step 5: Cleanup
    UnmapViewOfFile(sharedDataConfig);
    CloseHandle(hMapFileConfig);


    serJson = jsonData["servers"];

    opJson = jsonData["operations"];

    // Diagnostics setup
    diagQueuep = new SharedMemoryQueue(shmDiagNameW, 0);

    if (diagQueuep->hasError()) return -1; // Exit if shared memory setup failed


    thread t1(syncWithTheParent);
    Sleep(100);


    serverNames = new std::string[serJson.size()];
    serverIps = new std::string[serJson.size()];
    modbus_client_init_umaps_json(serJson, opJson, &serverIps, &serverNames);
    //validation check on config and operation
    vector<string> invalidConfig_ServerKeys = is_valid_umapServerConfig();
    vector<string> invalidConfig_OperationsKeys = is_valid_umapServerOperation();
    if (invalidConfig_ServerKeys.size() > 0 || invalidConfig_OperationsKeys.size() > 0) {
        cout << "validation error" << endl;
        return -1;
    }
    modbus_init_servers_and_connect_json(serJson);
    init_operations_json(opJson);

    readyToOperate = true;
    diagLogJson("Process ID" + childId, "Process Started");
    sharedData[SHM_DIAG_MASTER_CONN_STATUS_INDEX] = MASTER_CONNECTED;


    thread t2(watchServersConnection, ALL_SERVERS);
    bool exitFlag = false;
    byte previousProcessStatus = S7_GetByteAt(sharedData, SHM_DIAG_PROCESS_CONTROL_INDEX);
    while (!exitFlag) {
        switch (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX]) {
        case PROCESS_CONTROL_START:
            if (readyToOperate) {
                updateOperationsStartState();
                client_all_operations_modes_async(READ_WRITE);
            }
            if (previousProcessStatus == PROCESS_CONTROL_STOP) {
                previousProcessStatus = PROCESS_CONTROL_START;
                // the access to this function is mutually exclusive
                std::lock_guard<std::mutex> guard(myMutex);
                diagLogJson("Process ID" + childId, "Process Restarted");
            }
            break;
        case PROCESS_CONTROL_STOP:
            readyToOperate = false;
            if (previousProcessStatus == PROCESS_CONTROL_START) {
                previousProcessStatus = PROCESS_CONTROL_STOP;
                // the access to this function is mutually exclusive
                std::lock_guard<std::mutex> guard(myMutex);
                diagLogJson("Process ID" + childId, "Process Stopped");
            }
            break;
        case PROCESS_CONTROL_RECONFIG:
            sharedData[SHM_DIAG_MASTER_CONN_STATUS_INDEX] = MASTER_DISCONNECTED;
            readyToOperate = false;
            {
                previousProcessStatus = PROCESS_CONTROL_STOP;
                // the access to this function is mutually exclusive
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

#pragma endregion Cyclic_Requests
    cout << "Done from Child" << endl;


    modbus_disconnect_servers_and_remove_json(serJson);
    sharedData[SHM_DIAG_MASTER_CONN_STATUS_INDEX] = MASTER_DISCONNECTED;
    t1.detach(); // to clean up HANDLES
    t2.detach(); // to clean up HANDLES
    SetEvent(startEvent);
    SetEvent(endEvent);


    CloseHandle(startEvent);
    CloseHandle(endEvent);
    CloseHandle(ackEvent);
    UnmapViewOfFile(sharedData);
    UnmapViewOfFile(sharedDataConfig);
    CloseHandle(hMapFile);
    CloseHandle(hMapFileConfig);
    delete diagQueuep;

    // Clean up
    delete[] serverNames;
    delete[] serverIps;

	return 0;
}

/// @brief Synchronizes with the parent process.
void syncWithTheParent() {

    HANDLE threadHandle = GetCurrentThread();
    if (!SetThreadPriority(threadHandle, THREAD_PRIORITY_HIGHEST)) {
        cerr << "Faild to set thread priority" << endl;
        return;
    }
    // Open the memory-mapped file
    hMapFile = OpenFileMapping(
        FILE_MAP_ALL_ACCESS,    // Read/write access
        FALSE,                  // Do not inherit the name
        SHM_NAME);              // Name of mapping object

    if (hMapFile == NULL) {
        std::cerr << "Could not open file mapping object (" << GetLastError() << ")" << std::endl;
        return;
    }

    // Map the file to the address space
    sharedData = (byte*)MapViewOfFile(
        hMapFile,               // Handle to map object
        FILE_MAP_ALL_ACCESS,    // Read/write permission
        0,
        0,
        SHM_SIZE);

    if (sharedData == NULL) {
        std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
        CloseHandle(hMapFile);
        return;
    }

    // Open event objects for synchronization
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

    // Open event objects for synchronization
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

    // Open event objects for synchronization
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


    SetEvent(startEvent);
    long index = 0;
    uint8_t dataTypeReq = 0;
    uint8_t ReadWriteReq = 0;
    long noOfValues = 0;
    typedef union {
        uint16_t uint16_val;
        uint8_t uint8_val;
    } multi_t;

    multi_t Value = { 0 };
    while (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] != PROCESS_CONTROL_TERMINATE) {


        WaitForSingleObject(ackEvent, 1000);// should be INFINITE
        ResetEvent(ackEvent);

        index = S7_GetDIntAt(sharedData, 0);
        dataTypeReq = S7_GetByteAt(sharedData, 4);
        ReadWriteReq = S7_GetByteAt(sharedData, 5); // 0 ==> read , 1 ==> write
        noOfValues = S7_GetDIntAt(sharedData, 6);
        switch (ReadWriteReq) {
        case WRITE:
            switch (dataTypeReq) {
            case MODBUS_DATA_TYPE_REGISTERS:
                for (int i = 0; i < noOfValues; i++) {
                    Value.uint16_val = S7_GetUIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2));
                    uint16_myData[index + i].store(Value.uint16_val);
                }
                break;
            case MODBUS_DATA_TYPE_BITS:
                for (int i = 0; i < noOfValues; i++) {
                    Value.uint8_val = S7_GetByteAt(sharedData, SHM_VALUE_START_INDEX + i);
                    uint8_myData[index + i].store(Value.uint8_val);
                }
                break;
            default:
                std::cerr << "Unsupported dataTypeReq for WRITE area " << dataTypeReq << std::endl;
                break;
            }
            break;
        case READ:
            switch (dataTypeReq) {
            case MODBUS_DATA_TYPE_REGISTERS:
            case MODBUS_DATA_TYPE_INPUT_REGISTERS:
                for (int i = 0; i < noOfValues; i++) {
                    Value.uint16_val = uint16_myData[index + i].load();
                    S7_SetUIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2), Value.uint16_val);
                }
                break;
            case MODBUS_DATA_TYPE_BITS:
            case MODBUS_DATA_TYPE_INPUT_BITS:
                for (int i = 0; i < noOfValues; i++) {
                    Value.uint8_val = uint8_myData[index + i].load();
                    S7_SetByteAt(sharedData, SHM_VALUE_START_INDEX + i , Value.uint8_val);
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

        SetEvent(endEvent);


    }

}

/// @brief Updates the start state of operations.
void updateOperationsStartState() {
    for (const auto& key_operation : umapServerOperation) {

        // operation_start state based on modes
        switch (key_operation.second.operation_mode) {
        case MODE_REPEAT_CONTINUOUS:
            umapServerOperation[key_operation.first].operation_start = 1;
            break;
        case MODE_REPEAT_CYCLIC:
        {
            auto now_time = std::chrono::high_resolution_clock::now();
            auto previous_time = key_operation.second.current_time;
            if (key_operation.second.cyclic_time <= std::chrono::duration_cast<std::chrono::milliseconds>(now_time - previous_time).count()) {
                umapServerOperation[key_operation.first].current_time = now_time;
                umapServerOperation[key_operation.first].operation_start = 1;
            }
            else {
                umapServerOperation[key_operation.first].operation_start = 0;
            }
        }
        break;
        case MODE_SYNC_WITH_PARENT:
        {
            bool current_state = (sharedData[(key_operation.second.on_change_bool_index / 8)] >> (key_operation.second.on_change_bool_index % 8)) & 0x01;
            bool previous_state = key_operation.second.on_change_bool_value;
            if ((current_state == 1) && (previous_state == 0)) {
                umapServerOperation[key_operation.first].operation_start = 1;
            }
            else {
                umapServerOperation[key_operation.first].operation_start = 0;

            }
            umapServerOperation[key_operation.first].on_change_bool_value = current_state;
        }
        break;
        default:
            std::cerr << "Unsupported operation_mode " << key_operation.second.operation_mode << " - operation key: " << key_operation.first << std::endl;
            break;

        }


        // operation_start state based on on_write_new_value flag in case of WRITE operation
        if ((key_operation.second.operation_type == WRITE) && (key_operation.second.on_write_new_value == 1) && (key_operation.second.operation_start == 1)) {
            union {
                uint16_t type_uint16_t;         // at on_write_new_value = 1 // tot store the current value to be writen
                uint8_t type_uint8_t;           // at on_write_new_value = 1 // tot store the current value to be writen
            }temp_value;
            umapServerOperation[key_operation.first].operation_start = 0;
            for (int i = 0; i < key_operation.second.no_of_addresses; i++) {
                switch (key_operation.second.data_type) {
                case MODBUS_DATA_TYPE_REGISTERS:
                    temp_value.type_uint16_t = uint16_myData[key_operation.second.myData_index + i].load();
                    if (temp_value.type_uint16_t != key_operation.second.current_value[i].type_uint16_t || firstStart) {
                        umapServerOperation[key_operation.first].current_value[i].type_uint16_t = temp_value.type_uint16_t;
                        umapServerOperation[key_operation.first].operation_start = 1;
                    }
                    break;

                case MODBUS_DATA_TYPE_BITS:
                    temp_value.type_uint8_t = uint8_myData[key_operation.second.myData_index + i].load();
                    if (temp_value.type_uint8_t != key_operation.second.current_value[i].type_uint8_t || firstStart) {
                        umapServerOperation[key_operation.first].current_value[i].type_uint8_t = temp_value.type_uint8_t;
                        umapServerOperation[key_operation.first].operation_start = 1;
                    }
                    break;
                default:
                    std::cerr << "Unsupported data_type on on_write_new_value zone " << key_operation.second.data_type << " - operation key: " << key_operation.first << std::endl;
                    // Handle the error case if necessary
                    break;
                }
            }
        }

    }
    firstStart = false;
    diag_operations_execution_control();

}

/// @brief Monitors the server connections.
/// @param mandatory Flag indicating mandatory reconnection.
void watchServersConnection(int mandatory) {
    HANDLE threadHandle = GetCurrentThread();
    if (!SetThreadPriority(threadHandle, THREAD_PRIORITY_HIGHEST)) {
        cerr << "Faild to set thread priority" << endl;
        return;
    }
    while (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] != PROCESS_CONTROL_TERMINATE) {
        switch (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX]) {
        case PROCESS_CONTROL_START:
            client_reconnect_lost_connection_servers(mandatory);
            client_reconnect_disconnected_servers(mandatory);
            readyToOperate = true;
            break;
        case PROCESS_CONTROL_STOP:
            if (!readyToOperate) {
                disconnect_servers_json(serJson);
            }
            break;
        case PROCESS_CONTROL_RECONFIG:
            readyToOperate = false;
            break;
        default:
            std::cerr << "Unsupported Process control flag " << sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] << std::endl;
            break;
        }
        updateServersConnctionStatus();
    }
}

/// @brief Updates the status of server connections.
void updateServersConnctionStatus() {
    bool changeFlag = false;
    long connServers = 0;
    long disconnServers = 0;
    long lostConnServers = 0;
    long totalServers = 0;
    string connectedServers = "";
    string disconnectedServers = "";
    string lostConnectionServers = "";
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
    
    
    for (const auto& key_conStatus : umapServersConnectionStatus) {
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
    if (!connectedServers.empty()) { connectedServers.pop_back(); connectedServers.insert(0, " => "); }
    if (!disconnectedServers.empty()) { disconnectedServers.pop_back(); disconnectedServers.insert(0, " => "); }
    if (!lostConnectionServers.empty()) { lostConnectionServers.pop_back(); lostConnectionServers.insert(0, " => "); }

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
    if (changeFlag) {
        int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_CONN_STATUS, serversStatusesJson, SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
        if (size) {
            S7_SetDIntAt(sharedData, SHM_DIAG_CONN_STATUS_SIZE, size);
        }
        // the access to this function is mutually exclusive
        std::lock_guard<std::mutex> guard(myMutex);
        diagLogJson("Process ID" + childId, "All Servers Connection Statuses: " + to_string(totalServers) + " * "
            + "Connected Servers: " + to_string(connServers) + connectedServers + " * "
            + "Disconnected Servers: " + to_string(disconnServers) + disconnectedServers + " * "
            + "Lost Connection Servers: " + to_string(lostConnServers) + lostConnectionServers);
    }
}