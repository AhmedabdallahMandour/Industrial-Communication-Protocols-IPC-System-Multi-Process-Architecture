#include "Logs.h"
#include "functions.h"
#include "handlers.h"

// use these functions to update datamapping tags
static void abplc_cyclic_update_datamapping(int cyclic_time) {
    HANDLE threadHandle = GetCurrentThread();
    if (!SetThreadPriority(threadHandle, THREAD_PRIORITY_HIGHEST)) {
        cerr << "Faild to set thread priority" << endl;
    }
    Sleep(5000);

    while (abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX] != ABPLC_PROCESS_CONTROL_START) {}
    while (1) {
        for (const auto& key_operation : abplc_umap_operation_config_metadata) {
            abplc_operation_to_tag(abplc_sharedData, key_operation.first);
        }
        Sleep(cyclic_time);
        if (abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX] == ABPLC_PROCESS_CONTROL_TERMINATE) {
            break;
        }
    }
}
static void s7_cyclic_update_datamapping(int cyclic_time) {
    Sleep(5000);
    while (s7_sharedData[S7_SHM_DIAG_S7_PROCESS_CONTROL_INDEX] != S7_PROCESS_CONTROL_START) {}
    while (1) {

        for (const auto& key_operation : s7_umap_operation_config_metadata) {
            s7_operation_to_tag(s7_sharedData, key_operation.first);
        }
        Sleep(cyclic_time);
        if (s7_sharedData[S7_SHM_DIAG_S7_PROCESS_CONTROL_INDEX] == S7_PROCESS_CONTROL_TERMINATE) {
            break;
        }
    }
}
static void mbtcpc_cyclic_update_datamapping(int cyclic_time) {
    Sleep(5000);
    while (mbtcpc_sharedData[MBTCPC_SHM_DIAG_MBTCPC_PROCESS_CONTROL_INDEX] != MBTCPC_PROCESS_CONTROL_START) {}
    while (1) {

        for (const auto& key_operation : mbtcpc_umap_operation_config_metadata) {
            mbtcpc_operation_to_tag(mbtcpc_sharedData, key_operation.first);
        }
        Sleep(cyclic_time);
        if (mbtcpc_sharedData[MBTCPC_SHM_DIAG_MBTCPC_PROCESS_CONTROL_INDEX] == MBTCPC_PROCESS_CONTROL_TERMINATE) {
            break;
        }
    }
}
static void opcua_cyclic_update_datamapping(int cyclic_time) {
    Sleep(5000);
    while (opcua_sharedData[OPCUA_SHM_DIAG_OPCUA_PROCESS_CONTROL_INDEX] != OPCUA_PROCESS_CONTROL_START) {}
    while (1) {

        for (const auto& key_operation : opcua_umap_operation_config_metadata) {
            opcua_operation_to_tag(opcua_sharedData, key_operation.first);
        }
        Sleep(cyclic_time);
        if (opcua_sharedData[OPCUA_SHM_DIAG_OPCUA_PROCESS_CONTROL_INDEX] == OPCUA_PROCESS_CONTROL_TERMINATE) {
            break;
        }
    }
}
static void tcpc_cyclic_update_datamapping(int cyclic_time) {
    Sleep(5000);
    while (tcpc_sharedData[TCPC_SHM_DIAG_TCPC_PROCESS_CONTROL_INDEX] != TCPC_PROCESS_CONTROL_START) {}
    while (1) {

        for (const auto& key_operation : tcpc_umap_operation_config_metadata) {
            tcpc_operation_to_tag(tcpc_sharedData, key_operation.first);
        }
        Sleep(cyclic_time);
        if (tcpc_sharedData[TCPC_SHM_DIAG_TCPC_PROCESS_CONTROL_INDEX] == TCPC_PROCESS_CONTROL_TERMINATE) {
            break;
        }
    }
}
static void mbtcps_cyclic_update_datamapping(int cyclic_time) {
    Sleep(5000);
    while (mbtcps_sharedData[MBTCPS_SHM_DIAG_MBTCPS_PROCESS_CONTROL_INDEX] != MBTCPS_PROCESS_CONTROL_START) {}
    while (1) {

        for (const auto& key_operation : mbtcps_umap_operation_config_metadata) {
            mbtcps_operation_to_tag(mbtcps_sharedData, key_operation.first);
        }
        Sleep(cyclic_time);
        if (mbtcps_sharedData[MBTCPS_SHM_DIAG_MBTCPS_PROCESS_CONTROL_INDEX] == MBTCPS_PROCESS_CONTROL_TERMINATE) {
            break;
        }
    }
}
static void opcuas_cyclic_update_datamapping(int cyclic_time) {
    Sleep(5000);
    while (opcuas_sharedData[OPCUAS_SHM_DIAG_OPCUAS_PROCESS_CONTROL_INDEX] != OPCUAS_PROCESS_CONTROL_START) {}
    while (1) {

        for (const auto& key_operation : opcuas_umap_operation_config_metadata) {
            opcuas_operation_to_tag(opcuas_sharedData, key_operation.first);
        }
        Sleep(cyclic_time);
        if (opcuas_sharedData[OPCUAS_SHM_DIAG_OPCUAS_PROCESS_CONTROL_INDEX] == OPCUAS_PROCESS_CONTROL_TERMINATE) {
            break;
        }
    }
}

// example functions using abplc as an example:
// 1- apis test (abplc_api_test) with an auxilary function (abplc_my_handle_controller_api) contains apis selection 
// 2- platform test (abplc_platform_test)
// 3- diagnostics function using api (abplc_cyclic_get_diagnostics) 
static void abplc_my_handle_controller_api() {
    int reconnectEnable = 0;
    while (1) {
        int in = 0;
        cout << "Enter Control no:\n 0 to apply\n 1 to stop\n 2 to get all configs\n 3 to execute\n 4 to get connection status\n 5 to connect\n 6 to disconnect\n 7 to reconnect toggle\n 8 to get operation count\n 9 to load\n 10 to get child status " << endl;
        cin >> in;
        if (in == 0) {
            json requestJson, responseJson;
            string api = R"({
	            "type": "industrial_programming_function",
	            "body":
                {
                    "action": "HANDLE_ABPLC_Apply_Data",
                    "data":
                    {
                    }

	            }
            })";
            requestJson = json::parse(api);
            responseJson = API_Test_Fn(requestJson);
            cout << responseJson.dump(4) << endl;
        }
        else if (in == 1) {
            json requestJson, responseJson;
            string api = R"({
	            "type": "industrial_programming_function",
	            "body":
                {
                    "action": "HANDLE_ABPLC_Stop_Process",
                    "data":
                    {
                    }

	            }
            })";
            requestJson = json::parse(api);
            responseJson = API_Test_Fn(requestJson);
            cout << responseJson.dump(4) << endl;
        }
        else if (in == 2) {
            json requestJson, responseJson;
            string api = R"({
	            "type": "industrial_programming_function",
	            "body":
                {
                    "action": "HANDLE_ABPLC_Get_All_Configs",
                    "data":
                    {
                    }

	            }
            })";
            requestJson = json::parse(api);
            responseJson = API_Test_Fn(requestJson);
            cout << responseJson.dump(4) << endl;
        }
        else if (in == 3) {
            json requestJson, responseJson;
            string api = R"({
	            "type": "industrial_programming_function",
	            "body":
                {
                    "action": "HANDLE_ABPLC_Process_Execute",
                    "data":
                    {
                        "id":"operation_tag_dint_1"
                    }

	            }
            })";
            requestJson = json::parse(api);
            responseJson = API_Test_Fn(requestJson);
            cout << responseJson.dump(4) << endl;
        }
        else if (in == 4) {
            json requestJson, responseJson;
            string api = R"({
	            "type": "industrial_programming_function",
	            "body":
                {
                    "action": "HANDLE_ABPLC_Get_Connection_Statuses",
                    "data":
                    {
                    }

	            }
            })";
            requestJson = json::parse(api);
            responseJson = API_Test_Fn(requestJson);
            cout << responseJson.dump(4) << endl;
        }
        else if (in == 5) {
            json requestJson, responseJson;
            string api = R"({
	            "type": "industrial_programming_function",
	            "body":
                {
                    "action": "HANDLE_ABPLC_Tag_Connect",
                    "data":
                    {
                        "id":"tag_dint_1"
                    }

	            }
            })";
            requestJson = json::parse(api);
            responseJson = API_Test_Fn(requestJson);
            cout << responseJson.dump(4) << endl;
        }
        else if (in == 6) {
            json requestJson, responseJson;
            string api = R"({
	            "type": "industrial_programming_function",
	            "body":
                {
                    "action": "HANDLE_ABPLC_Tag_Disconnect",
                    "data":
                    {
                        "id":"tag_dint_1"
                    }

	            }
            })";
            requestJson = json::parse(api);
            responseJson = API_Test_Fn(requestJson);
            cout << responseJson.dump(4) << endl;
        }
        else if (in == 7) {
            json requestJson, responseJson;
            string api;
            if (reconnectEnable) {
                api = R"({
	            "type": "industrial_programming_function",
	            "body":
                {
                    "action": "HANDLE_ABPLC_Tag_Reconnect",
                    "data":
                    {
                        "id":"tag_dint_1",
                        "enable":true

                    }

	            }
            })";
            }
            else {
                api = R"({
	            "type": "industrial_programming_function",
	            "body":
                {
                    "action": "HANDLE_ABPLC_Tag_Reconnect",
                    "data":
                    {
                        "id":"tag_dint_1",
                        "enable":false

                    }

	            }
            })";
            }
            reconnectEnable ^= 1;
            requestJson = json::parse(api);
            responseJson = API_Test_Fn(requestJson);
            cout << responseJson.dump(4) << endl;
        }
        else if (in == 8) {
            json requestJson, responseJson;
            string api = R"({
	            "type": "industrial_programming_function",
	            "body":
                {
                    "action": "HANDLE_ABPLC_Get_Operation_Count",
                    "data":
                    {
                    }

	            }
            })";
            requestJson = json::parse(api);
            responseJson = API_Test_Fn(requestJson);
            cout << responseJson.dump(4) << endl;
        }
        else if (in == 9) {
            json requestJson, responseJson;
            string load = R"({
	            "type": "industrial_programming_function",
	            "body":
                {
                    "action": "HANDLE_ABPLC_Load_All_Configs",
                    "data":
                    {
                        "path":"D:/industrial_comm_protocols.json"
                    }

	            }
            })";
            requestJson = json::parse(load);
            responseJson = API_Test_Fn(requestJson);
            cout << responseJson.dump(4) << endl;
        }
        else if (in == 10) {
            json requestJson, responseJson;
            string api = R"({
	            "type": "industrial_programming_function",
	            "body":
                {
                    "action": "HANDLE_ABPLC_Get_Child_Status",
                    "data":
                    {
                    }

	            }
            })";
            requestJson = json::parse(api);
            responseJson = API_Test_Fn(requestJson);
            cout << responseJson.dump(4) << endl;
        }
        else {}
        cout << endl;
    }
}
static void abplc_cyclic_get_diagnostics(int cyclic_time) {
    Sleep(5000);
    while (abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX] != ABPLC_PROCESS_CONTROL_START) {}
    json requestJson, responseJson;
    string getDiagnostics = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Get_Diagnostics",
        "data":
        {
        }
	}
})";
    requestJson = json::parse(getDiagnostics);
    while (1) {
        responseJson = API_Test_Fn(requestJson);
        cout << responseJson.dump(4) << endl;
        Sleep(cyclic_time);
        //if (abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX] == ABPLC_PROCESS_CONTROL_TERMINATE) {
        //    break;
        //}
    }
}
static void abplc_api_test() {
    abplc_init_sharedMemory_Events();
    initializeHandlerMap();
    initializeTypesMap();

#pragma region ABPLC_APIs

    json requestJson, responseJson;
    string addServer = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Create_Server",
        "data":
        {
        "server_name":"PLC1",
        "protocol": "ab_eip",
        "ip": "192.168.1.20",
        "cpu_backplane":1,
        "cpu_slot":1,
        "cpu_type": "LGX"
        }
	}
})";
    string deleteAllServers = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Delete_All_Server_Configs",
        "data":
        {
        }
	}
})";
    string addDataMapping = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Create_Operartion_Data_Mapping",
        "data":
            {
            "id":"datamapping1",
            "operation_key": "operation1",
            "index": 0,
            "byte_offset": 0,
            "bit_offset": 0,
            "tag_key": "ST0000"
        }
	}
})";
    string addDataMapping2 = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Create_Operartion_Data_Mapping",
        "data":
            {
            "id":"datamapping2",
            "operation_key": "operation5",
            "index": 0,
            "byte_offset": 0,
            "bit_offset": 0,
            "tag_key": "II0000"
        }
	}
})";
    string addTag = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Create_Tag",
        "data":
        {
            "id":"tag1_1234",
            "server_name":"PLC1",
            "full_tag_name_enable":true,
            "full_tag_name": "castID",
            "tag_location":"Local",
            "tag_slot":3,
            "tag_type":"O",
            "tag_array_name":"Data",
            "tag_array_index":0,
            "data_type":"STRING",
            "element_size":114,
            "element_count":1,
            "mandatory": true,
            "auto_reconnect": true,
            "creating_timout_ms": 5000
        }
	}
})";
    string addTag2 = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Create_Tag",
        "data":
        {
            "id":"tag2_1234",
            "server_name":"PLC1",
            "full_tag_name_enable":true,
            "full_tag_name": "SowNumber",
            "tag_location":"Local",
            "tag_slot":3,
            "tag_type":"O",
            "tag_array_name":"Data",
            "tag_array_index":0,
            "data_type":"DINT",
            "element_size":4,
            "element_count":1,
            "mandatory": true,
            "auto_reconnect": true,
            "creating_timout_ms": 5000
        }
	}
})";
    string addTag3 = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Create_Tag",
        "data":
        {
            "id":"tag3_1234",
            "server_name":"PLC1",
            "full_tag_name_enable":true,
            "full_tag_name": "SeqNumber",
            "tag_location":"Local",
            "tag_slot":3,
            "tag_type":"O",
            "tag_array_name":"Data",
            "tag_array_index":0,
            "data_type":"DINT",
            "element_size":4,
            "element_count":1,
            "mandatory": true,
            "auto_reconnect": true,
            "creating_timout_ms": 5000
        }
	}
})";
    string addTag4 = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Create_Tag",
        "data":
        {
            "id":"tag4_1234",
            "server_name":"PLC1",
            "full_tag_name_enable":true,
            "full_tag_name": "Seqnumber_Reply",
            "tag_location":"Local",
            "tag_slot":3,
            "tag_type":"O",
            "tag_array_name":"Data",
            "tag_array_index":0,
            "data_type":"DINT",
            "element_size":4,
            "element_count":1,
            "mandatory": true,
            "auto_reconnect": true,
            "creating_timout_ms": 5000
        }
	}
})";
    string addTag5 = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Create_Tag",
        "data":
        {
            "id":"tag5_1234",
            "server_name":"PLC1",
            "full_tag_name_enable":true,
            "full_tag_name": "Decision",
            "tag_location":"Local",
            "tag_slot":3,
            "tag_type":"O",
            "tag_array_name":"Data",
            "tag_array_index":0,
            "data_type":"DINT",
            "element_size":4,
            "element_count":1,
            "mandatory": true,
            "auto_reconnect": true,
            "creating_timout_ms": 5000
        }
	}
})";
    string getOperation = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Get_Single_Operation_Config",
        "data":
        {
            "id":"operation1"
        }
	}
})";
    string getAllOperations = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Get_All_Operation_Configs",
        "data":
        {
        }
	}
})";
    string addOperation = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Create_Operation",
        "data":
            {
            "id":"operation1",
            "tag_name": "tag1_1234",
            "operation_type": 0,
            "operation_mode": 1,
            "on_write_new_value": false,
            "cyclic_time": 1000,
            "on_change_bool_index": 0,
            "timout_ms": 5000
        }
	}
})";
    string addOperation2 = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Create_Operation",
        "data":
            {
            "id":"operation2",
            "tag_name": "tag2_1234",
            "operation_type": 0,
            "operation_mode": 1,
            "on_write_new_value": false,
            "cyclic_time": 1000,
            "on_change_bool_index": 0,
            "timout_ms": 5000
        }
	}
})";
    string addOperation3 = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Create_Operation",
        "data":
            {
            "id":"operation3",
            "tag_name": "tag3_1234",
            "operation_type": 0,
            "operation_mode": 1,
            "on_write_new_value": false,
            "cyclic_time": 1000,
            "on_change_bool_index": 0,
            "timout_ms": 5000
        }
	}
})";
    string addOperation4 = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Create_Operation",
        "data":
            {
            "id":"operation4",
            "tag_name": "tag4_1234",
            "operation_type": 1,
            "operation_mode": 1,
            "on_write_new_value": false,
            "cyclic_time": 1000,
            "on_change_bool_index": 0,
            "timout_ms": 5000
        }
	}
})";
    string addOperation5 = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Create_Operation",
        "data":
            {
            "id":"operation5",
            "tag_name": "tag5_1234",
            "operation_type": 1,
            "operation_mode": 1,
            "on_write_new_value": false,
            "cyclic_time": 1000,
            "on_change_bool_index": 0,
            "timout_ms": 5000
        }
	}
})";
    string updateOperation = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Update_Operation",
        "data":
            {
            "id":"operation1",
            "tag_name": "tag1_1234",
            "operation_type": 1,
            "operation_mode": 0,
            "on_write_new_value": false,
            "cyclic_time": 1000,
            "on_change_bool_index": 0,
            "timout_ms": 5000
        }
	}
})";
    string deleteOperation = R"({
	"type": "industrial_programming_function",
	"body":
    {
        "action": "HANDLE_ABPLC_Delete_Operation",
        "data":
            {
            "id":"operation1"
        }
	}
})";
#pragma endregion ABPLC_APIs

    // run the apis from the requests above

    try {

#pragma region ABPLC_Requests

        //requestJson = json::parse(addServer);
        //responseJson = API_Test_Fn(requestJson);
        //cout << responseJson.dump(4) << endl;
        //cout << "===========================================" << endl;
        //requestJson = json::parse(addTag);
        //responseJson = API_Test_Fn(requestJson);
        //cout << responseJson.dump(4) << endl;
        //requestJson = json::parse(addTag2);
        //responseJson = API_Test_Fn(requestJson);
        //cout << responseJson.dump(4) << endl;
        //requestJson = json::parse(addTag3);
        //responseJson = API_Test_Fn(requestJson);
        //cout << responseJson.dump(4) << endl;
        //requestJson = json::parse(addTag4);
        //responseJson = API_Test_Fn(requestJson);
        //cout << responseJson.dump(4) << endl;
        //requestJson = json::parse(addTag5);
        //responseJson = API_Test_Fn(requestJson);
        //cout << responseJson.dump(4) << endl;
        //cout << "===========================================" << endl;
        //requestJson = json::parse(addOperation);
        //responseJson = API_Test_Fn(requestJson);
        //cout << responseJson.dump(4) << endl;
        //requestJson = json::parse(addOperation2);
        //responseJson = API_Test_Fn(requestJson);
        //cout << responseJson.dump(4) << endl;
        //requestJson = json::parse(addOperation3);
        //responseJson = API_Test_Fn(requestJson);
        //cout << responseJson.dump(4) << endl;
        //requestJson = json::parse(addOperation4);
        //responseJson = API_Test_Fn(requestJson);
        //cout << responseJson.dump(4) << endl;
        //requestJson = json::parse(addOperation5);
        //responseJson = API_Test_Fn(requestJson);
        //cout << responseJson.dump(4) << endl;
        //cout << "===========================================" << endl;
        //requestJson = json::parse(addDataMapping);
        //responseJson = API_Test_Fn(requestJson);
        //cout << responseJson.dump(4) << endl;
        //requestJson = json::parse(addDataMapping2);
        //responseJson = API_Test_Fn(requestJson);
        //cout << responseJson.dump(4) << endl;

#pragma endregion ABPLC_Requests

    }
    catch (const json::parse_error& e) {
        std::cerr << "JSON parse error: " << e.what() << std::endl;
    }
    thread t1(abplc_runChildProcess);
    thread t2(abplc_my_handle_controller_api);
    thread t3(abplc_cyclic_get_diagnostics, 30000);
    t1.join();
    t2.join();
    t3.join();

}
static void abplc_platform_test() {
    abplc_init_sharedMemory_Events();
    initializeHandlerMap();
    initializeTypesMap();


    thread t1(abplc_runChildProcess);

    json data;
    data["path"] = "D:/industrial_comm_protocols.json";
    abplc_load_all_configs(data);
    abplc_apply_action();

    //use the vector method
    thread t4(abplc_cyclic_update_datamapping, 5000); // send diagnostics request every specific time

    //abplc test
    while (true) {
        if (abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX] != ABPLC_PROCESS_CONTROL_TERMINATE) {
            Sleep(5000);
            globalInt32Tags["II0003"] = 456;
            cout << "globalStringTags[\"ST0001\"] = " << globalStringTags["ST0001"] << endl;
            cout << "globalInt32Tags[\"II0000\"] = " << globalInt32Tags["II0000"] << endl;
        }
    }



    t1.join();
    t4.join();

}





int main() {

    abplc_platform_test();
    return 0;

}


