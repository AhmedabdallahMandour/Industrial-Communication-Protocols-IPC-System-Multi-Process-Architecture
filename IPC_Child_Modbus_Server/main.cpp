#include "CompleteModbusTCPIPServer.h"
HANDLE startEvent, endEvent, ackEvent, hMapFile, hMapFileConfig;
string shmConfigName, childId, shmDiagName;
std::string* serverNames, * serverIps;

vector<mutex> serversMutex;



int main(int argc, char* argv[])
{

	//NEW
    HANDLE threadHandle = GetCurrentThread();
    if (!SetThreadPriority(threadHandle, THREAD_PRIORITY_HIGHEST)) {
        cerr << "Faild to set thread priority" << endl;
        return -1;
    }

    if (argc < 3) {
        std::cerr << "Usage: IPC_Child <parameter>" << std::endl;
        return -1;
    }

    shmConfigName = argv[1];
    childId = argv[2];
    shmDiagName = argv[3];

    std::wstring shmConfigNameW(shmConfigName.begin(), shmConfigName.end());
    std::wstring shmDiagNameW(shmDiagName.begin(), shmDiagName.end());
    std::wstring childIdW(childId.begin(), childId.end());

    std::wstring SHMNameW = L"Global\\MySharedMemoryMBTCPS" + childIdW;
    std::wstring EventStartW = L"Global\\MyEventStartMBTCPS" + childIdW;
    std::wstring EventEndW = L"Global\\MyEventEndMBTCPS" + childIdW;
    std::wstring EventAckW = L"Global\\MyEventAckMBTCPS" + childIdW;

    SHM_NAME = (LPCWSTR)SHMNameW.c_str();
    MBTCPS_EVENT_START = (LPCWSTR)EventStartW.c_str();
    MBTCPS_EVENT_END = (LPCWSTR)EventEndW.c_str();
    MBTCPS_EVENT_ACK = (LPCWSTR)EventAckW.c_str();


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
        return -1;
    }

    // Open event objects for synchronization
    startEvent = OpenEvent(EVENT_MODIFY_STATE | SYNCHRONIZE, FALSE, MBTCPS_EVENT_START);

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
    endEvent = OpenEvent(EVENT_MODIFY_STATE | SYNCHRONIZE, FALSE, MBTCPS_EVENT_END);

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
    ackEvent = OpenEvent(EVENT_MODIFY_STATE | SYNCHRONIZE, FALSE, MBTCPS_EVENT_ACK);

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


    serverNames = new std::string[serJson.size()];
    serverIps = new std::string[serJson.size()];
    serverSettingValidation validationResult = server_add_configuration_json(serJson, &serverIps, &serverNames);
    if (validationResult != serverSettingValidation::valid_server) {
        cerr << "Validation Error" << endl;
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

    thread t2(updateServersConnctionStatus);
    readyToOperate = true;

    SetEvent(startEvent);
    bool exitFlag = false;

    while ((!exitFlag) || !readyToStop) {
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
                Sleep(100);
                json serversStatusesJson;
                string statusJsonString = R"( {"type": "connectionStatus", "statuses": {}} )";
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
    t2.detach(); // to clean up HANDLES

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


void syncWithTheParent() {
    HANDLE threadHandle = GetCurrentThread();
    if (!SetThreadPriority(threadHandle, THREAD_PRIORITY_HIGHEST)) {
        cerr << "Faild to set thread priority" << endl;
        return;
    }
    
    long index = 0;
    uint8_t dataTypeReq = 0;
    uint8_t ReadWriteReq = 0;
    long noOfValues = 0;
    long serverId = 0;
    typedef union {
        uint16_t uint16_val;
        uint8_t uint8_val;
    } multi_t;

    multi_t Value = { 0 };
    DWORD WaitForSingleObjectRes = 0;
    while (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] != PROCESS_CONTROL_TERMINATE) {
        if ((sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] == PROCESS_CONTROL_START) && readyToOperate) {
            WaitForSingleObjectRes = WaitForSingleObject(ackEvent, 1000);
            if (WaitForSingleObjectRes == WAIT_OBJECT_0) {
                ResetEvent(ackEvent);
                readyToStop = false;

                index = S7_GetDIntAt(sharedData, 0);
                dataTypeReq = S7_GetByteAt(sharedData, 4);
                ReadWriteReq = S7_GetByteAt(sharedData, 5); // 0 ==> read , 1 ==> write
                noOfValues = S7_GetDIntAt(sharedData, 6);
                serverId = S7_GetDIntAt(sharedData, SHM_SERVER_ID_INDEX);

                string myKey = "";
                for (const auto& key_serverSetting : umapServerSetting) {
                    if (key_serverSetting.second.id == serverId) {
                        myKey = key_serverSetting.first;
                        break;
                    }
                }
                if (myKey != "") {
                    switch (ReadWriteReq) {
                    case WRITE:
                        switch (dataTypeReq) {
                        case MODBUS_DATA_TYPE_REGISTERS:
                            for (int i = 0; i < noOfValues; i++) {
                                Value.uint16_val = S7_GetUIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2));
                                std::lock_guard<std::mutex> lock(*umapServerDataMapMutex[myKey]);
                                umapServerDataMap[myKey]->tab_registers[index + i] = Value.uint16_val;
                            }
                            break;
                        case MODBUS_DATA_TYPE_INPUT_REGISTERS:
                            for (int i = 0; i < noOfValues; i++) {
                                Value.uint16_val = S7_GetUIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2));
                                std::lock_guard<std::mutex> lock(*umapServerDataMapMutex[myKey]);
                                umapServerDataMap[myKey]->tab_input_registers[index + i] = Value.uint16_val;
                            }
                            break;
                        case MODBUS_DATA_TYPE_BITS:
                            for (int i = 0; i < noOfValues; i++) {
                                Value.uint8_val = S7_GetByteAt(sharedData, SHM_VALUE_START_INDEX + i);
                                std::lock_guard<std::mutex> lock(*umapServerDataMapMutex[myKey]);
                                umapServerDataMap[myKey]->tab_bits[index + i] = Value.uint8_val;
                            }
                            break;
                        case MODBUS_DATA_TYPE_INPUT_BITS:
                            for (int i = 0; i < noOfValues; i++) {
                                Value.uint8_val = S7_GetByteAt(sharedData, SHM_VALUE_START_INDEX + i);
                                std::lock_guard<std::mutex> lock(*umapServerDataMapMutex[myKey]);
                                umapServerDataMap[myKey]->tab_input_bits[index + i] = Value.uint8_val;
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
                            for (int i = 0; i < noOfValues; i++) {
                                std::lock_guard<std::mutex> lock(*umapServerDataMapMutex[myKey]);
                                Value.uint16_val = umapServerDataMap[myKey]->tab_registers[index + i];
                                S7_SetUIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2), Value.uint16_val);
                            }
                            break;
                        case MODBUS_DATA_TYPE_INPUT_REGISTERS:
                            for (int i = 0; i < noOfValues; i++) {
                                std::lock_guard<std::mutex> lock(*umapServerDataMapMutex[myKey]);
                                Value.uint16_val = umapServerDataMap[myKey]->tab_input_registers[index + i];
                                S7_SetUIntAt(sharedData, SHM_VALUE_START_INDEX + (i * 2), Value.uint16_val);
                            }
                            break;
                        case MODBUS_DATA_TYPE_BITS:
                            for (int i = 0; i < noOfValues; i++) {
                                std::lock_guard<std::mutex> lock(*umapServerDataMapMutex[myKey]);
                                Value.uint8_val = umapServerDataMap[myKey]->tab_bits[index + i];
                                S7_SetByteAt(sharedData, SHM_VALUE_START_INDEX + i, Value.uint8_val);
                            }
                            break;
                        case MODBUS_DATA_TYPE_INPUT_BITS:
                            for (int i = 0; i < noOfValues; i++) {
                                std::lock_guard<std::mutex> lock(*umapServerDataMapMutex[myKey]);
                                Value.uint8_val = umapServerDataMap[myKey]->tab_input_bits[index + i];
                                S7_SetByteAt(sharedData, SHM_VALUE_START_INDEX + i, Value.uint8_val);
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
                }
                else {
                    cerr << "invalid server Key" << endl;
                }
                SetEvent(endEvent);

            }
        }
        readyToStop = true;
    }

}


void updateServersConnctionStatus() {
    bool changeFlag = false;
    vector<client_socket_t> connClients;
    string connectedClients;
    string disconnectedClient;
    char ip_str[22];
    string temp;
    long old_connClients=0;
    while ((sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] != PROCESS_CONTROL_TERMINATE) && (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] != PROCESS_CONTROL_RECONFIG)) {
        if (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] == PROCESS_CONTROL_START) {
            changeFlag = false;
            connectedClients = "";
            old_connClients = S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CLIENTS_INDEX);


            json clientsStatusesJson,clientsStatus;
            string statusesJsonString = R"( {"type": "clinetConnectionStatus", "statuses": {}} )";
            try {
                clientsStatusesJson = json::parse(statusesJsonString);
            }
            catch (const json::parse_error& e) {
                std::cerr << "JSON parse error: " << e.what() << std::endl;
            }

            int clientIndex = 0;
            vector<client_socket_t> ConnectedClientsPerServer;
            for (const auto& key_serverSetting : umapServerSetting) {
                ConnectedClientsPerServer = connected_clients_data_per_server(key_serverSetting.first);
                clientIndex = 0;
                for (const auto& connClient : ConnectedClientsPerServer) {
                        clientsStatus["client" + clientIndex]["address"] = (string)inet_ntop(AF_INET, &(connClient.client_address.sin_addr), ip_str, INET_ADDRSTRLEN);
                        clientsStatus["client" + clientIndex]["port"] = to_string(ntohs(connClient.client_address.sin_port));
                        clientsStatus["client" + clientIndex]["socket"] = to_string(connClient.client_socket);
                        clientIndex++;
                    }
                if (ConnectedClientsPerServer.size() == 0) {
                    continue;
                }
                clientsStatusesJson["statuses"][key_serverSetting.first].update(clientsStatus, true);
            }

            int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_CONN_CLIENTS_COUNT, clientsStatusesJson, SHM_DIAG_CONN_CLIENTS_COUNT_MAX_SIZE);
            if (size) {
                S7_SetDIntAt(sharedData, SHM_DIAG_CONN_CLIENTS_COUNT_SIZE, size);
            }



            connClients = get_all_connected_clients();
            if (old_connClients != connClients.size()) {
                for (const auto& connClient : connClients) {
                    
                    connectedClients.append(" add: " + (string)inet_ntop(AF_INET, &(connClient.client_address.sin_addr), ip_str, INET_ADDRSTRLEN) + " : " + to_string(ntohs(connClient.client_address.sin_port)) + " socket: " + to_string(connClient.client_socket) + ',');
                }
                if (connClients.size()) {
                    connectedClients.pop_back();
                }
                S7_SetDIntAt(sharedData, SHM_DIAG_CONN_CLIENTS_INDEX, connClients.size());
                changeFlag = true;
            }
            if (changeFlag) {
                // the access to this function is mutually exclusive
                std::lock_guard<std::mutex> guard(myMutex);
                diagLogJson("Process "+ childId, "No of connected clients: " + to_string(connClients.size()) + connectedClients);
            }
        }
    }
}

