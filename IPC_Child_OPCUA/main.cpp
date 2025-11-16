#include "CompleteOPCUAClient.h"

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

    std::wstring SHMNameW = L"Global\\MySharedMemoryOPCUA" + childIdW;
    std::wstring EventStartW = L"Global\\MyEventStartOPCUA" + childIdW;
    std::wstring EventEndW = L"Global\\MyEventEndOPCUA" + childIdW;
    std::wstring EventAckW = L"Global\\MyEventAckOPCUA" + childIdW;

    SHM_NAME = (LPCWSTR)SHMNameW.c_str();
    OPCUA_EVENT_START = (LPCWSTR)EventStartW.c_str();
    OPCUA_EVENT_END = (LPCWSTR)EventEndW.c_str();
    OPCUA_EVENT_ACK = (LPCWSTR)EventAckW.c_str();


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


    //serverNames = new std::string[serJson.size()];
    //serverIps = new std::string[serJson.size()];
    opcua_init_umaps_json(serJson, opJson);
    //cout << s7_umapServerConfig.count("server1") << endl;
    //cout << "server_name = " << s7_umapServerConfig["server1"].server_name << endl;
    //validation check on config and operation
    vector<string> opcua_invalidConfig_ServerKeys = opcua_is_valid_umapServerConfig();
    vector<string> opcua_invalidConfig_OperationsKeys = opcua_is_valid_umapServerOperation();
    if (opcua_invalidConfig_ServerKeys.size() > 0 || opcua_invalidConfig_OperationsKeys.size() > 0) {
        cout << "validation error" << endl;
        return -1;
    }

    opcua_init_servers_and_connect_json(serJson);
    opcua_init_operations_json(opJson);


    sharedData[SHM_DIAG_MASTER_CONN_STATUS_INDEX] = MASTER_CONNECTED;
    readyToOperate = true;
    diagLogJson("Process ID" + childId, "Process Started");

    thread t2(watchServersConnection, ALL_SERVERS);
#pragma region Cyclic_Requests


    byte previousProcessStatus = S7_GetByteAt(sharedData, SHM_DIAG_PROCESS_CONTROL_INDEX);
    bool exitFlag = false;
    while (!exitFlag) {
        switch (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX]) {
        case PROCESS_CONTROL_START:
            if (readyToOperate) {
                //cout << "hereeeeeeeeee" << endl;
                updateOperationsStartState();
                opcua_client_all_operations_modes_async(READ_WRITE);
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
            {
                readyToOperate = false;
                previousProcessStatus = PROCESS_CONTROL_STOP;
                // the access to this function is mutually exclusive
                std::lock_guard<std::mutex> guard(myMutex);
                diagLogJson("Process ID" + childId, "Process Reconfigured");
                sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] = PROCESS_CONTROL_TERMINATE;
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


    opcua_disconnect_servers_and_remove_json(serJson);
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
    //delete[] serverNames;
    //delete[] serverIps;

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
        CloseHandle(hMapFileConfig);
        delete diagQueuep;
        return;
    }

    // Open event objects for synchronization
    startEvent = OpenEvent(EVENT_MODIFY_STATE | SYNCHRONIZE, FALSE, OPCUA_EVENT_START);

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
    endEvent = OpenEvent(EVENT_MODIFY_STATE | SYNCHRONIZE, FALSE, OPCUA_EVENT_END);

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
    ackEvent = OpenEvent(EVENT_MODIFY_STATE | SYNCHRONIZE, FALSE, OPCUA_EVENT_ACK);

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
    typedef union Multi {
        byte byte_val;
        int32_t int32_val;
        long long longlong_val;
        int16_t int16_val;
        int int_val;
        float float_val;
        string string_val;
        Multi() { new (&string_val) string(); } // Construct std::string
        ~Multi() { string_val.~string(); }      // Explicitly destroy std::string
    } multi_t;

    multi_t Value;
    while (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] != PROCESS_CONTROL_TERMINATE) {


        WaitForSingleObject(ackEvent, INFINITE);// should be INFINITE
        ResetEvent(ackEvent);

        index = S7_GetDIntAt(sharedData, 0);
        dataTypeReq = S7_GetByteAt(sharedData, 4);
        ReadWriteReq = S7_GetByteAt(sharedData, 5); // 0 ==> read , 1 ==> write
        noOfValues = S7_GetDIntAt(sharedData, 6);
        switch (ReadWriteReq) {
        case WRITE:
            switch (dataTypeReq) {
            case PLC_DATA_TYPE_DINT:
                for (int i = 0; i < noOfValues; i++) {
                    Value.int32_val = S7_GetDIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 4));
                    myData_int32[index + i].store(Value.int32_val);
                }
                break;
            case PLC_DATA_TYPE_LONGLONG:
                for (int i = 0; i < noOfValues; i++) {
                    Value.longlong_val = S7_GetLIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 8));
                    myData_longlong[index + i].store(Value.longlong_val);
                }
                break;
            case PLC_DATA_TYPE_INT:
                for (int i = 0; i < noOfValues; i++) {
                    Value.int16_val = S7_GetIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2));
                    myData_int16[index + i].store(Value.int16_val);
                }
                break;
            case PLC_DATA_TYPE_BYTE:
                for (int i = 0; i < noOfValues; i++) {
                    Value.byte_val = S7_GetByteAt(sharedData, SHM_VALUE_START_INDEX + i);
                    myData_byte[index + i].store(Value.byte_val);
                }
                break;
            case PLC_DATA_TYPE_REAL:
                for (int i = 0; i < noOfValues; i++) {
                    Value.float_val = S7_GetRealAt(sharedData, SHM_VALUE_START_INDEX + (i * 4));
                    myData_float[index + i].store(Value.float_val);
                }
                break;
            case PLC_DATA_TYPE_BIT:
                for (int i = 0; i < noOfValues; i++) {
                    Value.int_val = S7_GetIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2));
                    myData_bit[index + i].store(Value.int_val);
                }
                break;
            case PLC_DATA_TYPE_STRING:
                for (int i = 0; i < noOfValues; i++) {

                    // Set the LEN field (first 4 bytes in the STRING structure)
                    int string_length = S7_GetDIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 114));
                    myData_string_len[index + i].store(string_length);

                    // Set the DATA array (starting from offset 2)
                    for (int j = 0; j < string_length; j++) {
                        myData_string_data[index + i][j].store(S7_GetByteAt(sharedData, SHM_VALUE_START_INDEX + (i * 114) + 4 + j));
                    }

                }
                break;
            default:
                std::cerr << "Unsupported dataTypeReq for WRITE area " << dataTypeReq << std::endl;
                break;
            }
            break;
        case READ:
            switch (dataTypeReq) {
            case PLC_DATA_TYPE_DINT:
                for (int i = 0; i < noOfValues; i++) {
                    Value.int32_val = myData_int32[index + i].load();
                    S7_SetDIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 4), Value.int32_val);
                }
                break;
            case PLC_DATA_TYPE_LONGLONG:
                for (int i = 0; i < noOfValues; i++) {
                    Value.longlong_val = myData_longlong[index + i].load();
                    S7_SetLIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 8), Value.longlong_val);
                }
                break;
            case PLC_DATA_TYPE_INT:
                for (int i = 0; i < noOfValues; i++) {
                    Value.int16_val = myData_int16[index + i].load();
                    S7_SetIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2), Value.int16_val);
                }
                break;
            case PLC_DATA_TYPE_BYTE:
                for (int i = 0; i < noOfValues; i++) {
                    Value.byte_val = myData_byte[index + i].load();
                    S7_SetByteAt(sharedData, SHM_VALUE_START_INDEX + i, Value.byte_val);
                }
                break;
            case PLC_DATA_TYPE_BIT:
                for (int i = 0; i < noOfValues; i++) {
                    Value.int_val = myData_bit[index + i].load();
                    S7_SetIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2), Value.byte_val);
                }
                break;
            case PLC_DATA_TYPE_REAL:
                for (int i = 0; i < noOfValues; i++) {
                    Value.float_val = myData_float[index + i].load();
                    S7_SetRealAt(sharedData, SHM_VALUE_START_INDEX + (i * 4), Value.float_val);
                }
                break;
            case PLC_DATA_TYPE_STRING:

                for (int i = 0; i < noOfValues; i++) {

                    int string_length = myData_string_len[index + i].load();
                    S7_SetDIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 114), string_length);

                    // Set the DATA array (starting from offset 2)
                    for (int j = 0; j < string_length; j++) {
                        S7_SetByteAt(sharedData, SHM_VALUE_START_INDEX + (i * 114) + 4 + j, myData_string_data[index + i][j].load());
                    }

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
    for (const auto& key_operation : opcua_umapServerOperation) {

        // operation_start state based on modes
        switch (key_operation.second.operation_mode) {
        case MODE_REPEAT_CONTINUOUS:
            opcua_umapServerOperation[key_operation.first].operation_start = 1;
            break;
        case MODE_REPEAT_CYCLIC:
        {
            auto now_time = std::chrono::high_resolution_clock::now();
            auto previous_time = key_operation.second.current_time;
            if (key_operation.second.cyclic_time <= std::chrono::duration_cast<std::chrono::milliseconds>(now_time - previous_time).count()) {
                opcua_umapServerOperation[key_operation.first].current_time = now_time;
                opcua_umapServerOperation[key_operation.first].operation_start = 1;
            }
            else {
                opcua_umapServerOperation[key_operation.first].operation_start = 0;
            }
        }
        break;
        case MODE_SYNC_WITH_PARENT:
        {
            bool current_state = (sharedData[(key_operation.second.on_change_bool_index / 8)] >> (key_operation.second.on_change_bool_index % 8)) & 0x01;
            bool previous_state = key_operation.second.on_change_bool_value;
            if ((current_state == 1) && (previous_state == 0)) {
                opcua_umapServerOperation[key_operation.first].operation_start = 1;
            }
            else {
                opcua_umapServerOperation[key_operation.first].operation_start = 0;

            }
            opcua_umapServerOperation[key_operation.first].on_change_bool_value = current_state;
        }
        break;
        default:
            std::cerr << "Unsupported operation_mode " << key_operation.second.operation_mode << " - operation key: " << key_operation.first << std::endl;
            break;

        }

        if ((opcua_umapServerOperation[key_operation.first].max_no_of_trials != 0) && (opcua_umapServerOperation[key_operation.first].no_of_trials >= opcua_umapServerOperation[key_operation.first].max_no_of_trials)) {
            opcua_umapServerOperation[key_operation.first].operation_start = 0;
        }

        // operation_start state based on on_write_new_value flag in case of WRITE operation
        if ((key_operation.second.operation_type == WRITE) && (key_operation.second.on_write_new_value == 1) && (key_operation.second.operation_start == 1)) {
            union temp_value_u {
                int32_t type_int32 = 0;           // at on_write_new_value = 1 // tot store the current value to be writen
                long long type_longlong;         // at on_write_new_value = 1 // tot store the current value to be writen
                int16_t type_int16;           // at on_write_new_value = 1 // tot store the current value to be writen
                byte type_byte;           // at on_write_new_value = 1 // tot store the current value to be writen
                float type_float;               // at on_write_new_value = 1 // tot store the current value to be writen
                string type_string;               // at on_write_new_value = 1 // tot store the current value to be writen
                temp_value_u() { new (&type_string) string(); } // Construct std::string
                ~temp_value_u() { type_string.~string(); }      // Explicitly destroy std::string
                bool type_bit;               // at on_write_new_value = 1 // tot store the current value to be writen
            }temp_value;
            opcua_umapServerOperation[key_operation.first].operation_start = 0;
            for (int i = 0; i < key_operation.second.node_id.no_of_addresses; i++) {
                if (key_operation.second.node_id.typeString.enable && (i > 0)) {
                    break;
                }
                string result;
                int string_length = 0;
                switch (key_operation.second.data_type) {
                case PLC_DATA_TYPE_LONGLONG:
                    temp_value.type_longlong = myData_longlong[key_operation.second.myData_index + i].load();
                    if (temp_value.type_longlong != key_operation.second.current_value[i].type_longlong_t || firstStart) {
                        opcua_umapServerOperation[key_operation.first].current_value[i].type_longlong_t = temp_value.type_longlong;
                        opcua_umapServerOperation[key_operation.first].operation_start = 1;
                    }
                    break;

                case PLC_DATA_TYPE_INT:
                    temp_value.type_int16 = myData_int16[key_operation.second.myData_index + i].load();
                    if (temp_value.type_int16 != key_operation.second.current_value[i].type_int16_t || firstStart) {
                        opcua_umapServerOperation[key_operation.first].current_value[i].type_int16_t = temp_value.type_int16;
                        opcua_umapServerOperation[key_operation.first].operation_start = 1;
                    }
                    break;

                case PLC_DATA_TYPE_BYTE:
                    temp_value.type_byte = myData_byte[key_operation.second.myData_index + i].load();
                    if (temp_value.type_byte != key_operation.second.current_value[i].type_byte || firstStart) {
                        opcua_umapServerOperation[key_operation.first].current_value[i].type_byte = temp_value.type_byte;
                        opcua_umapServerOperation[key_operation.first].operation_start = 1;
                    }
                    break;

                case PLC_DATA_TYPE_REAL:
                    temp_value.type_float = myData_float[key_operation.second.myData_index + i].load();
                    if (temp_value.type_float != key_operation.second.current_value[i].type_float || firstStart) {
                        opcua_umapServerOperation[key_operation.first].current_value[i].type_float = temp_value.type_float;
                        opcua_umapServerOperation[key_operation.first].operation_start = 1;
                    }
                    break;

                case PLC_DATA_TYPE_DINT:
                    temp_value.type_int32 = myData_int32[key_operation.second.myData_index + i].load();
                    if (temp_value.type_int32 != key_operation.second.current_value[i].type_int32_t || firstStart) {
                        opcua_umapServerOperation[key_operation.first].current_value[i].type_int32_t = temp_value.type_int32;
                        opcua_umapServerOperation[key_operation.first].operation_start = 1;
                    }
                    break;
                case PLC_DATA_TYPE_STRING:

                    // Set the LEN field (first 4 bytes in the STRING structure)
                    string_length = myData_string_len[key_operation.second.myData_index + i].load();

                    // Set the DATA array (starting from offset 2)
                    for (int j = 0; j < string_length; j++) {
                        result += myData_string_data[key_operation.second.myData_index + i][j].load();
                    }

                    temp_value.type_string = result;
                    if (temp_value.type_string != key_operation.second.current_value[i].type_string || firstStart) {
                        opcua_umapServerOperation[key_operation.first].current_value[i].type_string = temp_value.type_string;
                        opcua_umapServerOperation[key_operation.first].operation_start = 1;
                    }
                    break;
                case PLC_DATA_TYPE_BIT:
                    temp_value.type_bit = myData_bit[key_operation.second.myData_index + i].load();
                    if (temp_value.type_bit != key_operation.second.current_value[i].type_bit || firstStart) {
                        opcua_umapServerOperation[key_operation.first].current_value[i].type_bit = temp_value.type_bit;
                        opcua_umapServerOperation[key_operation.first].operation_start = 1;
                    }
                    break;

                default:
                    std::cerr << "Unsupported data_size on on_write_new_value zone " << key_operation.second.data_type << " - operation key: " << key_operation.first << std::endl;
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
            opcua_client_reconnect_lost_connection_servers(mandatory);
            opcua_client_reconnect_disconnected_servers(mandatory);
            readyToOperate = true;
            break;
        case PROCESS_CONTROL_STOP:
            if (!readyToOperate) {
                opcua_disconnect_servers_json(serJson);
            }
            break;
        case PROCESS_CONTROL_RECONFIG:
            readyToOperate = false;
            break;
            //case PROCESS_CONTROL_RECONFIG:
            //    if (!readyToOperate) {
            //        s7_disconnect_servers_and_remove_json(serJson);
            //        std::ifstream serJsonFile(serversJsonPath);
            //        std::ifstream opJsonFile(operationsJsonPath);
            //        serJson.clear();
            //        serJson = json::parse(serJsonFile);
            //        json opJson = json::parse(opJsonFile);
            //        //std::cout << serJson.dump(4) << std::endl;
            //        serJsonFile.close();
            //        opJsonFile.close();
            //        delete[] serverNames;
            //        delete[] serverIps;
            //        serverNames = new std::string[serJson.size()];
            //        serverIps = new std::string[serJson.size()];
            //        s7_init_umaps_json(serJson, opJson, &serverIps, &serverNames);
            //        //cout << s7_umapServerConfig.count("server1") << endl;
            //        //cout << "server_name = " << s7_umapServerConfig["server1"].server_name << endl;
            //        //validation check on config and operation
            //        vector<string> s7_invalidConfig_ServerKeys = s7_is_valid_umapServerConfig();
            //        vector<string> s7_invalidConfig_OperationsKeys = s7_is_valid_umapServerOperation();
            //        if (s7_invalidConfig_ServerKeys.size() > 0 || s7_invalidConfig_OperationsKeys.size() > 0) {
            //            cout << "validation error" << endl;
            //            break;
            //        }
            //        s7_init_servers_json(serJson);
            //        sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] = PROCESS_CONTROL_STOP;
            //    }
            //    break;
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
    
    for (const auto& key_conStatus : opcua_umapServersConnectionStatus) {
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
