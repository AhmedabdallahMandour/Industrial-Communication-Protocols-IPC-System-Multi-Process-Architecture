 #include "CompleteOPCUAServer.h"
#include "./opcua_operations.h"
HANDLE startEvent, endEvent, ackEvent, hMapFile, hMapFileConfig;
string shmConfigName, childId, shmDiagName;
bool firstStart = true;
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

    std::wstring SHMNameW = L"Global\\MySharedMemoryOPCUAS" + childIdW;
    std::wstring EventStartW = L"Global\\MyEventStartOPCUAS" + childIdW;
    std::wstring EventEndW = L"Global\\MyEventEndOPCUAS" + childIdW;
    std::wstring EventAckW = L"Global\\MyEventAckOPCUAS" + childIdW;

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

    nodeJson = jsonData["nodes"];

    // Diagnostics setup
    diagQueuep = new SharedMemoryQueue(shmDiagNameW, 0);

    if (diagQueuep->hasError()) return -1; // Exit if shared memory setup failed

    // Open the memory-mapped file
    hMapFile = OpenFileMapping(
        FILE_MAP_ALL_ACCESS,    // Read/write access
        FALSE,                  // Do not inherit the name
        SHM_NAME);              // Name of mapping object

    if (hMapFile == NULL) {
        std::cerr << "Could not open file mapping object (" << GetLastError() << ")" << std::endl;
        return -1;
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
        return -1;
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
        return -1;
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
        return -1;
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
        return -1;
    }

    serverSettingValidation validationResultServer = server_add_configuration_json(serJson);
    if (validationResultServer != serverSettingValidation::valid_server) {
        cerr << "Server Validation Error" << endl;
        return -1;
    }
    nodeSettingValidation validationResultNode = node_add_configuration_json(nodeJson);
    if (validationResultNode != nodeSettingValidation::valid_node) {
        cerr << "Node Validation Error" << endl;
        return -1;
    }



    byte previousProcessStatus = S7_GetByteAt(sharedData, SHM_DIAG_PROCESS_CONTROL_INDEX);
    int myFeedBack = all_servers_configure_start_nonblocking();
    if (myFeedBack == 0) {
        diagLogJson("Process ID" + childId, "Process Started");
        sharedData[SHM_DIAG_SERVER_STATUS_INDEX] = RUNNING;

        json serversStatusesJson;
        string statusJsonString = R"( {"type": "connectionStatus", "statuses": {}} )";
        try {
            serversStatusesJson = json::parse(statusJsonString);
        }
        catch (const json::parse_error& e) {
            std::cerr << "JSON parse error: " << e.what() << std::endl;
        }
        Sleep(100);
        for (const auto& key_serv : umapServerSetting) {
            json singleStatus;
            singleStatus[key_serv.first] = key_serv.second.status;
            serversStatusesJson["statuses"].update(singleStatus, true);
        }
        int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_CONN_STATUS, serversStatusesJson, SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
        if (size) {
            S7_SetDIntAt(sharedData, SHM_DIAG_CONN_STATUS_SIZE, size);
        }

    }
    else {
        diagLogJson("Process ID" + childId, "Server Restarted FAIL !");
        cerr << "Configure and start server error !" << endl;
    }
    thread t1(syncWithTheParent);
    Sleep(100);
    SetEvent(startEvent);
    bool exitFlag = false;
    readyToOperate = true;

    while (!exitFlag || !readyToStop) {
        switch (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX]) {
        case PROCESS_CONTROL_START:
            if (previousProcessStatus == PROCESS_CONTROL_STOP) {
                myFeedBack = all_servers_configure_start_nonblocking();
                if (myFeedBack == 0) {
                    previousProcessStatus = PROCESS_CONTROL_START;
                    sharedData[SHM_DIAG_SERVER_STATUS_INDEX] = RUNNING;
                    // the access to this function is mutually exclusive
                    readyToOperate = true;
                    std::lock_guard<std::mutex> guard(myMutex);
                    diagLogJson("Process ID" + childId, "Server Restarted");

                }
                else {
                    cerr << "Configure and start server error !" << endl;
                    diagLogJson("Process ID" + childId, "Server Restarted FAIL !");

                }

                json serversStatusesJson;
                string statusJsonString = R"( {"type": "connectionStatus", "statuses": {}} )";

                Sleep(100);
                try {
                    serversStatusesJson = json::parse(statusJsonString);
                }
                catch (const json::parse_error& e) {
                    std::cerr << "JSON parse error: " << e.what() << std::endl;
                }
                for (const auto& key_serv : umapServerSetting) {
                    json singleStatus;
                    singleStatus[key_serv.first] = key_serv.second.status;
                    serversStatusesJson["statuses"].update(singleStatus, true);
                }
                int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_CONN_STATUS, serversStatusesJson, SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
                if (size) {
                    S7_SetDIntAt(sharedData, SHM_DIAG_CONN_STATUS_SIZE, size);
                }

            }
            break;
        case PROCESS_CONTROL_STOP:
            if (previousProcessStatus == PROCESS_CONTROL_START && readyToStop) {
                readyToOperate = false;
                myFeedBack = all_servers_stop_remove();
                if (myFeedBack == 0) {
                    previousProcessStatus = PROCESS_CONTROL_STOP; 
                    sharedData[SHM_DIAG_SERVER_STATUS_INDEX] = STOP;
                    // the access to this function is mutually exclusive
                    std::lock_guard<std::mutex> guard(myMutex);
                    diagLogJson("Process ID" + childId, "Server Stopped");

                }
                else {
                    cerr << "Stop and remove server error !" << endl;
                    diagLogJson("Process ID" + childId, "Server Stopped FAIL !");

                }
                json serversStatusesJson;
                string statusJsonString = R"( {"type": "connectionStatus", "statuses": {}} )";

                Sleep(100);
                try {
                    serversStatusesJson = json::parse(statusJsonString);
                }
                catch (const json::parse_error& e) {
                    std::cerr << "JSON parse error: " << e.what() << std::endl;
                }
                for (const auto& key_serv : umapServerSetting) {
                    json singleStatus;
                    singleStatus[key_serv.first] = key_serv.second.status;
                    serversStatusesJson["statuses"].update(singleStatus, true);
                }
                int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_CONN_STATUS, serversStatusesJson, SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
                if (size) {
                    S7_SetDIntAt(sharedData, SHM_DIAG_CONN_STATUS_SIZE, size);
                }


            }
            break;
        case PROCESS_CONTROL_RECONFIG:
            if (readyToStop) {
                readyToOperate = false;
                previousProcessStatus = PROCESS_CONTROL_STOP;
                // the access to this function is mutually exclusive
                std::lock_guard<std::mutex> guard(myMutex);
                diagLogJson("Process ID" + childId, "Process Reconfigured");
                //sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] = PROCESS_CONTROL_TERMINATE;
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

    all_servers_stop_remove();
    t1.detach(); // to clean up HANDLES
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



void syncWithTheParent() {

    HANDLE threadHandle = GetCurrentThread();
    if (!SetThreadPriority(threadHandle, THREAD_PRIORITY_HIGHEST)) {
        cerr << "Faild to set thread priority" << endl;
        return;
    }

    //S7_SetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE, 0);
    //S7_SetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL_SIZE, 0);

    //SetEvent(startEvent);
    long index = 0;
    uint8_t dataTypeReq = 0;
    uint8_t ReadWriteReq = 0;
    long noOfValues = 0;
    long ref = 0;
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
    DWORD WaitForSingleObjectRes = 0;

    while (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] != PROCESS_CONTROL_TERMINATE) {
        if ((sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] == PROCESS_CONTROL_START) && readyToOperate)
        {
            WaitForSingleObjectRes = WaitForSingleObject(ackEvent, 1000);
            if (WaitForSingleObjectRes == WAIT_OBJECT_0) {
                readyToStop = false;
                ResetEvent(ackEvent);
                ReadWriteReq = S7_GetByteAt(sharedData, 5); // 0 ==> read , 1 ==> write
                noOfValues = S7_GetDIntAt(sharedData, 6);
                ref = S7_GetDIntAt(sharedData, 10);
                string nodeKey = getNodeKeyByRef(ref);

                index = umapNodeSetting[nodeKey].myData_index;
                dataTypeReq = umapNodeSetting[nodeKey].data_type;
                int nameSpaceIndex = 0;
                string serverKey = umapNodeSetting[nodeKey].server_key;
                if (umapNodeSetting[nodeKey].name_space.typeString.enable) {
                    bool found = false;
                    for (size_t i = 0; i < umapServerSetting[serverKey].no_of_custom_nameSpaces; i++)
                    {
                        if (umapServerSetting[serverKey].custom_nameSpaces[i] == umapNodeSetting[nodeKey].name_space.typeString.value) {
                            nameSpaceIndex = umapServerSetting[serverKey].custom_nameSpaces_index[i];
                            break;
                        }
                    }
                }
                else {
                    nameSpaceIndex = umapNodeSetting[nodeKey].name_space.typeNum;
                }
                if (noOfValues > umapNodeSetting[nodeKey].node_id.no_of_addresses) {
                    noOfValues = umapNodeSetting[nodeKey].node_id.no_of_addresses;
                }
                if (umapNodeSetting[nodeKey].node_id.typeString.enable) {
                    noOfValues = 1;
                }
                //if ((umapNodeSetting[nodeKey].access_level_mask == WRITE && ReadWriteReq == READ)
                //    || (umapNodeSetting[nodeKey].access_level_mask == READ && ReadWriteReq == WRITE)
                //    ) {
                //    diagLogJson(nodeKey, "Illegal Request from the parent for access_level_mask");
                //    SetEvent(endEvent);
                //}
                else {
                    switch (ReadWriteReq) {
                    case WRITE:
                        switch (dataTypeReq) {
                        case PLC_DATA_TYPE_DINT:
                            for (int i = 0; i < noOfValues; i++) {
                                myData_int32[index+i] = S7_GetDIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 4));
                                if (umapNodeSetting[nodeKey].node_id.typeString.enable) {
                                    writeValue_idStr_int32(nodeKey, nameSpaceIndex,(char*) umapNodeSetting[nodeKey].node_id.typeString.value.c_str(), myData_int32[index +i]);
                                }
                                else {
                                    writeValue_idNum_int32(nodeKey, nameSpaceIndex, umapNodeSetting[nodeKey].node_id.typeNum, myData_int32[index +i]);
                                }
                            }
                            break;
                        case PLC_DATA_TYPE_LONGLONG:
                            for (int i = 0; i < noOfValues; i++) {
                                myData_longlong[index + i] = S7_GetLIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 8));
                                if (umapNodeSetting[nodeKey].node_id.typeString.enable) {
                                    writeValue_idStr_int64(nodeKey, nameSpaceIndex, (char*)umapNodeSetting[nodeKey].node_id.typeString.value.c_str(), myData_longlong[index + i]);
                                }
                                else {
                                    writeValue_idNum_int64(nodeKey, nameSpaceIndex, umapNodeSetting[nodeKey].node_id.typeNum, myData_longlong[index + i]);
                                }
                            }
                            break;

                        case PLC_DATA_TYPE_INT:
                            for (int i = 0; i < noOfValues; i++) {
                                myData_int16[index + i] = S7_GetIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2));
                                if (umapNodeSetting[nodeKey].node_id.typeString.enable) {
                                    writeValue_idStr_int16(nodeKey, nameSpaceIndex, (char*)umapNodeSetting[nodeKey].node_id.typeString.value.c_str(), myData_int16[index + i]);
                                }
                                else {
                                    writeValue_idNum_int16(nodeKey, nameSpaceIndex, umapNodeSetting[nodeKey].node_id.typeNum, myData_int16[index + i]);
                                }
                            }
                            break;

                        case PLC_DATA_TYPE_BYTE:
                            for (int i = 0; i < noOfValues; i++) {
                                myData_byte[index + i] = S7_GetByteAt(sharedData, SHM_VALUE_START_INDEX + i);
                                if (umapNodeSetting[nodeKey].node_id.typeString.enable) {
                                    writeValue_idStr_byte(nodeKey, nameSpaceIndex, (char*)umapNodeSetting[nodeKey].node_id.typeString.value.c_str(), myData_byte[index + i]);
                                }
                                else {
                                    writeValue_idNum_byte(nodeKey, nameSpaceIndex, umapNodeSetting[nodeKey].node_id.typeNum, myData_byte[index + i]);
                                }
                            }
                            break;

                        case PLC_DATA_TYPE_REAL:
                            for (int i = 0; i < noOfValues; i++) {
                                myData_float[index + i] = S7_GetRealAt(sharedData, SHM_VALUE_START_INDEX + (i * 4));
                                if (umapNodeSetting[nodeKey].node_id.typeString.enable) {
                                    writeValue_idStr_float(nodeKey, nameSpaceIndex, (char*)umapNodeSetting[nodeKey].node_id.typeString.value.c_str(), myData_float[index + i]);
                                }
                                else {
                                    writeValue_idNum_float(nodeKey, nameSpaceIndex, umapNodeSetting[nodeKey].node_id.typeNum, myData_float[index + i]);
                                }
                            }
                            break;

                        case PLC_DATA_TYPE_BIT:
                            for (int i = 0; i < noOfValues; i++) {
                                myData_bit[index + i] = S7_GetIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2));
                                if (umapNodeSetting[nodeKey].node_id.typeString.enable) {
                                    writeValue_idStr_bit(nodeKey, nameSpaceIndex, (char*)umapNodeSetting[nodeKey].node_id.typeString.value.c_str(), myData_bit[index + i]);
                                }
                                else {
                                    writeValue_idNum_bit(nodeKey, nameSpaceIndex, umapNodeSetting[nodeKey].node_id.typeNum, myData_bit[index + i]);
                                }
                            }
                            break;
                        case PLC_DATA_TYPE_STRING:
                            for (int i = 0; i < noOfValues; i++) {
                                int string_length = S7_GetDIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 114));
                                myData_string_len[index + i] = string_length;

                                std::string strValue;
                                for (int j = 0; j < string_length; j++) {
                                    char c = S7_GetByteAt(sharedData, SHM_VALUE_START_INDEX + (i * 114) + 4 + j);
                                    myData_string_data[index + i][j] = c;
                                    strValue += c;
                                }

                                if (umapNodeSetting[nodeKey].node_id.typeString.enable) {
                                    writeValue_idStr_string(nodeKey, nameSpaceIndex, (char*)umapNodeSetting[nodeKey].node_id.typeString.value.c_str(), strValue);
                                }
                                else {
                                    writeValue_idNum_string(nodeKey, nameSpaceIndex, umapNodeSetting[nodeKey].node_id.typeNum, strValue);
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
                                if (umapNodeSetting[nodeKey].node_id.typeString.enable) {
                                    readValue_idStr_int32(nodeKey, nameSpaceIndex, (char*)umapNodeSetting[nodeKey].node_id.typeString.value.c_str(), &myData_int32[index + i]);
                                }
                                else {
                                    readValue_idNum_int32(nodeKey, nameSpaceIndex, umapNodeSetting[nodeKey].node_id.typeNum, &myData_int32[index + i]);
                                }
                                S7_SetDIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 4), myData_int32[index + i]);
                            }
                            break;
                        case PLC_DATA_TYPE_LONGLONG:
                            for (int i = 0; i < noOfValues; i++) {
                                if (umapNodeSetting[nodeKey].node_id.typeString.enable) {
                                    readValue_idStr_int64(nodeKey, nameSpaceIndex, (char*)umapNodeSetting[nodeKey].node_id.typeString.value.c_str(), &myData_longlong[index + i]);
                                }
                                else {
                                    readValue_idNum_int64(nodeKey, nameSpaceIndex, umapNodeSetting[nodeKey].node_id.typeNum, &myData_longlong[index + i]);
                                }
                                S7_SetLIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 8), myData_longlong[index + i]);
                            }
                            break;

                        case PLC_DATA_TYPE_INT:
                            for (int i = 0; i < noOfValues; i++) {
                                if (umapNodeSetting[nodeKey].node_id.typeString.enable) {
                                    readValue_idStr_int16(nodeKey, nameSpaceIndex, (char*)umapNodeSetting[nodeKey].node_id.typeString.value.c_str(), &myData_int16[index + i]);
                                }
                                else {
                                    readValue_idNum_int16(nodeKey, nameSpaceIndex, umapNodeSetting[nodeKey].node_id.typeNum, &myData_int16[index + i]);
                                }
                                S7_SetIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2), myData_int16[index + i]);
                            }
                            break;

                        case PLC_DATA_TYPE_BYTE:
                            for (int i = 0; i < noOfValues; i++) {
                                if (umapNodeSetting[nodeKey].node_id.typeString.enable) {
                                    readValue_idStr_byte(nodeKey, nameSpaceIndex, (char*)umapNodeSetting[nodeKey].node_id.typeString.value.c_str(), &myData_byte[index + i]);
                                }
                                else {
                                    readValue_idNum_byte(nodeKey, nameSpaceIndex, umapNodeSetting[nodeKey].node_id.typeNum, &myData_byte[index + i]);
                                }
                                S7_SetByteAt(sharedData, SHM_VALUE_START_INDEX + i, myData_byte[index + i]);
                            }
                            break;

                        case PLC_DATA_TYPE_BIT:
                            for (int i = 0; i < noOfValues; i++) {
                                if (umapNodeSetting[nodeKey].node_id.typeString.enable) {
                                    readValue_idStr_bit(nodeKey, nameSpaceIndex, (char*)umapNodeSetting[nodeKey].node_id.typeString.value.c_str(), &myData_bit[index + i]);
                                }
                                else {
                                    readValue_idNum_bit(nodeKey, nameSpaceIndex, umapNodeSetting[nodeKey].node_id.typeNum, &myData_bit[index + i]);
                                }
                                S7_SetIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2), myData_bit[index + i]);
                            }
                            break;

                        case PLC_DATA_TYPE_REAL:
                            for (int i = 0; i < noOfValues; i++) {
                                if (umapNodeSetting[nodeKey].node_id.typeString.enable) {
                                    readValue_idStr_float(nodeKey, nameSpaceIndex, (char*)umapNodeSetting[nodeKey].node_id.typeString.value.c_str(), &myData_float[index + i]);
                                }
                                else {
                                    readValue_idNum_float(nodeKey, nameSpaceIndex, umapNodeSetting[nodeKey].node_id.typeNum, &myData_float[index + i]);
                                }
                                S7_SetRealAt(sharedData, SHM_VALUE_START_INDEX + (i * 4), myData_float[index + i]);
                            }
                            break;

                        case PLC_DATA_TYPE_STRING:
                            for (int i = 0; i < noOfValues; i++) {

                                std::string strValue;

                                if (umapNodeSetting[nodeKey].node_id.typeString.enable) {
                                    readValue_idStr_string(nodeKey, nameSpaceIndex, (char*)umapNodeSetting[nodeKey].node_id.typeString.value.c_str(), &strValue);
                                }
                                else {
                                    readValue_idNum_string(nodeKey, nameSpaceIndex, umapNodeSetting[nodeKey].node_id.typeNum, &strValue);
                                }

                                int string_length = (int)strValue.length();
                                myData_string_len[index + i] = string_length;
                                S7_SetDIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 114), string_length);

                                for (int j = 0; j < string_length; j++) {
                                    myData_string_data[index + i][j] = strValue[j];
                                    S7_SetByteAt(sharedData, SHM_VALUE_START_INDEX + (i * 114) + 4 + j, strValue[j]);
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
        }
        readyToStop = true;
    }
}