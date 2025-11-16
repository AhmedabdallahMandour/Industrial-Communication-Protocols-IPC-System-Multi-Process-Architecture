#pragma once
#include "functions.h"
//ABPLC
json HANDLE_ABPLC_Create_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "server_name", "protocol", "ip","cpu_backplane", "cpu_slot", "cpu_type" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // server_name
			if (abplc_umap_server_config_metadata.find(j["server_name"]) != abplc_umap_server_config_metadata.end()) {
				errorDetails.push_back("server name already exists : " + j["server_name"].get<std::string>());
			}
			else {
				regex pattern_server_name("^.{1,40}$");
				if (!regex_match(j["server_name"].get<std::string>(), pattern_server_name)) {
					errorDetails.push_back("invalid server name (min 1 char - max 40 char)" + j["server_name"].get<std::string>());
				}
			}
			break;
		case 1: //protocol
		{
			regex pattern_protocol("^.{1,40}$");
			if (!regex_match(j["protocol"].get<std::string>(), pattern_protocol)) {
				errorDetails.push_back("invalid protocol (min 1 char - max 40 char)" + j["protocol"].get<std::string>());
			}
		}
			break;
		case 2: //ip
		{
			regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
			if (!regex_match(j["ip"].get<std::string>(), pattern_ip)) {
				errorDetails.push_back("invalid ip (xxx.xxx.xxx.xxx)" + j["ip"].get<std::string>());
			}
		}
			break;
		case 3: //cpu_backplane
		{
			regex pattern_cpu_backplane("^[0-4]$");
			if (!regex_match(to_string(INT(j["cpu_backplane"])), pattern_cpu_backplane)) {
				errorDetails.push_back("invalid cpu  backplane (range: 0 ~ 4)" + to_string(INT(j["cpu_backplane"])));
			}
		}
			break;
		case 4: //cpu_slot
		{
			regex pattern_cpu_slot("^(0|1[0-8]|[1-9])$");
			if (!regex_match(to_string(INT(j["cpu_slot"])), pattern_cpu_slot)) {
				errorDetails.push_back("invalid cpu slot (range: 0 ~ 18)" + to_string(INT(j["cpu_slot"])));
			}
		}
			break;
		case 5: //cpu_type
		{
			regex pattern_cpu_type("^.{1,40}$");
			if (!regex_match(j["cpu_type"].get<std::string>(), pattern_cpu_type)) {
				errorDetails.push_back("invalid cpu type (min 1 char - max 40 char)" + j["cpu_type"].get<std::string>());
			}
		}
			break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Create_Server";
		jsonResponse["data"]["message"] = "create server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_umap_server_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Create_Server";
			jsonResponse["data"]["message"] = "create server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Create_Server";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Update_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "server_name", "protocol", "ip","cpu_backplane", "cpu_slot", "cpu_type" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // server_name
			if (abplc_umap_server_config_metadata.find(j["server_name"]) == abplc_umap_server_config_metadata.end()) {
				errorDetails.push_back("server name not exists:" + j["server_name"].get<std::string>());
			}
			else {
				regex pattern_server_name("^.{1,40}$");
				if (!regex_match(j["server_name"].get<std::string>(), pattern_server_name)) {
					errorDetails.push_back("invalid server name (min 1 char - max 40 char)" + j["server_name"].get<std::string>());
				}
			}
			break;
		case 1: //protocol
		{
			regex pattern_protocol("^.{1,40}$");
			if (!regex_match(j["protocol"].get<std::string>(), pattern_protocol)) {
				errorDetails.push_back("invalid protocol (min 1 char - max 40 char)" + j["protocol"].get<std::string>());
			}
		}
		break;
		case 2: //ip
		{
			regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
			if (!regex_match(j["ip"].get<std::string>(), pattern_ip)) {
				errorDetails.push_back("invalid ip (xxx.xxx.xxx.xxx)" + j["ip"].get<std::string>());
			}
		}
		break;
		case 3: //cpu_backplane
		{
			regex pattern_cpu_backplane("^[0-4]$");
			if (!regex_match(to_string(INT(j["cpu_backplane"])), pattern_cpu_backplane)) {
				errorDetails.push_back("invalid cpu  backplane (range: 0 ~ 4)" + to_string(INT(j["cpu_backplane"])));
			}
		}
		break;
		case 4: //cpu_slot
		{
			regex pattern_cpu_slot("^(0|1[0-8]|[1-9])$");
			if (!regex_match(to_string(INT(j["cpu_slot"])), pattern_cpu_slot)) {
				errorDetails.push_back("invalid cpu slot (range: 0 ~ 18)" + to_string(INT(j["cpu_slot"])));
			}
		}
		break;
		case 5: //cpu_type
		{
			regex pattern_cpu_type("^.{1,40}$");
			if (!regex_match(j["cpu_type"].get<std::string>(), pattern_cpu_type)) {
				errorDetails.push_back("invalid cpu type (min 1 char - max 40 char)" + j["cpu_type"].get<std::string>());
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Update_Server";
		jsonResponse["data"]["message"] = "update server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_umap_server_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Update_Server";
			jsonResponse["data"]["message"] = "update server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Update_Server";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Delete_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = {"server_name"};
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (abplc_umap_server_config_metadata.find(j["server_name"]) == abplc_umap_server_config_metadata.end()) {
			errorDetails.push_back("server name not exists:" + j["server_name"].get<std::string>());
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Delete_Server";
		jsonResponse["data"]["message"] = "delete server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_umap_server_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Delete_Server";
			jsonResponse["data"]["message"] = "delete server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Delete_Server";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Get_Single_Server_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "server_name" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (abplc_umap_server_config_metadata.find(j["server_name"]) == abplc_umap_server_config_metadata.end()) {
			errorDetails.push_back("server name not exists:" + j["server_name"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_Single_Server_Config";
		jsonResponse["data"]["message"] = "getting server config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = abplc_umap_server_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Get_Single_Server_Config";
			jsonResponse["data"]["message"] = "getting server config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_Single_Server_Config";
		jsonResponse["data"]["message"] = "getting server config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Get_All_Server_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = abplc_umap_server_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the servers map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_All_Server_Configs";
		jsonResponse["data"]["message"] = "getting all server configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_ABPLC_Get_All_Server_Configs";
	jsonResponse["data"]["message"] = "getting all server configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_ABPLC_Delete_All_Server_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = abplc_umap_server_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the servers map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Delete_All_Server_Configs";
		jsonResponse["data"]["message"] = "delete all server configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_ABPLC_Delete_All_Server_Configs";
	jsonResponse["data"]["message"] = "delete all server configs done";
	return jsonResponse;
}
json HANDLE_ABPLC_Create_Tag(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "server_name", "full_tag_name_enable","full_tag_name", "tag_location", "tag_slot","tag_type","tag_array_name",
						"tag_array_index","data_type","element_size","element_count","creating_timout_ms", "mandatory", "auto_reconnect"};
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 3 && to_string(INT(j["full_tag_name_enable"])) == "0") { // the full_tag_name is not required if full_tag_name_enable is false
			continue;
		}
		if ((i == 4 || i == 5 || i == 6 || i == 7 || i == 8) && to_string(INT(j["full_tag_name_enable"])) == "1") { // the tag parameters are not required if full_tag_name_enable is true
			continue;
		}
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (abplc_umap_tag_config_metadata.find(j["id"]) != abplc_umap_tag_config_metadata.end()) {
				errorDetails.push_back("tag id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid tag id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_name
			if (abplc_umap_server_config_metadata.find(j["server_name"]) == abplc_umap_server_config_metadata.end()) {
				errorDetails.push_back("server name not exists:" + j["server_name"].get<std::string>());
			}
			break;
		case 2: //full_tag_name_enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["full_tag_name_enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid full tag name enable value (true - false)" + to_string(INT(j["full_tag_name_enable"])));
			}
		}
			break;
		case 3: //full_tag_name
		{
			regex pattern_full_tag_name("^.{1,40}$");
			if (!regex_match(j["full_tag_name"].get<std::string>(), pattern_full_tag_name)) {
				errorDetails.push_back("invalid full tag name (min 1 char - max 40 char)" + j["full_tag_name"].get<std::string>());
			}
		}
			break;
		case 4: //tag_location
		{
			regex pattern_tag_location("^(Local|Remote)$");
			if (!regex_match(j["tag_location"].get<std::string>(), pattern_tag_location)) {
				errorDetails.push_back("invalid tag location (Local - Remote)" + j["tag_location"].get<std::string>());
			}
		}
			break;
		case 5: //tag_slot
		{
			regex pattern_tag_slot("^(0|1[0-8]|[1-9])$");
			if (!regex_match(to_string(INT(j["tag_slot"])), pattern_tag_slot)) {
				errorDetails.push_back("invalid tag slot (range: 0 ~ 18)" + to_string(INT(j["tag_slot"])));
			}
		}
			break;
		case 6: //tag_type
		{
			regex pattern_tag_type("^(O|I|C)$");
			if (!regex_match(j["tag_type"].get<std::string>(), pattern_tag_type)) {
				errorDetails.push_back("invalid tag type (O - I - C)" + j["tag_type"].get<std::string>());
			}
		}
			break;
		case 7: //tag_array_name
		{
			regex pattern_tag_array_name("^.{1,40}$");
			if (!regex_match(j["tag_array_name"].get<std::string>(), pattern_tag_array_name)) {
				errorDetails.push_back("invalid tag array name (min 1 char - max 40 char)" + j["tag_array_name"].get<std::string>());
			}
		}
			break;
		case 8: //tag_array_index
		{
			regex pattern_tag_array_index("^([0-9]|[1-9][0-9]{1,4})$");
			if (!regex_match(to_string(INT(j["tag_array_index"])), pattern_tag_array_index)) {
				errorDetails.push_back("invalid tag array index (range: 0 ~ 99,999)" + to_string(INT(j["tag_array_index"])));
			}
		}
			break;
		case 9: //data_type
		{
			regex pattern_data_type("^(BIT|SINT|INT|LONG|STRING|DINT|REAL)$");
			if (!regex_match(j["data_type"].get<std::string>(), pattern_data_type)) {
				errorDetails.push_back("invalid data type (BIT-SINT-INT-LONG-STRING-DINT-REAL)" + j["data_type"].get<std::string>());
			}
		}
			break;
		case 10: //element_size
		{
			if (   ((j["data_type"].get<std::string>() == "BIT" || j["data_type"].get<std::string>() == "SINT") && to_string(INT(j["element_size"])) != "1")
				|| ((j["data_type"].get<std::string>() == "INT") && to_string(INT(j["element_size"])) != "2")
				|| ((j["data_type"].get<std::string>() == "REAL" || j["data_type"].get<std::string>() == "DINT") && to_string(INT(j["element_size"])) != "4")
				|| ((j["data_type"].get<std::string>() == "STRING") && to_string(INT(j["element_size"])) != "114")
				)
			{
				errorDetails.push_back("invalid element size (based on  data_type ('INT':2,'LONG':8,'STRING':114,'DINT':4,'REAL':4,'BIT':1,'SINT':1 ))" + j["element_size"].get<std::string>());
			}
		}
			break;
		case 11: //element_count
		{
			regex pattern_element_count("^([1-9][0-9]{0,4})$");
			if (!regex_match(to_string(INT(j["element_size"])), pattern_element_count)) {
				errorDetails.push_back("invalid element count (range: 1 ~ 99,999)" + to_string(INT(j["element_size"])));
			}
		}
			break;
		case 12: //creating_timout_ms
		{
			regex pattern_creating_timout_ms("^([1-9][0-9]{2,4})$");
			if (!regex_match(to_string(INT(j["creating_timout_ms"])), pattern_creating_timout_ms)) {
				errorDetails.push_back("invalid creating timout ms (range: 100 ~ 99,999)" + to_string(INT(j["creating_timout_ms"])));
			}
		}
		break;
		case 13: //mandatory
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["mandatory"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid mandatory value (true - false)" + to_string(INT(j["mandatory"])));
			}
		}
		break;
		case 14: //auto_reconnect
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["auto_reconnect"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid auto reconnect value (true - false)" + to_string(INT(j["auto_reconnect"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Create_Tag";
		jsonResponse["data"]["message"] = "create tag fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_umap_tag_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the tags map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Create_Tag";
			jsonResponse["data"]["message"] = "create tag fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Create_Tag";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Update_Tag(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "server_name", "full_tag_name_enable","full_tag_name", "tag_location", "tag_slot","tag_type","tag_array_name",
						"tag_array_index","data_type","element_size","element_count","creating_timout_ms", "mandatory", "auto_reconnect"};
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 3 && to_string(INT(j["full_tag_name_enable"])) == "0") { // the full_tag_name is not required if full_tag_name_enable is false
			continue;
		}
		if ((i == 4 || i == 5 || i == 6 || i == 7 || i == 8) && to_string(INT(j["full_tag_name_enable"])) == "1") { // the tag parameters are not required if full_tag_name_enable is true
			continue;
		}
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (abplc_umap_tag_config_metadata.find(j["id"]) == abplc_umap_tag_config_metadata.end()) {
				errorDetails.push_back("tag id not exists:" + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid tag id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_name
			if (abplc_umap_server_config_metadata.find(j["server_name"]) == abplc_umap_server_config_metadata.end()) {
				errorDetails.push_back("server name not exists:" + j["server_name"].get<std::string>());
			}
			break;
		case 2: //full_tag_name_enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["full_tag_name_enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid full tag name enable value (true - false)" + to_string(INT(j["full_tag_name_enable"])));
			}
		}
		break;
		case 3: //full_tag_name
		{
			regex pattern_full_tag_name("^.{1,40}$");
			if (!regex_match(j["full_tag_name"].get<std::string>(), pattern_full_tag_name)) {
				errorDetails.push_back("invalid full tag name (min 1 char - max 40 char)" + j["full_tag_name"].get<std::string>());
			}
		}
		break;
		case 4: //tag_location
		{
			regex pattern_tag_location("^(Local|Remote)$");
			if (!regex_match(j["tag_location"].get<std::string>(), pattern_tag_location)) {
				errorDetails.push_back("invalid tag location (Local - Remote)" + j["tag_location"].get<std::string>());
			}
		}
		break;
		case 5: //tag_slot
		{
			regex pattern_tag_slot("^(0|1[0-8]|[1-9])$");
			if (!regex_match(to_string(INT(j["tag_slot"])), pattern_tag_slot)) {
				errorDetails.push_back("invalid tag slot (range: 0 ~ 18)" + to_string(INT(j["tag_slot"])));
			}
		}
		break;
		case 6: //tag_type
		{
			regex pattern_tag_type("^(O|I|C)$");
			if (!regex_match(j["tag_type"].get<std::string>(), pattern_tag_type)) {
				errorDetails.push_back("invalid tag type (O - I - C)" + j["tag_type"].get<std::string>());
			}
		}
		break;
		case 7: //tag_array_name
		{
			regex pattern_tag_array_name("^.{1,40}$");
			if (!regex_match(j["tag_array_name"].get<std::string>(), pattern_tag_array_name)) {
				errorDetails.push_back("invalid tag array name (min 1 char - max 40 char)" + j["tag_array_name"].get<std::string>());
			}
		}
		break;
		case 8: //tag_array_index
		{
			regex pattern_tag_array_index("^([0-9]|[1-9][0-9]{1,4})$");
			if (!regex_match(to_string(INT(j["tag_array_index"])), pattern_tag_array_index)) {
				errorDetails.push_back("invalid tag array index (range: 0 ~ 99,999)" + to_string(INT(j["tag_array_index"])));
			}
		}
		break;
		case 9: //data_type
		{
			regex pattern_data_type("^(BIT|SINT|INT|LONG|STRING|DINT|REAL)$");
			if (!regex_match(j["data_type"].get<std::string>(), pattern_data_type)) {
				errorDetails.push_back("invalid data type (BIT-SINT-INT-LONG-STRING-DINT-REAL)" + j["data_type"].get<std::string>());
			}
		}
		break;
		case 10: //element_size
		{
			if (((j["data_type"].get<std::string>() == "BIT" || j["data_type"].get<std::string>() == "SINT") && to_string(INT(j["element_size"])) != "1")
				|| ((j["data_type"].get<std::string>() == "INT") && to_string(INT(j["element_size"])) != "2")
				|| ((j["data_type"].get<std::string>() == "REAL" || j["data_type"].get<std::string>() == "DINT") && to_string(INT(j["element_size"])) != "4")
				|| ((j["data_type"].get<std::string>() == "STRING") && to_string(INT(j["element_size"])) != "114")
				)
			{
				errorDetails.push_back("invalid element size (based on  data_type ('INT':2,'LONG':8,'STRING':114,'DINT':4,'REAL':4,'BIT':1,'SINT':1 ))" + j["element_size"].get<std::string>());
			}
		}
		break;
		case 11: //element_count
		{
			regex pattern_element_count("^([1-9][0-9]{0,4})$");
			if (!regex_match(to_string(INT(j["element_size"])), pattern_element_count)) {
				errorDetails.push_back("invalid element count (range: 1 ~ 99,999)" + to_string(INT(j["element_size"])));
			}
		}
		break;
		case 12: //creating_timout_ms
		{
			regex pattern_creating_timout_ms("^([1-9][0-9]{2,4})$");
			if (!regex_match(to_string(INT(j["creating_timout_ms"])), pattern_creating_timout_ms)) {
				errorDetails.push_back("invalid creating timout ms (range: 100 ~ 99,999)" + to_string(INT(j["creating_timout_ms"])));
			}
		}
		break;
		case 13: //mandatory
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["mandatory"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid mandatory value (true - false)" + to_string(INT(j["mandatory"])));
			}
		}
		break;
		case 14: //auto_reconnect
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["auto_reconnect"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid auto reconnect value (true - false)" + to_string(INT(j["auto_reconnect"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Update_Tag";
		jsonResponse["data"]["message"] = "update tag fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_umap_tag_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the tags map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Update_Tag";
			jsonResponse["data"]["message"] = "update tag fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Update_Tag";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Delete_Tag(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (abplc_umap_tag_config_metadata.find(j["id"]) == abplc_umap_tag_config_metadata.end()) {
			errorDetails.push_back("tag id not exists:" + j["id"].get<std::string>());
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Delete_Tag";
		jsonResponse["data"]["message"] = "delete tag fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_umap_tag_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the tags map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Delete_Tag";
			jsonResponse["data"]["message"] = "delete tag fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Delete_Tag";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Get_Single_Tag_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (abplc_umap_tag_config_metadata.find(j["id"]) == abplc_umap_tag_config_metadata.end()) {
			errorDetails.push_back("tag id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_Single_Tag_Config";
		jsonResponse["data"]["message"] = "getting tag config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = abplc_umap_tag_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the tags map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Get_Single_Tag_Config";
			jsonResponse["data"]["message"] = "getting tag config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_Single_Tag_Config";
		jsonResponse["data"]["message"] = "getting tag config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Get_All_Tag_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = abplc_umap_tag_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the tags map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_All_Tag_Configs";
		jsonResponse["data"]["message"] = "getting all tag configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_ABPLC_Get_All_Tag_Configs";
	jsonResponse["data"]["message"] = "getting all tag configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_ABPLC_Delete_All_Tag_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = abplc_umap_tag_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the tags map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Delete_All_Tag_Configs";
		jsonResponse["data"]["message"] = "delete all tag configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_ABPLC_Delete_All_Tag_Configs";
	jsonResponse["data"]["message"] = "delete all tag configs done";
	return jsonResponse;
}
json HANDLE_ABPLC_Create_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "tag_name", "operation_type","operation_mode", "on_write_new_value","cyclic_time","on_change_bool_index","timout_ms"};
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 5 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "2")) { // the cyclic_time is not required if operation_mode is 0 or 2
			continue;
		}
		if (i == 6 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "1")) { // the on_change_bool_index is not required if operation_mode is 0 or 1
			continue;
		}

		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (abplc_umap_operation_config_metadata.find(j["id"]) != abplc_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // tag_name
			if (abplc_umap_tag_config_metadata.find(j["tag_name"]) == abplc_umap_tag_config_metadata.end()) {
				errorDetails.push_back("tag name not exists:" + j["tag_name"].get<std::string>());
			}
			break;
		case 2: //operation_type
		{
			regex pattern_operation_type("^(0|1)$");
			if (!regex_match(to_string(INT(j["operation_type"])), pattern_operation_type)) {
				errorDetails.push_back("invalid operation type value (0 - 1)" + to_string(INT(j["operation_type"])));
			}
		}
		break;
		case 3: //operation_mode
		{
			regex pattern_operation_mode("^(0|1|2)$");
			if (!regex_match(to_string(INT(j["operation_mode"])), pattern_operation_mode)) {
				errorDetails.push_back("invalid operation mode value (0 - 1 - 2)" + to_string(INT(j["operation_mode"])));
			}
		}
		break;
		case 4: //on_write_new_value
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["on_write_new_value"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (on write new value) enable value (true - false)" + to_string(INT(j["on_write_new_value"])));
			}
		}
		break;
		case 5: //cyclic_time
		{
			regex pattern_cyclic_time("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["cyclic_time"])), pattern_cyclic_time)) {
				errorDetails.push_back("invalid cyclic time (range: 1 ~ 999,999)" + to_string(INT(j["cyclic_time"])));
			}
		}
		break;
		case 6: //on_change_bool_index
		{
			regex pattern_on_change_bool_index("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["on_change_bool_index"])), pattern_on_change_bool_index)) {
				errorDetails.push_back("invalid on-change bool index (range: 0 ~ 999,999)" + to_string(INT(j["on_change_bool_index"])));
			}
		}
		break;
		case 7: //timout_ms
		{
			regex pattern_timout_ms("^([1-9][0-9]{2,4})$");
			if (!regex_match(to_string(INT(j["timout_ms"])), pattern_timout_ms)) {
				errorDetails.push_back("invalid timout ms (range: 100 ~ 99,999)" + to_string(INT(j["timout_ms"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Create_Operation";
		jsonResponse["data"]["message"] = "create operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_umap_operation_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Create_Operation";
			jsonResponse["data"]["message"] = "create operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Create_Operation";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Update_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "tag_name", "operation_type","operation_mode", "on_write_new_value","cyclic_time","on_change_bool_index","timout_ms" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 5 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "2")) { // the cyclic_time is not required if operation_mode is 0 or 2
			continue;
		}
		if (i == 6 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "1")) { // the on_change_bool_index is not required if operation_mode is 0 or 1
			continue;
		}

		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (abplc_umap_operation_config_metadata.find(j["id"]) == abplc_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // tag_name
			if (abplc_umap_tag_config_metadata.find(j["tag_name"]) == abplc_umap_tag_config_metadata.end()) {
				errorDetails.push_back("tag name not exists:" + j["tag_name"].get<std::string>());
			}
			break;
		case 2: //operation_type
		{
			regex pattern_operation_type("^(0|1)$");
			if (!regex_match(to_string(INT(j["operation_type"])), pattern_operation_type)) {
				errorDetails.push_back("invalid operation type value (0 - 1)" + to_string(INT(j["operation_type"])));
			}
		}
		break;
		case 3: //operation_mode
		{
			regex pattern_operation_mode("^(0|1|2)$");
			if (!regex_match(to_string(INT(j["operation_mode"])), pattern_operation_mode)) {
				errorDetails.push_back("invalid operation mode value (0 - 1 - 2)" + to_string(INT(j["operation_mode"])));
			}
		}
		break;
		case 4: //on_write_new_value
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["on_write_new_value"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (on write new value) enable value (true - false)" + to_string(INT(j["on_write_new_value"])));
			}
		}
		break;
		case 5: //cyclic_time
		{
			regex pattern_cyclic_time("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["cyclic_time"])), pattern_cyclic_time)) {
				errorDetails.push_back("invalid cyclic time (range: 1 ~ 999,999)" + to_string(INT(j["cyclic_time"])));
			}
		}
		break;
		case 6: //on_change_bool_index
		{
			regex pattern_on_change_bool_index("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["on_change_bool_index"])), pattern_on_change_bool_index)) {
				errorDetails.push_back("invalid on-change bool index (range: 0 ~ 999,999)" + to_string(INT(j["on_change_bool_index"])));
			}
		}
		break;
		case 7: //timout_ms
		{
			regex pattern_timout_ms("^([1-9][0-9]{2,4})$");
			if (!regex_match(to_string(INT(j["timout_ms"])), pattern_timout_ms)) {
				errorDetails.push_back("invalid timout ms (range: 100 ~ 99,999)" + to_string(INT(j["timout_ms"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Update_Operation";
		jsonResponse["data"]["message"] = "update operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_umap_operation_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Update_Operation";
			jsonResponse["data"]["message"] = "update operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Update_Operation";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Delete_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (abplc_umap_operation_config_metadata.find(j["id"]) == abplc_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Delete_Operation";
		jsonResponse["data"]["message"] = "delete operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_umap_operation_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Delete_Operation";
			jsonResponse["data"]["message"] = "delete operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Delete_Operation";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Get_Single_Operation_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (abplc_umap_operation_config_metadata.find(j["id"]) == abplc_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_Single_Operation_Config";
		jsonResponse["data"]["message"] = "getting operation config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = abplc_umap_operation_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Get_Single_Operation_Config";
			jsonResponse["data"]["message"] = "getting operation config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_Single_Operation_Config";
		jsonResponse["data"]["message"] = "getting operation config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Get_All_Operation_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = abplc_umap_operation_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the operations map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_All_Operation_Configs";
		jsonResponse["data"]["message"] = "getting all operation configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_ABPLC_Get_All_Operation_Configs";
	jsonResponse["data"]["message"] = "getting all operation configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_ABPLC_Delete_All_Operation_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = abplc_umap_operation_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the operations map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Delete_All_Operation_Configs";
		jsonResponse["data"]["message"] = "delete all operation configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_ABPLC_Delete_All_Operation_Configs";
	jsonResponse["data"]["message"] = "delete all operation configs done";
	return jsonResponse;
}
json HANDLE_ABPLC_Get_Diagnostics(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = abplc_getDiagTillEnd();
	if (result.empty()) {
		errorDetails.push_back("error access the diag shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_Diagnostics";
		jsonResponse["data"]["message"] = "getting diagnostics data fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_ABPLC_Get_Diagnostics";
	jsonResponse["data"]["message"] = "getting diagnostics data done";
	jsonResponse["data"]["diagnostics"] = result;
	return jsonResponse;
}
json HANDLE_ABPLC_Process_Update(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","value" };

	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 1 && abplc_umap_operation_config_metadata[j["id"]]["operation_type"] == 0) { // if it's read operation don't check the value field
			continue;
		}
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // id
			if (abplc_umap_operation_config_metadata.find(j["id"]) == abplc_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
				break;
			}
			break;
		case 1: // value
		{
			string data_type = abplc_umap_tag_config_metadata[abplc_umap_operation_config_metadata[j["id"]]["tag_name"]]["data_type"];
			if (data_type == "BIT") {
				regex pattern_boolean_value("^(0|1)$");
				if (!regex_match(to_string(INT(j["value"])), pattern_boolean_value)) {
					errorDetails.push_back("invalid value for BIT data type (0 - 1)" + to_string(INT(j["value"])));
				}
			}
			else if (data_type == "SINT") {
				regex pattern_sint_value("^(-?(12[0-7]|1[01][0-9]|[1-9]?[0-9]))$");
				if (!regex_match(to_string(INT(j["value"])), pattern_sint_value)) {
					errorDetails.push_back("invalid value for SINT data type (-128 to 127)" + to_string(INT(j["value"])));
				}
			}
			else if (data_type == "INT") {
				regex pattern_int_value("^(-?(3276[0-7]|327[0-5][0-9]|32[0-6][0-9]{2}|[1-9]?[0-9]{1,3}))$");
				if (!regex_match(to_string(INT(j["value"])), pattern_int_value)) {
					errorDetails.push_back("invalid value for INT data type (-32,768 to 32,767)" + to_string(INT(j["value"])));
				}
			}
			else if (data_type == "DINT") {
				regex pattern_dint_value("^(-?(214748364[0-7]|21474836[0-3][0-9]|2147483[0-5][0-9]{2}|214748[0-2][0-9]{3}|21474[0-7][0-9]{4}|2147[0-3][0-9]{5}|214[0-6][0-9]{6}|21[0-3][0-9]{7}|2[01][0-9]{8}|[1-9][0-9]{0,8}))$");
				if (!regex_match(to_string(INT(j["value"])), pattern_dint_value)) {
					errorDetails.push_back("invalid value for DINT data type (-2,147,483,648 to 2,147,483,647)" + to_string(INT(j["value"])));
				}
			}
			else if (data_type == "LONG") {
				regex pattern_long_value("^-?[0-9]+$");
				if (!regex_match(to_string(INT(j["value"])), pattern_long_value)) {
					errorDetails.push_back("invalid value for LONG data type (-2^63 to 2^63-1)" + to_string(INT(j["value"])));
				}
			}
			else if (data_type == "REAL") {
				regex pattern_real_value("^-?([0-9]+(\.[0-9]+)?([eE][-+]?[0-9]+)?)$");
				if (!regex_match(to_string(FLOAT(j["value"])), pattern_real_value)) {
					errorDetails.push_back("invalid value for REAL data type (IEEE 754 floating point)" + to_string(INT(j["value"])));
				}
			}
			else if (data_type == "STRING") {
				regex pattern_string_value("^.{1,50}$");
				if (!regex_match(j["value"].get<std::string>(), pattern_string_value)) {
					errorDetails.push_back("invalid value for STRING data type (1 char to 50 char)" + to_string(INT(j["value"])));
				}
			}
		}
			break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Process_Update";
		jsonResponse["data"]["message"] = "process update value fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else if(abplc_umap_operation_config_metadata[j["id"]]["operation_type"] == 0) {
		// read
		string result = abplc_umap_operation_read_value(j);
		if (result == "") {
			errorDetails.push_back("error reading the operation value");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Process_Update";
			jsonResponse["data"]["message"] = "process update value fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Process_Update";
		jsonResponse["data"]["message"] = "process update value done";
		jsonResponse["data"]["value"] = result;
		return jsonResponse;

	}
	else{
		// write
		int result = abplc_umap_operation_write_value(j);
		if (result != 0) {
			errorDetails.push_back("error writing the operation value");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Process_Update";
			jsonResponse["data"]["message"] = "process update value fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Process_Update";
		jsonResponse["data"]["message"] = "process update value done";
		return jsonResponse;
	}
}
json HANDLE_ABPLC_Create_Operartion_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "operation_key", "index","byte_offset", "bit_offset","tag_key" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (abplc_umap_operation_datamapping_config_metadata.find(j["id"]) != abplc_umap_operation_datamapping_config_metadata.end()) {
				errorDetails.push_back("operation data mapping id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation data mapping id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // operation_key
			if (abplc_umap_operation_config_metadata.find(j["operation_key"]) == abplc_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation key not exists:" + j["operation_key"].get<std::string>());
			}
				break;
		case 2: //index
		{
			regex pattern_index("^([0-9]|[1-9][0-9]{1,4})$");
			if (!regex_match(to_string(INT(j["index"])), pattern_index)) {
				errorDetails.push_back("invalid index (range: 0 ~ 99,999)" + to_string(INT(j["index"])));
			}
		}
			break;
		case 3: //byte_offset
		{
			regex pattern_byte_offset("^(0|[1-9][0-9]{0,2}|1000)$");
			if (!regex_match(to_string(INT(j["byte_offset"])), pattern_byte_offset)) {
				errorDetails.push_back("invalid byte offset (range: 0 ~ 1,000)" + to_string(INT(j["byte_offset"])));
			}
		}
			break;
		case 4: //bit_offset
		{
			regex pattern_bit_offset("^[0-7]$");
			if (!regex_match(to_string(INT(j["bit_offset"])), pattern_bit_offset)) {
				errorDetails.push_back("invalid bit offset (range: 0 ~ 7)" + to_string(INT(j["bit_offset"])));
			}
		}
			break;
		case 5: // tag_key
			//use getDataTypeForKey function to check
			if (getDataTypeForKey(j["tag_key"].get<std::string>()) == TagDataType::UNKNOWN_TYPE) {
				errorDetails.push_back("invalid tag key (ex. must start with BO-BY-WO-...etc and then four numbers)" + j["tag_key"].get<std::string>());
			}
			break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Create_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "create operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_umap_operation_data_mapping_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Create_Operartion_Data_Mapping";
			jsonResponse["data"]["message"] = "create operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Create_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Update_Operartion_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "operation_key", "index","byte_offset", "bit_offset","tag_key" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (abplc_umap_operation_datamapping_config_metadata.find(j["id"]) == abplc_umap_operation_datamapping_config_metadata.end()) {
				errorDetails.push_back("operation data mapping id not exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation data mapping id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // operation_key
			if (abplc_umap_operation_config_metadata.find(j["operation_key"]) == abplc_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation key not exists:" + j["operation_key"].get<std::string>());
			}
			break;
		case 2: //index
		{
			regex pattern_index("^([0-9]|[1-9][0-9]{1,4})$");
			if (!regex_match(to_string(INT(j["index"])), pattern_index)) {
				errorDetails.push_back("invalid index (range: 0 ~ 99,999)" + to_string(INT(j["index"])));
			}
		}
		break;
		case 3: //byte_offset
		{
			regex pattern_byte_offset("^(0|[1-9][0-9]{0,2}|1000)$");
			if (!regex_match(to_string(INT(j["byte_offset"])), pattern_byte_offset)) {
				errorDetails.push_back("invalid byte offset (range: 0 ~ 1,000)" + to_string(INT(j["byte_offset"])));
			}
		}
		break;
		case 4: //bit_offset
		{
			regex pattern_bit_offset("^[0-7]$");
			if (!regex_match(to_string(INT(j["bit_offset"])), pattern_bit_offset)) {
				errorDetails.push_back("invalid bit offset (range: 0 ~ 7)" + to_string(INT(j["bit_offset"])));
			}
		}
		break;
		case 5: // tag_key
			//use getDataTypeForKey function to check
			if (getDataTypeForKey(j["tag_key"].get<std::string>()) == TagDataType::UNKNOWN_TYPE) {
				errorDetails.push_back("invalid tag key (ex. must start with BO-BY-WO-...etc and then four numbers)" + j["tag_key"].get<std::string>());
			}
			break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Update_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "update operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_umap_operation_data_mapping_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Update_Operartion_Data_Mapping";
			jsonResponse["data"]["message"] = "update operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Update_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Delete_Operation_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (abplc_umap_operation_datamapping_config_metadata.find(j["id"]) == abplc_umap_operation_datamapping_config_metadata.end()) {
			errorDetails.push_back("operation data mapping id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Delete_Operation_Data_Mapping";
		jsonResponse["data"]["message"] = "delete operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_umap_operation_data_mapping_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Delete_Operation_Data_Mapping";
			jsonResponse["data"]["message"] = "delete operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Delete_Operation_Data_Mapping";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Get_Single_Operation_Data_Mapping_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (abplc_umap_operation_datamapping_config_metadata.find(j["id"]) == abplc_umap_operation_datamapping_config_metadata.end()) {
			errorDetails.push_back("operation data mapping id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_Single_Operation_Data_Mapping_Config";
		jsonResponse["data"]["message"] = "getting operation data mapping config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = abplc_umap_operation_data_mapping_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Get_Single_Operation_Data_Mapping_Config";
			jsonResponse["data"]["message"] = "getting operation data mapping config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_Single_Operation_Data_Mapping_Config";
		jsonResponse["data"]["message"] = "getting operation data mapping config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Get_All_Operation_Data_Mapping_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = abplc_umap_operation_data_mapping_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the operations data mapping map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_All_Operation_Data_Mapping_Configs";
		jsonResponse["data"]["message"] = "getting all operation data mapping configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_ABPLC_Get_All_Operation_Data_Mapping_Configs";
	jsonResponse["data"]["message"] = "getting all operation data mapping configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_ABPLC_Delete_All_Operation_Data_Mapping_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = abplc_umap_operation_data_mapping_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the operations data mapping map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Delete_All_Operation_Data_Mapping_Configs";
		jsonResponse["data"]["message"] = "delete all operation data mapping configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_ABPLC_Delete_All_Operation_Data_Mapping_Configs";
	jsonResponse["data"]["message"] = "delete all operation data mapping configs done";
	return jsonResponse;
}
json HANDLE_ABPLC_Save_All_Configs(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "path" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // path
		{
			regex pattern_path("^.{1,255}$");
			if (!regex_match(j["path"].get<std::string>(), pattern_path)) {
				errorDetails.push_back("invalid path (min 1 char - max 255 char)" + j["path"].get<std::string>());
			}
		}
			break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Save_All_Configs";
		jsonResponse["data"]["message"] = "saving all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_save_all_configs(j);
		if (result != 0) {
			errorDetails.push_back("coudn't create or overwrite to the file");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Save_All_Configs";
			jsonResponse["data"]["message"] = "saving all configs fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Save_All_Configs";
		jsonResponse["data"]["message"] = "saving all configs done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Load_All_Configs(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "path" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // path
		{
			regex pattern_path("^.{1,255}$");
			if (!regex_match(j["path"].get<std::string>(), pattern_path)) {
				errorDetails.push_back("invalid path (min 1 char - max 255 char)" + j["path"].get<std::string>());
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Load_All_Configs";
		jsonResponse["data"]["message"] = "loading all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_load_all_configs(j);
		if (result != 0) {
			errorDetails.push_back("coudn't open the file");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Load_All_Configs";
			jsonResponse["data"]["message"] = "loading all configs fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Load_All_Configs";
		jsonResponse["data"]["message"] = "loading all configs done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Get_All_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = abplc_umaps_configs_get_all_metadata();
	if (result.empty()) {
		errorDetails.push_back("error access the configs");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_All_Configs";
		jsonResponse["data"]["message"] = "getting all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_ABPLC_Get_All_Configs";
	jsonResponse["data"]["message"] = "getting all configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_ABPLC_Stop_Process(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = abplc_stop_process();
	if (result != 0) {
		errorDetails.push_back("error sending process signal");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Stop_Process";
		jsonResponse["data"]["message"] = "stop process fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_ABPLC_Stop_Process";
	jsonResponse["data"]["message"] = "stop process done";
	return jsonResponse;
}
json HANDLE_ABPLC_Get_Child_Status(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	string result = abplc_get_child_process_status();
	if (result == "") {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_Child_Status";
		jsonResponse["data"]["message"] = "getting child status fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_ABPLC_Get_Child_Status";
	jsonResponse["data"]["message"] = "getting child status done";
	jsonResponse["data"]["status"] = result;
	return jsonResponse;
}
json HANDLE_ABPLC_Process_Execute(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (abplc_umap_operation_config_metadata.find(j["id"]) == abplc_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Process_Execute";
		jsonResponse["data"]["message"] = "process execute order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_operation_execute_order(j);
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("operation id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Process_Execute";
			jsonResponse["data"]["message"] = "process execute order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Process_Execute";
		jsonResponse["data"]["message"] = "process execute order done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Tag_Connect(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (abplc_umap_tag_config_metadata.find(j["id"]) == abplc_umap_tag_config_metadata.end()) {
			errorDetails.push_back("tag id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Tag_Connect";
		jsonResponse["data"]["message"] = "connection tag order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_tag_connection_order(j);
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("tag id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Tag_Connect";
			jsonResponse["data"]["message"] = "connection tag order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Tag_Connect";
		jsonResponse["data"]["message"] = "connection tag order done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Tag_Disconnect(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (abplc_umap_tag_config_metadata.find(j["id"]) == abplc_umap_tag_config_metadata.end()) {
			errorDetails.push_back("tag id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Tag_Disconnect";
		jsonResponse["data"]["message"] = "disconnection tag order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = abplc_tag_disconnection_order(j);
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("tag id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Tag_Disconnect";
			jsonResponse["data"]["message"] = "disconnection tag order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Tag_Disconnect";
		jsonResponse["data"]["message"] = "disconnection tag order done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Tag_Reconnect(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "enable" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (abplc_umap_tag_config_metadata.find(j["id"]) == abplc_umap_tag_config_metadata.end()) {
			errorDetails.push_back("tag id not exists:" + j["id"].get<std::string>());
		}

		switch (i)
		{
		case 0: // id
			if (abplc_umap_tag_config_metadata.find(j["id"]) == abplc_umap_tag_config_metadata.end()) {
				errorDetails.push_back("tag id not exists:" + j["id"].get<std::string>());
			}
			break;
		case 1: //enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid enable value (true - false)" + to_string(INT(j["enable"])));
			}
		}
		break;
		break;

		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Tag_Reconnect";
		jsonResponse["data"]["message"] = "auto reconnect tag order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result;
		if (INT(j["enable"])) {
			result = abplc_tag_reconnect_enable_order(j);
		}
		else {
			result = abplc_tag_reconnect_disable_order(j);
		}
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("tag id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_ABPLC_Tag_Reconnect";
			jsonResponse["data"]["message"] = "auto reconnect tag order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_ABPLC_Tag_Reconnect";
		jsonResponse["data"]["message"] = "auto reconnect tag order done";
	}
	return jsonResponse;
}
json HANDLE_ABPLC_Get_Connection_Statuses(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = abplc_get_tags_connection_status();
	if (result.empty()) {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_Connection_Statuses";
		jsonResponse["data"]["message"] = "getting connection statuses fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_ABPLC_Get_Connection_Statuses";
	jsonResponse["data"]["message"] = "getting connection statuses done";
	jsonResponse["data"]["statuses"] = result;
	return jsonResponse;
}
json HANDLE_ABPLC_Get_Operation_Count(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = abplc_get_operations_execute_count();
	if (result.empty()) {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Get_Operation_Count";
		jsonResponse["data"]["message"] = "getting operations execution count fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_ABPLC_Get_Operation_Count";
	jsonResponse["data"]["message"] = "getting operations execution count done";
	jsonResponse["data"]["statuses"] = result;
	return jsonResponse;
}
json HANDLE_ABPLC_Apply_Data(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = abplc_apply_action();
	if (result != 0) {
		if (result == -1) {
			errorDetails.push_back("child process is terminated");
		}
		else {
			errorDetails.push_back("error storing data in the shared memory");
		}
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_ABPLC_Apply_Data";
		jsonResponse["data"]["message"] = "apply data fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_ABPLC_Apply_Data";
	jsonResponse["data"]["message"] = "apply data done";
	jsonResponse["data"]["data"] = result;
	return jsonResponse;
}

//S7
json HANDLE_S7_Create_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","server_name", "ip", "rack", "slot", "mandatory", "auto_reconnect"};
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (s7_umap_server_config_metadata.find(j["id"]) != s7_umap_server_config_metadata.end()) {
				errorDetails.push_back("server id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid server id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_name
			if (isUnique(s7_umap_server_config_metadata,"server_name", j["server_name"].get<std::string>())) {
				errorDetails.push_back("server name already exists : " + j["server_name"].get<std::string>());
			}
			else {
				regex pattern_server_name("^.{1,40}$");
				if (!regex_match(j["server_name"].get<std::string>(), pattern_server_name)) {
					errorDetails.push_back("invalid server name (min 1 char - max 40 char)" + j["server_name"].get<std::string>());
				}
			}
			break;
		case 2: //ip
		{
			regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
			if (!regex_match(j["ip"].get<std::string>(), pattern_ip)) {
				errorDetails.push_back("invalid ip (xxx.xxx.xxx.xxx)" + j["ip"].get<std::string>());
			}
		}
		break;
		case 3: //rack
		{
			regex pattern_rack("^[0-4]$");
			if (!regex_match(to_string(INT(j["rack"])), pattern_rack)) {
				errorDetails.push_back("invalid cpu rack (range: 0 ~ 4)" + to_string(INT(j["rack"])));
			}
		}
		break;
		case 4: //slot
		{
			regex pattern_slot("^(0|1[0-8]|[1-9])$");
			if (!regex_match(to_string(INT(j["slot"])), pattern_slot)) {
				errorDetails.push_back("invalid cpu slot (range: 0 ~ 18)" + to_string(INT(j["slot"])));
			}
		}
		break;
		case 5: //mandatory
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["mandatory"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid mandatory value (true - false)" + to_string(INT(j["mandatory"])));
			}
		}
		break;
		case 6: //auto_reconnect
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["auto_reconnect"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid auto reconnect value (true - false)" + to_string(INT(j["auto_reconnect"])));
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Create_Server";
		jsonResponse["data"]["message"] = "create server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = s7_umap_server_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Create_Server";
			jsonResponse["data"]["message"] = "create server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Create_Server";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_S7_Update_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","server_name", "ip", "rack", "slot", "mandatory", "auto_reconnect"};
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (s7_umap_server_config_metadata.find(j["id"]) == s7_umap_server_config_metadata.end()) {
				errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid server id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_name
			if (isUnique_update(s7_umap_server_config_metadata,"server_name", j["server_name"].get<std::string>(), j["id"].get<std::string>())) {
				errorDetails.push_back("server name already exists : " + j["server_name"].get<std::string>());
			}
			else {
				regex pattern_server_name("^.{1,40}$");
				if (!regex_match(j["server_name"].get<std::string>(), pattern_server_name)) {
					errorDetails.push_back("invalid server name (min 1 char - max 40 char)" + j["server_name"].get<std::string>());
				}
			}
			break;
		case 2: //ip
		{
			regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
			if (!regex_match(j["ip"].get<std::string>(), pattern_ip)) {
				errorDetails.push_back("invalid ip (xxx.xxx.xxx.xxx)" + j["ip"].get<std::string>());
			}
		}
		break;
		case 3: //rack
		{
			regex pattern_rack("^[0-4]$");
			if (!regex_match(to_string(INT(j["rack"])), pattern_rack)) {
				errorDetails.push_back("invalid cpu rack (range: 0 ~ 4)" + to_string(INT(j["rack"])));
			}
		}
		break;
		case 4: //slot
		{
			regex pattern_slot("^(0|1[0-8]|[1-9])$");
			if (!regex_match(to_string(INT(j["slot"])), pattern_slot)) {
				errorDetails.push_back("invalid cpu slot (range: 0 ~ 18)" + to_string(INT(j["slot"])));
			}
		}
		break;
		case 5: //mandatory
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["mandatory"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid mandatory value (true - false)" + to_string(INT(j["mandatory"])));
			}
		}
		break;
		case 6: //auto_reconnect
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["auto_reconnect"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid auto reconnect value (true - false)" + to_string(INT(j["auto_reconnect"])));
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Update_Server";
		jsonResponse["data"]["message"] = "update server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = s7_umap_server_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Update_Server";
			jsonResponse["data"]["message"] = "update server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Update_Server";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_S7_Delete_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (s7_umap_server_config_metadata.find(j["id"]) == s7_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Delete_Server";
		jsonResponse["data"]["message"] = "delete server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = s7_umap_server_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Delete_Server";
			jsonResponse["data"]["message"] = "delete server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Delete_Server";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_S7_Get_Single_Server_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (s7_umap_server_config_metadata.find(j["id"]) == s7_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Get_Single_Server_Config";
		jsonResponse["data"]["message"] = "getting server config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = s7_umap_server_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Get_Single_Server_Config";
			jsonResponse["data"]["message"] = "getting server config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Get_Single_Server_Config";
		jsonResponse["data"]["message"] = "getting server config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_S7_Get_All_Server_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = s7_umap_server_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the servers map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Get_All_Server_Configs";
		jsonResponse["data"]["message"] = "getting all server configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_S7_Get_All_Server_Configs";
	jsonResponse["data"]["message"] = "getting all server configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_S7_Delete_All_Server_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = s7_umap_server_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the servers map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Delete_All_Server_Configs";
		jsonResponse["data"]["message"] = "delete all server configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_S7_Delete_All_Server_Configs";
	jsonResponse["data"]["message"] = "delete all server configs done";
	return jsonResponse;
}
json HANDLE_S7_Create_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "server_key", "db_number", "start_address", "data_size", "no_of_addresses", "s7_server_area_type", "operation_type","operation_mode", "on_write_new_value","cyclic_time","on_change_bool_index"};
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 10 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "2")) { // the cyclic_time is not required if operation_mode is 0 or 2
			continue;
		}
		if (i == 11 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "1")) { // the on_change_bool_index is not required if operation_mode is 0 or 1
			continue;
		}
		if (i == 2 && (to_string(INT(j["s7_server_area_type"])) == "0" || to_string(INT(j["s7_server_area_type"])) == "1" || to_string(INT(j["s7_server_area_type"])) == "2")) { // the db_number is not required if s7_server_area_type is 0 or 1 or 2
			continue;
		}

		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (s7_umap_operation_config_metadata.find(j["id"]) != s7_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_key
			if (s7_umap_server_config_metadata.find(j["server_key"]) == s7_umap_server_config_metadata.end()) {
				errorDetails.push_back("server key not exists:" + j["server_key"].get<std::string>());
			}
			break;
		case 2: //db_number
		{
			regex pattern_db_number("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["db_number"])), pattern_db_number)) {
				errorDetails.push_back("invalid DB Number (range: 1 ~ 999,999)" + to_string(INT(j["db_number"])));
			}
		}
		break;
		case 3: //start_address
		{
			regex pattern_start_address("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["start_address"])), pattern_start_address)) {
				errorDetails.push_back("invalid Start Address (range: 0 ~ 999,999)" + to_string(INT(j["start_address"])));
			}
		}
		break;
		case 4: //data_size
		{
			regex pattern_data_size("^(0|1|2|3|4|5)$");
			if (!regex_match(to_string(INT(j["data_size"])), pattern_data_size)) {
				errorDetails.push_back("invalid Data Size Index Value (0~5) ('BOOL':0,'BYTE':1,'INT':2,'DINT':3,'UINT':4,'REAL':5 )" + to_string(INT(j["data_size"])));
			}
		}
		break;
		case 5: //no_of_addresses
		{
			regex pattern_no_of_addresses("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["no_of_addresses"])), pattern_no_of_addresses)) {
				errorDetails.push_back("invalid No of Values (range: 1 ~ 999,999)" + to_string(INT(j["no_of_addresses"])));
			}
		}
		break;
		case 6: //s7_server_area_type
		{
			regex pattern_s7_server_area_type("^(0|1|2|3)$");
			if (!regex_match(to_string(INT(j["s7_server_area_type"])), pattern_s7_server_area_type)) {
				errorDetails.push_back("invalid S7 Area Type Index Value (0~3) ('Q':0,'I':1,'M':2,'DB':3 )" + to_string(INT(j["s7_server_area_type"])));
			}
		}
		break;
		case 7: //operation_type
		{
			regex pattern_operation_type("^(0|1)$");
			if (!regex_match(to_string(INT(j["operation_type"])), pattern_operation_type)) {
				errorDetails.push_back("invalid operation type value (0 - 1)" + to_string(INT(j["operation_type"])));
			}
		}
		break;
		case 8: //operation_mode
		{
			regex pattern_operation_mode("^(0|1|2)$");
			if (!regex_match(to_string(INT(j["operation_mode"])), pattern_operation_mode)) {
				errorDetails.push_back("invalid operation mode value (0 - 1 - 2)" + to_string(INT(j["operation_mode"])));
			}
		}
		break;
		case 9: //on_write_new_value
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["on_write_new_value"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (on write new value) enable value (true - false)" + to_string(INT(j["on_write_new_value"])));
			}
		}
		break;
		case 10: //cyclic_time
		{
			regex pattern_cyclic_time("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["cyclic_time"])), pattern_cyclic_time)) {
				errorDetails.push_back("invalid cyclic time (range: 1 ~ 999,999)" + to_string(INT(j["cyclic_time"])));
			}
		}
		break;
		case 11: //on_change_bool_index
		{
			regex pattern_on_change_bool_index("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["on_change_bool_index"])), pattern_on_change_bool_index)) {
				errorDetails.push_back("invalid on-change bool index (range: 0 ~ 999,999)" + to_string(INT(j["on_change_bool_index"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Create_Operation";
		jsonResponse["data"]["message"] = "create operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = s7_umap_operation_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Create_Operation";
			jsonResponse["data"]["message"] = "create operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Create_Operation";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_S7_Update_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "server_key", "db_number", "start_address", "data_size", "no_of_addresses", "s7_server_area_type", "operation_type","operation_mode", "on_write_new_value","cyclic_time","on_change_bool_index" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 10 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "2")) { // the cyclic_time is not required if operation_mode is 0 or 2
			continue;
		}
		if (i == 11 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "1")) { // the on_change_bool_index is not required if operation_mode is 0 or 1
			continue;
		}
		if (i == 2 && (to_string(INT(j["s7_server_area_type"])) == "0" || to_string(INT(j["s7_server_area_type"])) == "1" || to_string(INT(j["s7_server_area_type"])) == "2")) { // the db_number is not required if s7_server_area_type is 0 or 1 or 2
			continue;
		}

		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (s7_umap_operation_config_metadata.find(j["id"]) == s7_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_key
			if (s7_umap_server_config_metadata.find(j["server_key"]) == s7_umap_server_config_metadata.end()) {
				errorDetails.push_back("server key not exists:" + j["server_key"].get<std::string>());
			}
			break;
		case 2: //db_number
		{
			regex pattern_db_number("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["db_number"])), pattern_db_number)) {
				errorDetails.push_back("invalid DB Number (range: 1 ~ 999,999)" + to_string(INT(j["db_number"])));
			}
		}
		break;
		case 3: //start_address
		{
			regex pattern_start_address("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["start_address"])), pattern_start_address)) {
				errorDetails.push_back("invalid Start Address (range: 0 ~ 999,999)" + to_string(INT(j["start_address"])));
			}
		}
		break;
		case 4: //data_size
		{
			regex pattern_data_size("^(0|1|2|3|4|5)$");
			if (!regex_match(to_string(INT(j["data_size"])), pattern_data_size)) {
				errorDetails.push_back("invalid Data Size Index Value (0~5) ('BOOL':0,'BYTE':1,'INT':2,'DINT':3,'UINT':4,'REAL':5 )" + to_string(INT(j["data_size"])));
			}
		}
		break;
		case 5: //no_of_addresses
		{
			regex pattern_no_of_addresses("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["no_of_addresses"])), pattern_no_of_addresses)) {
				errorDetails.push_back("invalid No of Values (range: 1 ~ 999,999)" + to_string(INT(j["no_of_addresses"])));
			}
		}
		break;
		case 6: //s7_server_area_type
		{
			regex pattern_s7_server_area_type("^(0|1|2|3)$");
			if (!regex_match(to_string(INT(j["s7_server_area_type"])), pattern_s7_server_area_type)) {
				errorDetails.push_back("invalid S7 Area Type Index Value (0~3) ('Q':0,'I':1,'M':2,'DB':3 )" + to_string(INT(j["s7_server_area_type"])));
			}
		}
		break;
		case 7: //operation_type
		{
			regex pattern_operation_type("^(0|1)$");
			if (!regex_match(to_string(INT(j["operation_type"])), pattern_operation_type)) {
				errorDetails.push_back("invalid operation type value (0 - 1)" + to_string(INT(j["operation_type"])));
			}
		}
		break;
		case 8: //operation_mode
		{
			regex pattern_operation_mode("^(0|1|2)$");
			if (!regex_match(to_string(INT(j["operation_mode"])), pattern_operation_mode)) {
				errorDetails.push_back("invalid operation mode value (0 - 1 - 2)" + to_string(INT(j["operation_mode"])));
			}
		}
		break;
		case 9: //on_write_new_value
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["on_write_new_value"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (on write new value) enable value (true - false)" + to_string(INT(j["on_write_new_value"])));
			}
		}
		break;
		case 10: //cyclic_time
		{
			regex pattern_cyclic_time("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["cyclic_time"])), pattern_cyclic_time)) {
				errorDetails.push_back("invalid cyclic time (range: 1 ~ 999,999)" + to_string(INT(j["cyclic_time"])));
			}
		}
		break;
		case 11: //on_change_bool_index
		{
			regex pattern_on_change_bool_index("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["on_change_bool_index"])), pattern_on_change_bool_index)) {
				errorDetails.push_back("invalid on-change bool index (range: 0 ~ 999,999)" + to_string(INT(j["on_change_bool_index"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Update_Operation";
		jsonResponse["data"]["message"] = "update operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = s7_umap_operation_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Update_Operation";
			jsonResponse["data"]["message"] = "update operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Update_Operation";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_S7_Delete_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (s7_umap_operation_config_metadata.find(j["id"]) == s7_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Delete_Operation";
		jsonResponse["data"]["message"] = "delete operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = s7_umap_operation_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Delete_Operation";
			jsonResponse["data"]["message"] = "delete operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Delete_Operation";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_S7_Get_Single_Operation_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (s7_umap_operation_config_metadata.find(j["id"]) == s7_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Get_Single_Operation_Config";
		jsonResponse["data"]["message"] = "getting operation config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = s7_umap_operation_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Get_Single_Operation_Config";
			jsonResponse["data"]["message"] = "getting operation config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Get_Single_Operation_Config";
		jsonResponse["data"]["message"] = "getting operation config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_S7_Get_All_Operation_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = s7_umap_operation_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the operations map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Get_All_Operation_Configs";
		jsonResponse["data"]["message"] = "getting all operation configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_S7_Get_All_Operation_Configs";
	jsonResponse["data"]["message"] = "getting all operation configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_S7_Delete_All_Operation_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = s7_umap_operation_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the operations map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Delete_All_Operation_Configs";
		jsonResponse["data"]["message"] = "delete all operation configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_S7_Delete_All_Operation_Configs";
	jsonResponse["data"]["message"] = "delete all operation configs done";
	return jsonResponse;
}
json HANDLE_S7_Get_Diagnostics(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = s7_getDiagTillEnd();
	if (result.empty()) {
		errorDetails.push_back("error access the diag shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Get_Diagnostics";
		jsonResponse["data"]["message"] = "getting diagnostics data fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_S7_Get_Diagnostics";
	jsonResponse["data"]["message"] = "getting diagnostics data done";
	jsonResponse["data"]["diagnostics"] = result;
	return jsonResponse;
}
json HANDLE_S7_Create_Operartion_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "operation_key", "index","byte_offset", "bit_offset","tag_key" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (s7_umap_operation_datamapping_config_metadata.find(j["id"]) != s7_umap_operation_datamapping_config_metadata.end()) {
				errorDetails.push_back("operation data mapping id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation data mapping id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // operation_key
			if (s7_umap_operation_config_metadata.find(j["operation_key"]) == s7_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation key not exists:" + j["operation_key"].get<std::string>());
			}
			break;
		case 2: //index
		{
			regex pattern_index("^([0-9]|[1-9][0-9]{1,4})$");
			if (!regex_match(to_string(INT(j["index"])), pattern_index)) {
				errorDetails.push_back("invalid index (range: 0 ~ 99,999)" + to_string(INT(j["index"])));
			}
		}
		break;
		case 3: //byte_offset
		{
			regex pattern_byte_offset("^(0|[1-9][0-9]{0,2}|1000)$");
			if (!regex_match(to_string(INT(j["byte_offset"])), pattern_byte_offset)) {
				errorDetails.push_back("invalid byte offset (range: 0 ~ 1,000)" + to_string(INT(j["byte_offset"])));
			}
		}
		break;
		case 4: //bit_offset
		{
			regex pattern_bit_offset("^[0-7]$");
			if (!regex_match(to_string(INT(j["bit_offset"])), pattern_bit_offset)) {
				errorDetails.push_back("invalid bit offset (range: 0 ~ 7)" + to_string(INT(j["bit_offset"])));
			}
		}
		break;
		case 5: // tag_key
			//use getDataTypeForKey function to check
			if (getDataTypeForKey(j["tag_key"].get<std::string>()) == TagDataType::UNKNOWN_TYPE) {
				errorDetails.push_back("invalid tag key (ex. must start with BO-BY-WO-...etc and then four numbers)" + j["tag_key"].get<std::string>());
			}
			break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Create_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "create operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = s7_umap_operation_data_mapping_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Create_Operartion_Data_Mapping";
			jsonResponse["data"]["message"] = "create operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Create_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_S7_Update_Operartion_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "operation_key", "index","byte_offset", "bit_offset","tag_key" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (s7_umap_operation_datamapping_config_metadata.find(j["id"]) == s7_umap_operation_datamapping_config_metadata.end()) {
				errorDetails.push_back("operation data mapping id not exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation data mapping id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // operation_key
			if (s7_umap_operation_config_metadata.find(j["operation_key"]) == s7_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation key not exists:" + j["operation_key"].get<std::string>());
			}
			break;
		case 2: //index
		{
			regex pattern_index("^([0-9]|[1-9][0-9]{1,4})$");
			if (!regex_match(to_string(INT(j["index"])), pattern_index)) {
				errorDetails.push_back("invalid index (range: 0 ~ 99,999)" + to_string(INT(j["index"])));
			}
		}
		break;
		case 3: //byte_offset
		{
			regex pattern_byte_offset("^(0|[1-9][0-9]{0,2}|1000)$");
			if (!regex_match(to_string(INT(j["byte_offset"])), pattern_byte_offset)) {
				errorDetails.push_back("invalid byte offset (range: 0 ~ 1,000)" + to_string(INT(j["byte_offset"])));
			}
		}
		break;
		case 4: //bit_offset
		{
			regex pattern_bit_offset("^[0-7]$");
			if (!regex_match(to_string(INT(j["bit_offset"])), pattern_bit_offset)) {
				errorDetails.push_back("invalid bit offset (range: 0 ~ 7)" + to_string(INT(j["bit_offset"])));
			}
		}
		break;
		case 5: // tag_key
			//use getDataTypeForKey function to check
			if (getDataTypeForKey(j["tag_key"].get<std::string>()) == TagDataType::UNKNOWN_TYPE) {
				errorDetails.push_back("invalid tag key (ex. must start with BO-BY-WO-...etc and then four numbers)" + j["tag_key"].get<std::string>());
			}
			break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Update_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "update operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = s7_umap_operation_data_mapping_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Update_Operartion_Data_Mapping";
			jsonResponse["data"]["message"] = "update operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Update_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_S7_Delete_Operation_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (s7_umap_operation_datamapping_config_metadata.find(j["id"]) == s7_umap_operation_datamapping_config_metadata.end()) {
			errorDetails.push_back("operation data mapping id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Delete_Operation_Data_Mapping";
		jsonResponse["data"]["message"] = "delete operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = s7_umap_operation_data_mapping_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Delete_Operation_Data_Mapping";
			jsonResponse["data"]["message"] = "delete operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Delete_Operation_Data_Mapping";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_S7_Get_Single_Operation_Data_Mapping_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (s7_umap_operation_datamapping_config_metadata.find(j["id"]) == s7_umap_operation_datamapping_config_metadata.end()) {
			errorDetails.push_back("operation data mapping id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Get_Single_Operation_Data_Mapping_Config";
		jsonResponse["data"]["message"] = "getting operation data mapping config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = s7_umap_operation_data_mapping_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Get_Single_Operation_Data_Mapping_Config";
			jsonResponse["data"]["message"] = "getting operation data mapping config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Get_Single_Operation_Data_Mapping_Config";
		jsonResponse["data"]["message"] = "getting operation data mapping config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_S7_Get_All_Operation_Data_Mapping_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = s7_umap_operation_data_mapping_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the operations data mapping map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Get_All_Operation_Data_Mapping_Configs";
		jsonResponse["data"]["message"] = "getting all operation data mapping configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_S7_Get_All_Operation_Data_Mapping_Configs";
	jsonResponse["data"]["message"] = "getting all operation data mapping configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_S7_Delete_All_Operation_Data_Mapping_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = s7_umap_operation_data_mapping_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the operations data mapping map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Delete_All_Operation_Data_Mapping_Configs";
		jsonResponse["data"]["message"] = "delete all operation data mapping configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_S7_Delete_All_Operation_Data_Mapping_Configs";
	jsonResponse["data"]["message"] = "delete all operation data mapping configs done";
	return jsonResponse;
}
json HANDLE_S7_Save_All_Configs(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "path" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // path
		{
			regex pattern_path("^.{1,255}$");
			if (!regex_match(j["path"].get<std::string>(), pattern_path)) {
				errorDetails.push_back("invalid path (min 1 char - max 255 char)" + j["path"].get<std::string>());
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Save_All_Configs";
		jsonResponse["data"]["message"] = "saving all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = s7_save_all_configs(j);
		if (result != 0) {
			errorDetails.push_back("coudn't create or overwrite to the file");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Save_All_Configs";
			jsonResponse["data"]["message"] = "saving all configs fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Save_All_Configs";
		jsonResponse["data"]["message"] = "saving all configs done";
	}
	return jsonResponse;
}
json HANDLE_S7_Load_All_Configs(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "path" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // path
		{
			regex pattern_path("^.{1,255}$");
			if (!regex_match(j["path"].get<std::string>(), pattern_path)) {
				errorDetails.push_back("invalid path (min 1 char - max 255 char)" + j["path"].get<std::string>());
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Load_All_Configs";
		jsonResponse["data"]["message"] = "loading all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = s7_load_all_configs(j);
		if (result != 0) {
			errorDetails.push_back("coudn't open the file");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Load_All_Configs";
			jsonResponse["data"]["message"] = "loading all configs fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Load_All_Configs";
		jsonResponse["data"]["message"] = "loading all configs done";
	}
	return jsonResponse;
}
json HANDLE_S7_Get_All_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = s7_umaps_configs_get_all_metadata();
	if (result.empty()) {
		errorDetails.push_back("error access the configs");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Get_All_Configs";
		jsonResponse["data"]["message"] = "getting all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_S7_Get_All_Configs";
	jsonResponse["data"]["message"] = "getting all configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_S7_Stop_Process(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = s7_stop_process();
	if (result != 0) {
		errorDetails.push_back("error sending process signal");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Stop_Process";
		jsonResponse["data"]["message"] = "stop process fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_S7_Stop_Process";
	jsonResponse["data"]["message"] = "stop process done";
	return jsonResponse;
}
json HANDLE_S7_Get_Child_Status(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	string result = s7_get_child_process_status();
	if (result == "") {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Get_Child_Status";
		jsonResponse["data"]["message"] = "getting child status fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_S7_Get_Child_Status";
	jsonResponse["data"]["message"] = "getting child status done";
	jsonResponse["data"]["status"] = result;
	return jsonResponse;
}
json HANDLE_S7_Process_Update(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","value" };

	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 1 && s7_umap_operation_config_metadata[j["id"]]["operation_type"] == 0) { // if it's read operation don't check the value field
			continue;
		}
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // id
			if (s7_umap_operation_config_metadata.find(j["id"]) == s7_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
				break;
			}
			break;
		case 1: // value
		{
			int data_size = s7_umap_operation_config_metadata[j["id"]]["data_size"];
			switch (data_size)
			{
			case 0://bit
			{
				regex pattern_boolean_value("^(0|1)$");
				if (!regex_match(to_string(INT(j["value"])), pattern_boolean_value)) {
					errorDetails.push_back("invalid value for Bool data type (0 - 1)" + to_string(INT(j["value"])));
				}
			}
				break;
			case 1://byte
			{
				regex pattern_sint_value("^(-?(12[0-7]|1[01][0-9]|[1-9]?[0-9]))$");
				if (!regex_match(to_string(INT(j["value"])), pattern_sint_value)) {
					errorDetails.push_back("invalid value for Byte data type (-128 to 127)" + to_string(INT(j["value"])));
				}
			}
				break;
			case 2: //int
			{
				regex pattern_int_value("^(-?(3276[0-7]|327[0-5][0-9]|32[0-6][0-9]{2}|[1-9]?[0-9]{1,3}))$");
				if (!regex_match(to_string(INT(j["value"])), pattern_int_value)) {
					errorDetails.push_back("invalid value for INT data type (-32,768 to 32,767)" + to_string(INT(j["value"])));
				}
			}
				break;
			case 3://dint
			{
				regex pattern_dint_value("^(-?(214748364[0-7]|21474836[0-3][0-9]|2147483[0-5][0-9]{2}|214748[0-2][0-9]{3}|21474[0-7][0-9]{4}|2147[0-3][0-9]{5}|214[0-6][0-9]{6}|21[0-3][0-9]{7}|2[01][0-9]{8}|[1-9][0-9]{0,8}))$");
				if (!regex_match(to_string(INT(j["value"])), pattern_dint_value)) {
					errorDetails.push_back("invalid value for DINT data type (-2,147,483,648 to 2,147,483,647)" + to_string(INT(j["value"])));
				}
			}
				break;
			case 4://uint
			{
				regex pattern_uint_value("^(6553[0-5]|655[0-2][0-9]|65[0-4][0-9]{2}|6[0-4][0-9]{3}|[1-5][0-9]{4}|[1-9][0-9]{0,3}|0)$");
				if (!regex_match(to_string(INT(j["value"])), pattern_uint_value)) {
					errorDetails.push_back("invalid value for UINT data type (0 to 65,535)" + to_string(INT(j["value"])));
				}
			}
				break;
			case 5://real
			{
				regex pattern_real_value("^-?([0-9]+(\.[0-9]+)?([eE][-+]?[0-9]+)?)$");
				if (!regex_match(to_string(FLOAT(j["value"])), pattern_real_value)) {
					errorDetails.push_back("invalid value for REAL data type (IEEE 754 floating point)" + to_string(INT(j["value"])));
				}
			}
				break;
			default:
				break;
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Process_Update";
		jsonResponse["data"]["message"] = "process update value fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else if (s7_umap_operation_config_metadata[j["id"]]["operation_type"] == 0) {
		// read
		string result = s7_umap_operation_read_value(j);
		if (result == "") {
			errorDetails.push_back("error reading the operation value");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Process_Update";
			jsonResponse["data"]["message"] = "process update value fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Process_Update";
		jsonResponse["data"]["message"] = "process update value done";
		jsonResponse["data"]["value"] = result;
		return jsonResponse;

	}
	else {
		// write
		int result = s7_umap_operation_write_value(j);
		if (result != 0) {
			errorDetails.push_back("error writing the operation value");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Process_Update";
			jsonResponse["data"]["message"] = "process update value fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Process_Update";
		jsonResponse["data"]["message"] = "process update value done";
		return jsonResponse;
	}
}
json HANDLE_S7_Process_Execute(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (s7_umap_operation_config_metadata.find(j["id"]) == s7_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Process_Execute";
		jsonResponse["data"]["message"] = "process execute order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = s7_operation_execute_order(j);
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("operation id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Process_Execute";
			jsonResponse["data"]["message"] = "process execute order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Process_Execute";
		jsonResponse["data"]["message"] = "process execute order done";
	}
	return jsonResponse;
}
json HANDLE_S7_Server_Connect(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (s7_umap_server_config_metadata.find(j["id"]) == s7_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Server_Connect";
		jsonResponse["data"]["message"] = "connection server order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = s7_server_connection_order(j);
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("server id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Server_Connect";
			jsonResponse["data"]["message"] = "connection server order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Server_Connect";
		jsonResponse["data"]["message"] = "connection server order done";
	}
	return jsonResponse;
}
json HANDLE_S7_Server_Disconnect(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (s7_umap_server_config_metadata.find(j["id"]) == s7_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Server_Disconnect";
		jsonResponse["data"]["message"] = "disconnection server order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = s7_server_disconnection_order(j);
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("server id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Server_Disconnect";
			jsonResponse["data"]["message"] = "disconnection server order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Server_Disconnect";
		jsonResponse["data"]["message"] = "disconnection server order done";
	}
	return jsonResponse;
}
json HANDLE_S7_Server_Reconnect(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "enable" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (s7_umap_server_config_metadata.find(j["id"]) == s7_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}

		switch (i)
		{
		case 0: // id
			if (s7_umap_server_config_metadata.find(j["id"]) == s7_umap_server_config_metadata.end()) {
				errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
			}
			break;
		case 1: //enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid enable value (true - false)" + to_string(INT(j["enable"])));
			}
		}
		break;
		break;

		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Server_Reconnect";
		jsonResponse["data"]["message"] = "auto reconnect tag order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result;
		if (INT(j["enable"])) {
			result = s7_server_reconnect_enable_order(j);
		}
		else {
			result = s7_server_reconnect_disable_order(j);
		}
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("server id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_S7_Server_Reconnect";
			jsonResponse["data"]["message"] = "auto reconnect server order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_S7_Server_Reconnect";
		jsonResponse["data"]["message"] = "auto reconnect server order done";
	}
	return jsonResponse;
}
json HANDLE_S7_Get_Connection_Statuses(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = s7_get_servers_connection_status();
	if (result.empty()) {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Get_Connection_Statuses";
		jsonResponse["data"]["message"] = "getting connection statuses fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_S7_Get_Connection_Statuses";
	jsonResponse["data"]["message"] = "getting connection statuses done";
	jsonResponse["data"]["statuses"] = result;
	return jsonResponse;
}
json HANDLE_S7_Get_Operation_Count(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = s7_get_operations_execute_count();
	if (result.empty()) {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Get_Operation_Count";
		jsonResponse["data"]["message"] = "getting operations execution count fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_S7_Get_Operation_Count";
	jsonResponse["data"]["message"] = "getting operations execution count done";
	jsonResponse["data"]["statuses"] = result;
	return jsonResponse;
}
json HANDLE_S7_Apply_Data(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = s7_apply_action();
	if (result != 0) {
		if (result == -1) {
			errorDetails.push_back("child process is terminated");
		}
		else {
			errorDetails.push_back("error storing data in the shared memory");
		}
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_S7_Apply_Data";
		jsonResponse["data"]["message"] = "apply data fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_S7_Apply_Data";
	jsonResponse["data"]["message"] = "apply data done";
	jsonResponse["data"]["data"] = result;
	return jsonResponse;
}

//MBTCPC
json HANDLE_MBTCPC_Create_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","server_name", "ip", "port", "timeout_sec", "timeout_usec", "mandatory", "auto_reconnect"};
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (mbtcpc_umap_server_config_metadata.find(j["id"]) != mbtcpc_umap_server_config_metadata.end()) {
				errorDetails.push_back("server id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid server id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_name
			if (isUnique(mbtcpc_umap_server_config_metadata, "server_name", j["server_name"].get<std::string>())) {
				errorDetails.push_back("server name already exists : " + j["server_name"].get<std::string>());
			}
			else {
				regex pattern_server_name("^.{1,40}$");
				if (!regex_match(j["server_name"].get<std::string>(), pattern_server_name)) {
					errorDetails.push_back("invalid server name (min 1 char - max 40 char)" + j["server_name"].get<std::string>());
				}
			}
			break;
		case 2: //ip
		{
			regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
			if (!regex_match(j["ip"].get<std::string>(), pattern_ip)) {
				errorDetails.push_back("invalid ip (xxx.xxx.xxx.xxx)" + j["ip"].get<std::string>());
			}
		}
		break;
		case 3: //port
		{
			regex pattern_port("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["port"])), pattern_port)) {
				errorDetails.push_back("invalid cpu port (range: 0 ~ 999,999)" + to_string(INT(j["port"])));
			}
		}
		break;
		case 4: //timeout_sec
		{
			regex pattern_timeout_sec("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["timeout_sec"])), pattern_timeout_sec)) {
				errorDetails.push_back("invalid cpu timeout sec (range: 0 ~ 999,999)" + to_string(INT(j["timeout_sec"])));
			}
		}
		break;
		case 5: //timeout_usec
		{
			regex pattern_timeout_usec("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["timeout_usec"])), pattern_timeout_usec)) {
				errorDetails.push_back("invalid cpu timeout usec (range: 0 ~ 999,999)" + to_string(INT(j["timeout_usec"])));
			}
		}
		break;
		case 6: //mandatory
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["mandatory"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid mandatory value (true - false)" + to_string(INT(j["mandatory"])));
			}
		}
		break;
		case 7: //auto_reconnect
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["auto_reconnect"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid auto reconnect value (true - false)" + to_string(INT(j["auto_reconnect"])));
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Create_Server";
		jsonResponse["data"]["message"] = "create server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcpc_umap_server_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Create_Server";
			jsonResponse["data"]["message"] = "create server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Create_Server";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Update_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","server_name", "ip", "port", "timeout_sec", "timeout_usec", "mandatory", "auto_reconnect"};
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (mbtcpc_umap_server_config_metadata.find(j["id"]) == mbtcpc_umap_server_config_metadata.end()) {
				errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid server id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_name
			if (isUnique_update(mbtcpc_umap_server_config_metadata, "server_name", j["server_name"].get<std::string>(), j["id"].get<std::string>())) {
				errorDetails.push_back("server name already exists : " + j["server_name"].get<std::string>());
			}
			else {
				regex pattern_server_name("^.{1,40}$");
				if (!regex_match(j["server_name"].get<std::string>(), pattern_server_name)) {
					errorDetails.push_back("invalid server name (min 1 char - max 40 char)" + j["server_name"].get<std::string>());
				}
			}
			break;
		case 2: //ip
		{
			regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
			if (!regex_match(j["ip"].get<std::string>(), pattern_ip)) {
				errorDetails.push_back("invalid ip (xxx.xxx.xxx.xxx)" + j["ip"].get<std::string>());
			}
		}
		break;
		case 3: //port
		{
			regex pattern_port("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["port"])), pattern_port)) {
				errorDetails.push_back("invalid cpu port (range: 0 ~ 999,999)" + to_string(INT(j["port"])));
			}
		}
		break;
		case 4: //timeout_sec
		{
			regex pattern_timeout_sec("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["timeout_sec"])), pattern_timeout_sec)) {
				errorDetails.push_back("invalid cpu timeout sec (range: 0 ~ 999,999)" + to_string(INT(j["timeout_sec"])));
			}
		}
		break;
		case 5: //timeout_usec
		{
			regex pattern_timeout_usec("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["timeout_usec"])), pattern_timeout_usec)) {
				errorDetails.push_back("invalid cpu timeout usec (range: 0 ~ 999,999)" + to_string(INT(j["timeout_usec"])));
			}
		}
		break;
		case 6: //mandatory
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["mandatory"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid mandatory value (true - false)" + to_string(INT(j["mandatory"])));
			}
		}
		break;
		case 7: //auto_reconnect
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["auto_reconnect"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid auto reconnect value (true - false)" + to_string(INT(j["auto_reconnect"])));
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Update_Server";
		jsonResponse["data"]["message"] = "update server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcpc_umap_server_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Update_Server";
			jsonResponse["data"]["message"] = "update server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Update_Server";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Delete_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (mbtcpc_umap_server_config_metadata.find(j["id"]) == mbtcpc_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Delete_Server";
		jsonResponse["data"]["message"] = "delete server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcpc_umap_server_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Delete_Server";
			jsonResponse["data"]["message"] = "delete server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Delete_Server";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Get_Single_Server_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (mbtcpc_umap_server_config_metadata.find(j["id"]) == mbtcpc_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Get_Single_Server_Config";
		jsonResponse["data"]["message"] = "getting server config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = mbtcpc_umap_server_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Get_Single_Server_Config";
			jsonResponse["data"]["message"] = "getting server config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Get_Single_Server_Config";
		jsonResponse["data"]["message"] = "getting server config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Get_All_Server_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = mbtcpc_umap_server_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the servers map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Get_All_Server_Configs";
		jsonResponse["data"]["message"] = "getting all server configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPC_Get_All_Server_Configs";
	jsonResponse["data"]["message"] = "getting all server configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_MBTCPC_Delete_All_Server_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = mbtcpc_umap_server_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the servers map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Delete_All_Server_Configs";
		jsonResponse["data"]["message"] = "delete all server configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPC_Delete_All_Server_Configs";
	jsonResponse["data"]["message"] = "delete all server configs done";
	return jsonResponse;
}
json HANDLE_MBTCPC_Create_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "server_key", "start_address", "data_type", "no_of_addresses", "operation_type","operation_mode", "on_write_new_value","cyclic_time","on_change_bool_index" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 8 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "2")) { // the cyclic_time is not required if operation_mode is 0 or 2
			continue;
		}
		if (i == 9 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "1")) { // the on_change_bool_index is not required if operation_mode is 0 or 1
			continue;
		}

		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (mbtcpc_umap_operation_config_metadata.find(j["id"]) != mbtcpc_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_key
			if (mbtcpc_umap_server_config_metadata.find(j["server_key"]) == mbtcpc_umap_server_config_metadata.end()) {
				errorDetails.push_back("server key not exists:" + j["server_key"].get<std::string>());
			}
			break;
		case 2: //start_address
		{
			regex pattern_start_address("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["start_address"])), pattern_start_address)) {
				errorDetails.push_back("invalid Start Address (range: 0 ~ 999,999)" + to_string(INT(j["start_address"])));
			}
		}
		break;
		case 3: //data_type
		{
			regex pattern_data_type("^(0|1|2|3)$");
			if (!regex_match(to_string(INT(j["data_type"])), pattern_data_type)) {
				errorDetails.push_back("invalid Data Type Index Value (0~3) ('BITS':0,'REGISTERS':1,'INPUT_BITS':2,'INPUT_REGISTERS':3 )" + to_string(INT(j["data_type"])));
			}
		}
		break;
		case 4: //no_of_addresses
		{
			regex pattern_no_of_addresses("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["no_of_addresses"])), pattern_no_of_addresses)) {
				errorDetails.push_back("invalid No of Values (range: 1 ~ 999,999)" + to_string(INT(j["no_of_addresses"])));
			}
		}
		break;
		case 5: //operation_type
		{
			regex pattern_operation_type("^(0|1)$");
			if (!regex_match(to_string(INT(j["operation_type"])), pattern_operation_type)) {
				errorDetails.push_back("invalid operation type value (0 - 1)" + to_string(INT(j["operation_type"])));
			}
		}
		break;
		case 6: //operation_mode
		{
			regex pattern_operation_mode("^(0|1|2)$");
			if (!regex_match(to_string(INT(j["operation_mode"])), pattern_operation_mode)) {
				errorDetails.push_back("invalid operation mode value (0 - 1 - 2)" + to_string(INT(j["operation_mode"])));
			}
		}
		break;
		case 7: //on_write_new_value
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["on_write_new_value"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (on write new value) enable value (true - false)" + to_string(INT(j["on_write_new_value"])));
			}
		}
		break;
		case 8: //cyclic_time
		{
			regex pattern_cyclic_time("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["cyclic_time"])), pattern_cyclic_time)) {
				errorDetails.push_back("invalid cyclic time (range: 1 ~ 999,999)" + to_string(INT(j["cyclic_time"])));
			}
		}
		break;
		case 9: //on_change_bool_index
		{
			regex pattern_on_change_bool_index("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["on_change_bool_index"])), pattern_on_change_bool_index)) {
				errorDetails.push_back("invalid on-change bool index (range: 0 ~ 999,999)" + to_string(INT(j["on_change_bool_index"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Create_Operation";
		jsonResponse["data"]["message"] = "create operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcpc_umap_operation_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Create_Operation";
			jsonResponse["data"]["message"] = "create operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Create_Operation";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Update_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "server_key", "start_address", "data_type", "no_of_addresses", "operation_type","operation_mode", "on_write_new_value","cyclic_time","on_change_bool_index" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 8 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "2")) { // the cyclic_time is not required if operation_mode is 0 or 2
			continue;
		}
		if (i == 9 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "1")) { // the on_change_bool_index is not required if operation_mode is 0 or 1
			continue;
		}

		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (mbtcpc_umap_operation_config_metadata.find(j["id"]) == mbtcpc_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_key
			if (mbtcpc_umap_server_config_metadata.find(j["server_key"]) == mbtcpc_umap_server_config_metadata.end()) {
				errorDetails.push_back("server key not exists:" + j["server_key"].get<std::string>());
			}
			break;
		case 2: //start_address
		{
			regex pattern_start_address("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["start_address"])), pattern_start_address)) {
				errorDetails.push_back("invalid Start Address (range: 0 ~ 999,999)" + to_string(INT(j["start_address"])));
			}
		}
		break;
		case 3: //data_type
		{
			regex pattern_data_type("^(0|1|2|3)$");
			if (!regex_match(to_string(INT(j["data_type"])), pattern_data_type)) {
				errorDetails.push_back("invalid Data Type Index Value (0~3) ('BITS':0,'REGISTERS':1,'INPUT_BITS':2,'INPUT_REGISTERS':3 )" + to_string(INT(j["data_type"])));
			}
		}
		break;
		case 4: //no_of_addresses
		{
			regex pattern_no_of_addresses("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["no_of_addresses"])), pattern_no_of_addresses)) {
				errorDetails.push_back("invalid No of Values (range: 1 ~ 999,999)" + to_string(INT(j["no_of_addresses"])));
			}
		}
		break;
		case 5: //operation_type
		{
			regex pattern_operation_type("^(0|1)$");
			if (!regex_match(to_string(INT(j["operation_type"])), pattern_operation_type)) {
				errorDetails.push_back("invalid operation type value (0 - 1)" + to_string(INT(j["operation_type"])));
			}
		}
		break;
		case 6: //operation_mode
		{
			regex pattern_operation_mode("^(0|1|2)$");
			if (!regex_match(to_string(INT(j["operation_mode"])), pattern_operation_mode)) {
				errorDetails.push_back("invalid operation mode value (0 - 1 - 2)" + to_string(INT(j["operation_mode"])));
			}
		}
		break;
		case 7: //on_write_new_value
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["on_write_new_value"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (on write new value) enable value (true - false)" + to_string(INT(j["on_write_new_value"])));
			}
		}
		break;
		case 8: //cyclic_time
		{
			regex pattern_cyclic_time("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["cyclic_time"])), pattern_cyclic_time)) {
				errorDetails.push_back("invalid cyclic time (range: 1 ~ 999,999)" + to_string(INT(j["cyclic_time"])));
			}
		}
		break;
		case 9: //on_change_bool_index
		{
			regex pattern_on_change_bool_index("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["on_change_bool_index"])), pattern_on_change_bool_index)) {
				errorDetails.push_back("invalid on-change bool index (range: 0 ~ 999,999)" + to_string(INT(j["on_change_bool_index"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Update_Operation";
		jsonResponse["data"]["message"] = "update operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcpc_umap_operation_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Update_Operation";
			jsonResponse["data"]["message"] = "update operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Update_Operation";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Delete_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (mbtcpc_umap_operation_config_metadata.find(j["id"]) == mbtcpc_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Delete_Operation";
		jsonResponse["data"]["message"] = "delete operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcpc_umap_operation_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Delete_Operation";
			jsonResponse["data"]["message"] = "delete operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Delete_Operation";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Get_Single_Operation_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (mbtcpc_umap_operation_config_metadata.find(j["id"]) == mbtcpc_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Get_Single_Operation_Config";
		jsonResponse["data"]["message"] = "getting operation config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = mbtcpc_umap_operation_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Get_Single_Operation_Config";
			jsonResponse["data"]["message"] = "getting operation config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Get_Single_Operation_Config";
		jsonResponse["data"]["message"] = "getting operation config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Get_All_Operation_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = mbtcpc_umap_operation_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the operations map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Get_All_Operation_Configs";
		jsonResponse["data"]["message"] = "getting all operation configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPC_Get_All_Operation_Configs";
	jsonResponse["data"]["message"] = "getting all operation configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_MBTCPC_Delete_All_Operation_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = mbtcpc_umap_operation_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the operations map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Delete_All_Operation_Configs";
		jsonResponse["data"]["message"] = "delete all operation configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPC_Delete_All_Operation_Configs";
	jsonResponse["data"]["message"] = "delete all operation configs done";
	return jsonResponse;
}
json HANDLE_MBTCPC_Get_Diagnostics(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = mbtcpc_getDiagTillEnd();
	if (result.empty()) {
		errorDetails.push_back("error access the diag shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Get_Diagnostics";
		jsonResponse["data"]["message"] = "getting diagnostics data fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPC_Get_Diagnostics";
	jsonResponse["data"]["message"] = "getting diagnostics data done";
	jsonResponse["data"]["diagnostics"] = result;
	return jsonResponse;
}
json HANDLE_MBTCPC_Create_Operartion_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "operation_key", "index","byte_offset", "bit_offset","tag_key" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (mbtcpc_umap_operation_datamapping_config_metadata.find(j["id"]) != mbtcpc_umap_operation_datamapping_config_metadata.end()) {
				errorDetails.push_back("operation data mapping id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation data mapping id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // operation_key
			if (mbtcpc_umap_operation_config_metadata.find(j["operation_key"]) == mbtcpc_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation key not exists:" + j["operation_key"].get<std::string>());
			}
			break;
		case 2: //index
		{
			regex pattern_index("^([0-9]|[1-9][0-9]{1,4})$");
			if (!regex_match(to_string(INT(j["index"])), pattern_index)) {
				errorDetails.push_back("invalid index (range: 0 ~ 99,999)" + to_string(INT(j["index"])));
			}
		}
		break;
		case 3: //byte_offset
		{
			regex pattern_byte_offset("^(0|[1-9][0-9]{0,2}|1000)$");
			if (!regex_match(to_string(INT(j["byte_offset"])), pattern_byte_offset)) {
				errorDetails.push_back("invalid byte offset (range: 0 ~ 1,000)" + to_string(INT(j["byte_offset"])));
			}
		}
		break;
		case 4: //bit_offset
		{
			regex pattern_bit_offset("^[0-7]$");
			if (!regex_match(to_string(INT(j["bit_offset"])), pattern_bit_offset)) {
				errorDetails.push_back("invalid bit offset (range: 0 ~ 7)" + to_string(INT(j["bit_offset"])));
			}
		}
		break;
		case 5: // tag_key
			//use getDataTypeForKey function to check
			if (getDataTypeForKey(j["tag_key"].get<std::string>()) == TagDataType::UNKNOWN_TYPE) {
				errorDetails.push_back("invalid tag key (ex. must start with BO-BY-WO-...etc and then four numbers)" + j["tag_key"].get<std::string>());
			}
			break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Create_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "create operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcpc_umap_operation_data_mapping_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Create_Operartion_Data_Mapping";
			jsonResponse["data"]["message"] = "create operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Create_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Update_Operartion_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "operation_key", "index","byte_offset", "bit_offset","tag_key" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (mbtcpc_umap_operation_datamapping_config_metadata.find(j["id"]) == mbtcpc_umap_operation_datamapping_config_metadata.end()) {
				errorDetails.push_back("operation data mapping id not exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation data mapping id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // operation_key
			if (mbtcpc_umap_operation_config_metadata.find(j["operation_key"]) == mbtcpc_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation key not exists:" + j["operation_key"].get<std::string>());
			}
			break;
		case 2: //index
		{
			regex pattern_index("^([0-9]|[1-9][0-9]{1,4})$");
			if (!regex_match(to_string(INT(j["index"])), pattern_index)) {
				errorDetails.push_back("invalid index (range: 0 ~ 99,999)" + to_string(INT(j["index"])));
			}
		}
		break;
		case 3: //byte_offset
		{
			regex pattern_byte_offset("^(0|[1-9][0-9]{0,2}|1000)$");
			if (!regex_match(to_string(INT(j["byte_offset"])), pattern_byte_offset)) {
				errorDetails.push_back("invalid byte offset (range: 0 ~ 1,000)" + to_string(INT(j["byte_offset"])));
			}
		}
		break;
		case 4: //bit_offset
		{
			regex pattern_bit_offset("^[0-7]$");
			if (!regex_match(to_string(INT(j["bit_offset"])), pattern_bit_offset)) {
				errorDetails.push_back("invalid bit offset (range: 0 ~ 7)" + to_string(INT(j["bit_offset"])));
			}
		}
		break;
		case 5: // tag_key
			//use getDataTypeForKey function to check
			if (getDataTypeForKey(j["tag_key"].get<std::string>()) == TagDataType::UNKNOWN_TYPE) {
				errorDetails.push_back("invalid tag key (ex. must start with BO-BY-WO-...etc and then four numbers)" + j["tag_key"].get<std::string>());
			}
			break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Update_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "update operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcpc_umap_operation_data_mapping_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Update_Operartion_Data_Mapping";
			jsonResponse["data"]["message"] = "update operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Update_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Delete_Operation_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (mbtcpc_umap_operation_datamapping_config_metadata.find(j["id"]) == mbtcpc_umap_operation_datamapping_config_metadata.end()) {
			errorDetails.push_back("operation data mapping id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Delete_Operation_Data_Mapping";
		jsonResponse["data"]["message"] = "delete operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcpc_umap_operation_data_mapping_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Delete_Operation_Data_Mapping";
			jsonResponse["data"]["message"] = "delete operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Delete_Operation_Data_Mapping";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Get_Single_Operation_Data_Mapping_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (mbtcpc_umap_operation_datamapping_config_metadata.find(j["id"]) == mbtcpc_umap_operation_datamapping_config_metadata.end()) {
			errorDetails.push_back("operation data mapping id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Get_Single_Operation_Data_Mapping_Config";
		jsonResponse["data"]["message"] = "getting operation data mapping config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = mbtcpc_umap_operation_data_mapping_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Get_Single_Operation_Data_Mapping_Config";
			jsonResponse["data"]["message"] = "getting operation data mapping config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Get_Single_Operation_Data_Mapping_Config";
		jsonResponse["data"]["message"] = "getting operation data mapping config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Get_All_Operation_Data_Mapping_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = mbtcpc_umap_operation_data_mapping_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the operations data mapping map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Get_All_Operation_Data_Mapping_Configs";
		jsonResponse["data"]["message"] = "getting all operation data mapping configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPC_Get_All_Operation_Data_Mapping_Configs";
	jsonResponse["data"]["message"] = "getting all operation data mapping configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_MBTCPC_Delete_All_Operation_Data_Mapping_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = mbtcpc_umap_operation_data_mapping_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the operations data mapping map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Delete_All_Operation_Data_Mapping_Configs";
		jsonResponse["data"]["message"] = "delete all operation data mapping configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPC_Delete_All_Operation_Data_Mapping_Configs";
	jsonResponse["data"]["message"] = "delete all operation data mapping configs done";
	return jsonResponse;
}
json HANDLE_MBTCPC_Save_All_Configs(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "path" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // path
		{
			regex pattern_path("^.{1,255}$");
			if (!regex_match(j["path"].get<std::string>(), pattern_path)) {
				errorDetails.push_back("invalid path (min 1 char - max 255 char)" + j["path"].get<std::string>());
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Save_All_Configs";
		jsonResponse["data"]["message"] = "saving all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcpc_save_all_configs(j);
		if (result != 0) {
			errorDetails.push_back("coudn't create or overwrite to the file");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Save_All_Configs";
			jsonResponse["data"]["message"] = "saving all configs fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Save_All_Configs";
		jsonResponse["data"]["message"] = "saving all configs done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Load_All_Configs(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "path" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // path
		{
			regex pattern_path("^.{1,255}$");
			if (!regex_match(j["path"].get<std::string>(), pattern_path)) {
				errorDetails.push_back("invalid path (min 1 char - max 255 char)" + j["path"].get<std::string>());
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Load_All_Configs";
		jsonResponse["data"]["message"] = "loading all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcpc_load_all_configs(j);
		if (result != 0) {
			errorDetails.push_back("coudn't open the file");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Load_All_Configs";
			jsonResponse["data"]["message"] = "loading all configs fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Load_All_Configs";
		jsonResponse["data"]["message"] = "loading all configs done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Get_All_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = mbtcpc_umaps_configs_get_all_metadata();
	if (result.empty()) {
		errorDetails.push_back("error access the configs");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Get_All_Configs";
		jsonResponse["data"]["message"] = "getting all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPC_Get_All_Configs";
	jsonResponse["data"]["message"] = "getting all configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_MBTCPC_Stop_Process(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = mbtcpc_stop_process();
	if (result != 0) {
		errorDetails.push_back("error sending process signal");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Stop_Process";
		jsonResponse["data"]["message"] = "stop process fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPC_Stop_Process";
	jsonResponse["data"]["message"] = "stop process done";
	return jsonResponse;
}
json HANDLE_MBTCPC_Get_Child_Status(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	string result = mbtcpc_get_child_process_status();
	if (result == "") {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Get_Child_Status";
		jsonResponse["data"]["message"] = "getting child status fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPC_Get_Child_Status";
	jsonResponse["data"]["message"] = "getting child status done";
	jsonResponse["data"]["status"] = result;
	return jsonResponse;
}
json HANDLE_MBTCPC_Process_Update(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","value" };

	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 1 && mbtcpc_umap_operation_config_metadata[j["id"]]["operation_type"] == 0) { // if it's read operation don't check the value field
			continue;
		}
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // id
			if (mbtcpc_umap_operation_config_metadata.find(j["id"]) == mbtcpc_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
				break;
			}
			break;
		case 1: // value
		{
			int data_type = mbtcpc_umap_operation_config_metadata[j["id"]]["data_type"];
			switch (data_type)
			{
			case 0://bit
			{
				regex pattern_boolean_value("^(0|1)$");
				if (!regex_match(to_string(INT(j["value"])), pattern_boolean_value)) {
					errorDetails.push_back("invalid value for Bool data type (0 - 1)" + to_string(INT(j["value"])));
				}
			}
			break;
			case 1://register
			{
				regex pattern_register_value("^(6553[0-5]|655[0-2][0-9]|65[0-4][0-9]{2}|6[0-4][0-9]{3}|[1-5][0-9]{4}|[1-9][0-9]{0,3}|0)$");
				if (!regex_match(to_string(INT(j["value"])), pattern_register_value)) {
					errorDetails.push_back("invalid value for Register data type (0 to 65,535)" + to_string(INT(j["value"])));
				}
			}
			break;
			default:
				break;
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Process_Update";
		jsonResponse["data"]["message"] = "process update value fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else if (mbtcpc_umap_operation_config_metadata[j["id"]]["operation_type"] == 0) {
		// read
		string result = mbtcpc_umap_operation_read_value(j);
		if (result == "") {
			errorDetails.push_back("error reading the operation value");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Process_Update";
			jsonResponse["data"]["message"] = "process update value fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Process_Update";
		jsonResponse["data"]["message"] = "process update value done";
		jsonResponse["data"]["value"] = result;
		return jsonResponse;

	}
	else {
		// write
		int result = mbtcpc_umap_operation_write_value(j);
		if (result != 0) {
			errorDetails.push_back("error writing the operation value");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Process_Update";
			jsonResponse["data"]["message"] = "process update value fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Process_Update";
		jsonResponse["data"]["message"] = "process update value done";
		return jsonResponse;
	}
}
json HANDLE_MBTCPC_Process_Execute(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (mbtcpc_umap_operation_config_metadata.find(j["id"]) == mbtcpc_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Process_Execute";
		jsonResponse["data"]["message"] = "process execute order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcpc_operation_execute_order(j);
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("operation id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Process_Execute";
			jsonResponse["data"]["message"] = "process execute order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Process_Execute";
		jsonResponse["data"]["message"] = "process execute order done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Server_Connect(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (mbtcpc_umap_server_config_metadata.find(j["id"]) == mbtcpc_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Server_Connect";
		jsonResponse["data"]["message"] = "connection server order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcpc_server_connection_order(j);
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("server id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Server_Connect";
			jsonResponse["data"]["message"] = "connection server order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Server_Connect";
		jsonResponse["data"]["message"] = "connection server order done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Server_Disconnect(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (mbtcpc_umap_server_config_metadata.find(j["id"]) == mbtcpc_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Server_Disconnect";
		jsonResponse["data"]["message"] = "disconnection server order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcpc_server_disconnection_order(j);
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("server id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Server_Disconnect";
			jsonResponse["data"]["message"] = "disconnection server order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Server_Disconnect";
		jsonResponse["data"]["message"] = "disconnection server order done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Server_Reconnect(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "enable" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (mbtcpc_umap_server_config_metadata.find(j["id"]) == mbtcpc_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}

		switch (i)
		{
		case 0: // id
			if (mbtcpc_umap_server_config_metadata.find(j["id"]) == mbtcpc_umap_server_config_metadata.end()) {
				errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
			}
			break;
		case 1: //enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid enable value (true - false)" + to_string(INT(j["enable"])));
			}
		}
		break;
		break;

		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Server_Reconnect";
		jsonResponse["data"]["message"] = "auto reconnect tag order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result;
		if (INT(j["enable"])) {
			result = mbtcpc_server_reconnect_enable_order(j);
		}
		else {
			result = mbtcpc_server_reconnect_disable_order(j);
		}
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("server id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPC_Server_Reconnect";
			jsonResponse["data"]["message"] = "auto reconnect server order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPC_Server_Reconnect";
		jsonResponse["data"]["message"] = "auto reconnect server order done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPC_Get_Connection_Statuses(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = mbtcpc_get_servers_connection_status();
	if (result.empty()) {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Get_Connection_Statuses";
		jsonResponse["data"]["message"] = "getting connection statuses fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPC_Get_Connection_Statuses";
	jsonResponse["data"]["message"] = "getting connection statuses done";
	jsonResponse["data"]["statuses"] = result;
	return jsonResponse;
}
json HANDLE_MBTCPC_Get_Operation_Count(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = mbtcpc_get_operations_execute_count();
	if (result.empty()) {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Get_Operation_Count";
		jsonResponse["data"]["message"] = "getting operations execution count fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPC_Get_Operation_Count";
	jsonResponse["data"]["message"] = "getting operations execution count done";
	jsonResponse["data"]["statuses"] = result;
	return jsonResponse;
}
json HANDLE_MBTCPC_Apply_Data(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = mbtcpc_apply_action();
	if (result != 0) {
		if (result == -1) {
			errorDetails.push_back("child process is terminated");
		}
		else {
			errorDetails.push_back("error storing data in the shared memory");
		}
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPC_Apply_Data";
		jsonResponse["data"]["message"] = "apply data fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPC_Apply_Data";
	jsonResponse["data"]["message"] = "apply data done";
	jsonResponse["data"]["data"] = result;
	return jsonResponse;
}

//OPCUA
json HANDLE_OPCUA_Create_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","server_name", "ip", "port", "transport_protocol", "security_enable", "security_policy", "security_signWithEncryption", "mandatory", "auto_reconnect"};
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if ((i == 6 || i == 7) && to_string(INT(j["security_enable"])) == "0") { // the security_policy and security_signWithEncryption are not required if security_signWithEncryption is false
			continue;
		}
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (opcua_umap_server_config_metadata.find(j["id"]) != opcua_umap_server_config_metadata.end()) {
				errorDetails.push_back("server id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid server id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_name
			if (isUnique(opcua_umap_server_config_metadata, "server_name", j["server_name"].get<std::string>())) {
				errorDetails.push_back("server name already exists : " + j["server_name"].get<std::string>());
			}
			else {
				regex pattern_server_name("^.{1,40}$");
				if (!regex_match(j["server_name"].get<std::string>(), pattern_server_name)) {
					errorDetails.push_back("invalid server name (min 1 char - max 40 char)" + j["server_name"].get<std::string>());
				}
			}
			break;
		case 2: //ip
		{
			regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
			if (!regex_match(j["ip"].get<std::string>(), pattern_ip)) {
				errorDetails.push_back("invalid ip (xxx.xxx.xxx.xxx)" + j["ip"].get<std::string>());
			}
		}
		break;
		case 3: //port
		{
			regex pattern_port("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["port"])), pattern_port)) {
				errorDetails.push_back("invalid cpu port (range: 0 ~ 999,999)" + to_string(INT(j["port"])));
			}
		}
		break;
		case 4: //transport_protocol
		{
			regex pattern_transport_protocol("^.{1,40}$");
			if (!regex_match(j["transport_protocol"].get<std::string>(), pattern_transport_protocol)) {
				errorDetails.push_back("invalid transport protocol (min 1 char - max 40 char)" + j["transport_protocol"].get<std::string>());
			}
		}
		break;
		case 5: //security_enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["security_enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid security enable value (true - false)" + to_string(INT(j["security_enable"])));
			}
		}
		break;
		case 6: //security_policy
		{
			regex pattern_security_policy("^.{1,40}$");
			if (!regex_match(j["security_policy"].get<std::string>(), pattern_security_policy)) {
				errorDetails.push_back("invalid security policy (min 1 char - max 40 char)" + j["security_policy"].get<std::string>());
			}
		}
		break;
		case 7: //security_signWithEncryption
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["security_signWithEncryption"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid security sign with encryption value (true - false)" + to_string(INT(j["security_signWithEncryption"])));
			}
		}
		break;
		case 8: //mandatory
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["mandatory"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid mandatory value (true - false)" + to_string(INT(j["mandatory"])));
			}
		}
		break;
		case 9: //auto_reconnect
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["auto_reconnect"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid auto reconnect value (true - false)" + to_string(INT(j["auto_reconnect"])));
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Create_Server";
		jsonResponse["data"]["message"] = "create server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcua_umap_server_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Create_Server";
			jsonResponse["data"]["message"] = "create server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Create_Server";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Update_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","server_name", "ip", "port", "transport_protocol", "security_enable", "security_policy", "security_signWithEncryption", "mandatory", "auto_reconnect"};
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if ((i == 6 || i == 7) && to_string(INT(j["security_enable"])) == "0") { // the security_policy and security_signWithEncryption are not required if security_signWithEncryption is false
			continue;
		}
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (opcua_umap_server_config_metadata.find(j["id"]) == opcua_umap_server_config_metadata.end()) {
				errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid server id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_name
			if (isUnique_update(opcua_umap_server_config_metadata, "server_name", j["server_name"].get<std::string>(), j["id"].get<std::string>())) {
				errorDetails.push_back("server name already exists : " + j["server_name"].get<std::string>());
			}
			else {
				regex pattern_server_name("^.{1,40}$");
				if (!regex_match(j["server_name"].get<std::string>(), pattern_server_name)) {
					errorDetails.push_back("invalid server name (min 1 char - max 40 char)" + j["server_name"].get<std::string>());
				}
			}
			break;
		case 2: //ip
		{
			regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
			if (!regex_match(j["ip"].get<std::string>(), pattern_ip)) {
				errorDetails.push_back("invalid ip (xxx.xxx.xxx.xxx)" + j["ip"].get<std::string>());
			}
		}
		break;
		case 3: //port
		{
			regex pattern_port("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["port"])), pattern_port)) {
				errorDetails.push_back("invalid cpu port (range: 0 ~ 999,999)" + to_string(INT(j["port"])));
			}
		}
		break;
		case 4: //transport_protocol
		{
			regex pattern_transport_protocol("^.{1,40}$");
			if (!regex_match(j["transport_protocol"].get<std::string>(), pattern_transport_protocol)) {
				errorDetails.push_back("invalid transport protocol (min 1 char - max 40 char)" + j["transport_protocol"].get<std::string>());
			}
		}
		break;
		case 5: //security_enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["security_enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid security enable value (true - false)" + to_string(INT(j["security_enable"])));
			}
		}
		break;
		case 6: //security_policy
		{
			regex pattern_security_policy("^.{1,40}$");
			if (!regex_match(j["security_policy"].get<std::string>(), pattern_security_policy)) {
				errorDetails.push_back("invalid security policy (min 1 char - max 40 char)" + j["security_policy"].get<std::string>());
			}
		}
		break;
		case 7: //security_signWithEncryption
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["security_signWithEncryption"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid security sign with encryption value (true - false)" + to_string(INT(j["security_signWithEncryption"])));
			}
		}
		break;
		case 8: //mandatory
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["mandatory"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid mandatory value (true - false)" + to_string(INT(j["mandatory"])));
			}
		}
		break;
		case 9: //auto_reconnect
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["auto_reconnect"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid auto reconnect value (true - false)" + to_string(INT(j["auto_reconnect"])));
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Update_Server";
		jsonResponse["data"]["message"] = "update server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcua_umap_server_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Update_Server";
			jsonResponse["data"]["message"] = "update server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Update_Server";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Delete_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcua_umap_server_config_metadata.find(j["id"]) == opcua_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Delete_Server";
		jsonResponse["data"]["message"] = "delete server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcua_umap_server_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Delete_Server";
			jsonResponse["data"]["message"] = "delete server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Delete_Server";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Get_Single_Server_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcua_umap_server_config_metadata.find(j["id"]) == opcua_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Get_Single_Server_Config";
		jsonResponse["data"]["message"] = "getting server config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = opcua_umap_server_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Get_Single_Server_Config";
			jsonResponse["data"]["message"] = "getting server config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Get_Single_Server_Config";
		jsonResponse["data"]["message"] = "getting server config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Get_All_Server_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = opcua_umap_server_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the servers map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Get_All_Server_Configs";
		jsonResponse["data"]["message"] = "getting all server configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUA_Get_All_Server_Configs";
	jsonResponse["data"]["message"] = "getting all server configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_OPCUA_Delete_All_Server_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = opcua_umap_server_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the servers map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Delete_All_Server_Configs";
		jsonResponse["data"]["message"] = "delete all server configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUA_Delete_All_Server_Configs";
	jsonResponse["data"]["message"] = "delete all server configs done";
	return jsonResponse;
}
json HANDLE_OPCUA_Create_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "server_key", "nameSpace_typeString_enable", "nameSpace_typeString_value", "nameSpace_typeNum", "nodeId_typeString_enable", "nodeId_typeString_value", "nodeId_typeNum", "nodeId_noOfAddresses", "data_type", "max_no_of_trials", "operation_type","operation_mode", "on_write_new_value","cyclic_time","on_change_bool_index" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 14 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "2")) { // the cyclic_time is not required if operation_mode is 0 or 2
			continue;
		}
		if (i == 15 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "1")) { // the on_change_bool_index is not required if operation_mode is 0 or 1
			continue;
		}
		if (i == 3 && to_string(INT(j["nameSpace_typeString_enable"])) == "0") { // the nameSpace_typeString_value is not required if nameSpace_typeString_enable is false
			continue;
		}
		if (i == 4 && to_string(INT(j["nameSpace_typeString_enable"])) == "1") { // the nameSpace_typeNum is not required if nameSpace_typeString_enable is true
			continue;
		}

		if (i == 6 && to_string(INT(j["nodeId_typeString_enable"])) == "0") { // the nodeId_typeString_value is not required if nodeId_typeString_enable is false
			continue;
		}
		if ((i == 7 || i == 8) && to_string(INT(j["nodeId_typeString_enable"])) == "1") { // the nodeId_typeNum and nodeId_noOfAddresses are not required if nodeId_typeString_enable is true
			continue;
		}


		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (opcua_umap_operation_config_metadata.find(j["id"]) != opcua_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_key
			if (opcua_umap_server_config_metadata.find(j["server_key"]) == opcua_umap_server_config_metadata.end()) {
				errorDetails.push_back("server key not exists:" + j["server_key"].get<std::string>());
			}
			break;
		case 2: //nameSpace_typeString_enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["nameSpace_typeString_enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (name Space type String) enable value (true - false)" + to_string(INT(j["nameSpace_typeString_enable"])));
			}
		}
		break;
		case 3: //nameSpace_typeString_value
		{
			regex pattern_nameSpace_typeString_value("^.{1,40}$");
			if (!regex_match(j["nameSpace_typeString_value"].get<std::string>(), pattern_nameSpace_typeString_value)) {
				errorDetails.push_back("invalid name Space type String value (min 1 char - max 40 char)" + j["nameSpace_typeString_value"].get<std::string>());
			}
		}
		break;
		case 4: //nameSpace_typeNum
		{
			regex pattern_nameSpace_typeNum("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["nameSpace_typeNum"])), pattern_nameSpace_typeNum)) {
				errorDetails.push_back("invalid name Space type Num (range: 0 ~ 999,999)" + to_string(INT(j["nameSpace_typeNum"])));
			}
		}
		break;

		case 5: //nodeId_typeString_enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["nodeId_typeString_enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (node Id type String) enable value (true - false)" + to_string(INT(j["nodeId_typeString_enable"])));
			}
		}
		break;
		case 6: //nodeId_typeString_value
		{
			regex pattern_nodeId_typeString_value("^.{1,40}$");
			if (!regex_match(j["nodeId_typeString_value"].get<std::string>(), pattern_nodeId_typeString_value)) {
				errorDetails.push_back("invalid node Id type String value (min 1 char - max 40 char)" + j["nodeId_typeString_value"].get<std::string>());
			}
		}
		break;
		case 7: //nodeId_typeNum
		{
			regex pattern_nodeId_typeNum("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["nodeId_typeNum"])), pattern_nodeId_typeNum)) {
				errorDetails.push_back("invalid node Id type Num (range: 0 ~ 999,999)" + to_string(INT(j["nodeId_typeNum"])));
			}
		}
		break;
		case 8: //nodeId_noOfAddresses
		{
			regex pattern_nodeId_noOfAddresses("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["nodeId_noOfAddresses"])), pattern_nodeId_noOfAddresses)) {
				errorDetails.push_back("invalid node Id no Of Addresses of type Num (range: 1 ~ 999,999)" + to_string(INT(j["nodeId_noOfAddresses"])));
			}
		}
		break;
		case 9: //data_type
		{
			regex pattern_data_type("^(1|2|3|4|5|6|7)$");
			if (!regex_match(to_string(INT(j["data_type"])), pattern_data_type)) {
				errorDetails.push_back("invalid Data Type Index Value (1~7) ('BYTE':1,'INT':2,'DINT':3,'LONGLONG':4,'REAL':5,'BOOL':6,'STRING':7)" + to_string(INT(j["data_type"])));
			}
		}
		break;
		case 10: //max_no_of_trials
		{
			regex pattern_max_no_of_trials("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["max_no_of_trials"])), pattern_max_no_of_trials)) {
				errorDetails.push_back("invalid max no of trials value (range: 1 ~ 999,999)" + to_string(INT(j["max_no_of_trials"])));
			}
		}
		break;
		case 11: //operation_type
		{
			regex pattern_operation_type("^(0|1)$");
			if (!regex_match(to_string(INT(j["operation_type"])), pattern_operation_type)) {
				errorDetails.push_back("invalid operation type value (0 - 1)" + to_string(INT(j["operation_type"])));
			}
		}
		break;
		case 12: //operation_mode
		{
			regex pattern_operation_mode("^(0|1|2)$");
			if (!regex_match(to_string(INT(j["operation_mode"])), pattern_operation_mode)) {
				errorDetails.push_back("invalid operation mode value (0 - 1 - 2)" + to_string(INT(j["operation_mode"])));
			}
		}
		break;
		case 13: //on_write_new_value
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["on_write_new_value"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (on write new value) enable value (true - false)" + to_string(INT(j["on_write_new_value"])));
			}
		}
		break;
		case 14: //cyclic_time
		{
			regex pattern_cyclic_time("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["cyclic_time"])), pattern_cyclic_time)) {
				errorDetails.push_back("invalid cyclic time (range: 1 ~ 999,999)" + to_string(INT(j["cyclic_time"])));
			}
		}
		break;
		case 15: //on_change_bool_index
		{
			regex pattern_on_change_bool_index("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["on_change_bool_index"])), pattern_on_change_bool_index)) {
				errorDetails.push_back("invalid on-change bool index (range: 0 ~ 999,999)" + to_string(INT(j["on_change_bool_index"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Create_Operation";
		jsonResponse["data"]["message"] = "create operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcua_umap_operation_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Create_Operation";
			jsonResponse["data"]["message"] = "create operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Create_Operation";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Update_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "server_key", "nameSpace_typeString_enable", "nameSpace_typeString_value", "nameSpace_typeNum", "nodeId_typeString_enable", "nodeId_typeString_value", "nodeId_typeNum", "nodeId_noOfAddresses", "data_type", "max_no_of_trials", "operation_type","operation_mode", "on_write_new_value","cyclic_time","on_change_bool_index" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 14 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "2")) { // the cyclic_time is not required if operation_mode is 0 or 2
			continue;
		}
		if (i == 15 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "1")) { // the on_change_bool_index is not required if operation_mode is 0 or 1
			continue;
		}
		if (i == 3 && to_string(INT(j["nameSpace_typeString_enable"])) == "0") { // the nameSpace_typeString_value is not required if nameSpace_typeString_enable is false
			continue;
		}
		if (i == 4 && to_string(INT(j["nameSpace_typeString_enable"])) == "1") { // the nameSpace_typeNum is not required if nameSpace_typeString_enable is true
			continue;
		}

		if (i == 6 && to_string(INT(j["nodeId_typeString_enable"])) == "0") { // the nodeId_typeString_value is not required if nodeId_typeString_enable is false
			continue;
		}
		if ((i == 7 || i == 8) && to_string(INT(j["nodeId_typeString_enable"])) == "1") { // the nodeId_typeNum and nodeId_noOfAddresses are not required if nodeId_typeString_enable is true
			continue;
		}

		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (opcua_umap_operation_config_metadata.find(j["id"]) == opcua_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_key
			if (opcua_umap_server_config_metadata.find(j["server_key"]) == opcua_umap_server_config_metadata.end()) {
				errorDetails.push_back("server key not exists:" + j["server_key"].get<std::string>());
			}
			break;
		case 2: //nameSpace_typeString_enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["nameSpace_typeString_enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (name Space type String) enable value (true - false)" + to_string(INT(j["nameSpace_typeString_enable"])));
			}
		}
		break;
		case 3: //nameSpace_typeString_value
		{
			regex pattern_nameSpace_typeString_value("^.{1,40}$");
			if (!regex_match(j["nameSpace_typeString_value"].get<std::string>(), pattern_nameSpace_typeString_value)) {
				errorDetails.push_back("invalid name Space type String value (min 1 char - max 40 char)" + j["nameSpace_typeString_value"].get<std::string>());
			}
		}
		break;
		case 4: //nameSpace_typeNum
		{
			regex pattern_nameSpace_typeNum("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["nameSpace_typeNum"])), pattern_nameSpace_typeNum)) {
				errorDetails.push_back("invalid name Space type Num (range: 0 ~ 999,999)" + to_string(INT(j["nameSpace_typeNum"])));
			}
		}
		break;

		case 5: //nodeId_typeString_enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["nodeId_typeString_enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (node Id type String) enable value (true - false)" + to_string(INT(j["nodeId_typeString_enable"])));
			}
		}
		break;
		case 6: //nodeId_typeString_value
		{
			regex pattern_nodeId_typeString_value("^.{1,40}$");
			if (!regex_match(j["nodeId_typeString_value"].get<std::string>(), pattern_nodeId_typeString_value)) {
				errorDetails.push_back("invalid node Id type String value (min 1 char - max 40 char)" + j["nodeId_typeString_value"].get<std::string>());
			}
		}
		break;
		case 7: //nodeId_typeNum
		{
			regex pattern_nodeId_typeNum("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["nodeId_typeNum"])), pattern_nodeId_typeNum)) {
				errorDetails.push_back("invalid node Id type Num (range: 0 ~ 999,999)" + to_string(INT(j["nodeId_typeNum"])));
			}
		}
		break;
		case 8: //nodeId_noOfAddresses
		{
			regex pattern_nodeId_noOfAddresses("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["nodeId_noOfAddresses"])), pattern_nodeId_noOfAddresses)) {
				errorDetails.push_back("invalid node Id no Of Addresses of type Num (range: 1 ~ 999,999)" + to_string(INT(j["nodeId_noOfAddresses"])));
			}
		}
		break;
		case 9: //data_type
		{
			regex pattern_data_type("^(1|2|3|4|5|6|7)$");
			if (!regex_match(to_string(INT(j["data_type"])), pattern_data_type)) {
				errorDetails.push_back("invalid Data Type Index Value (1~7) ('BYTE':1,'INT':2,'DINT':3,'LONGLONG':4,'REAL':5,'BOOL':6,'STRING':7)" + to_string(INT(j["data_type"])));
			}
		}
		case 10: //max_no_of_trials
		{
			regex pattern_max_no_of_trials("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["max_no_of_trials"])), pattern_max_no_of_trials)) {
				errorDetails.push_back("invalid max no of trials value (range: 1 ~ 999,999)" + to_string(INT(j["max_no_of_trials"])));
			}
		}
		break;
		case 11: //operation_type
		{
			regex pattern_operation_type("^(0|1)$");
			if (!regex_match(to_string(INT(j["operation_type"])), pattern_operation_type)) {
				errorDetails.push_back("invalid operation type value (0 - 1)" + to_string(INT(j["operation_type"])));
			}
		}
		break;
		case 12: //operation_mode
		{
			regex pattern_operation_mode("^(0|1|2)$");
			if (!regex_match(to_string(INT(j["operation_mode"])), pattern_operation_mode)) {
				errorDetails.push_back("invalid operation mode value (0 - 1 - 2)" + to_string(INT(j["operation_mode"])));
			}
		}
		break;
		case 13: //on_write_new_value
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["on_write_new_value"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (on write new value) enable value (true - false)" + to_string(INT(j["on_write_new_value"])));
			}
		}
		break;
		case 14: //cyclic_time
		{
			regex pattern_cyclic_time("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["cyclic_time"])), pattern_cyclic_time)) {
				errorDetails.push_back("invalid cyclic time (range: 1 ~ 999,999)" + to_string(INT(j["cyclic_time"])));
			}
		}
		break;
		case 15: //on_change_bool_index
		{
			regex pattern_on_change_bool_index("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["on_change_bool_index"])), pattern_on_change_bool_index)) {
				errorDetails.push_back("invalid on-change bool index (range: 0 ~ 999,999)" + to_string(INT(j["on_change_bool_index"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Update_Operation";
		jsonResponse["data"]["message"] = "update operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcua_umap_operation_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Update_Operation";
			jsonResponse["data"]["message"] = "update operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Update_Operation";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Delete_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcua_umap_operation_config_metadata.find(j["id"]) == opcua_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Delete_Operation";
		jsonResponse["data"]["message"] = "delete operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcua_umap_operation_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Delete_Operation";
			jsonResponse["data"]["message"] = "delete operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Delete_Operation";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Get_Single_Operation_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcua_umap_operation_config_metadata.find(j["id"]) == opcua_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Get_Single_Operation_Config";
		jsonResponse["data"]["message"] = "getting operation config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = opcua_umap_operation_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Get_Single_Operation_Config";
			jsonResponse["data"]["message"] = "getting operation config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Get_Single_Operation_Config";
		jsonResponse["data"]["message"] = "getting operation config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Get_All_Operation_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = opcua_umap_operation_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the operations map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Get_All_Operation_Configs";
		jsonResponse["data"]["message"] = "getting all operation configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUA_Get_All_Operation_Configs";
	jsonResponse["data"]["message"] = "getting all operation configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_OPCUA_Delete_All_Operation_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = opcua_umap_operation_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the operations map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Delete_All_Operation_Configs";
		jsonResponse["data"]["message"] = "delete all operation configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUA_Delete_All_Operation_Configs";
	jsonResponse["data"]["message"] = "delete all operation configs done";
	return jsonResponse;
}
json HANDLE_OPCUA_Get_Diagnostics(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = opcua_getDiagTillEnd();
	if (result.empty()) {
		errorDetails.push_back("error access the diag shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Get_Diagnostics";
		jsonResponse["data"]["message"] = "getting diagnostics data fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUA_Get_Diagnostics";
	jsonResponse["data"]["message"] = "getting diagnostics data done";
	jsonResponse["data"]["diagnostics"] = result;
	return jsonResponse;
}
json HANDLE_OPCUA_Create_Operartion_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "operation_key", "index","byte_offset", "bit_offset","tag_key" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (opcua_umap_operation_datamapping_config_metadata.find(j["id"]) != opcua_umap_operation_datamapping_config_metadata.end()) {
				errorDetails.push_back("operation data mapping id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation data mapping id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // operation_key
			if (opcua_umap_operation_config_metadata.find(j["operation_key"]) == opcua_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation key not exists:" + j["operation_key"].get<std::string>());
			}
			break;
		case 2: //index
		{
			regex pattern_index("^([0-9]|[1-9][0-9]{1,4})$");
			if (!regex_match(to_string(INT(j["index"])), pattern_index)) {
				errorDetails.push_back("invalid index (range: 0 ~ 99,999)" + to_string(INT(j["index"])));
			}
		}
		break;
		case 3: //byte_offset
		{
			regex pattern_byte_offset("^(0|[1-9][0-9]{0,2}|1000)$");
			if (!regex_match(to_string(INT(j["byte_offset"])), pattern_byte_offset)) {
				errorDetails.push_back("invalid byte offset (range: 0 ~ 1,000)" + to_string(INT(j["byte_offset"])));
			}
		}
		break;
		case 4: //bit_offset
		{
			regex pattern_bit_offset("^[0-7]$");
			if (!regex_match(to_string(INT(j["bit_offset"])), pattern_bit_offset)) {
				errorDetails.push_back("invalid bit offset (range: 0 ~ 7)" + to_string(INT(j["bit_offset"])));
			}
		}
		break;
		case 5: // tag_key
			//use getDataTypeForKey function to check
			if (getDataTypeForKey(j["tag_key"].get<std::string>()) == TagDataType::UNKNOWN_TYPE) {
				errorDetails.push_back("invalid tag key (ex. must start with BO-BY-WO-...etc and then four numbers)" + j["tag_key"].get<std::string>());
			}
			break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Create_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "create operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcua_umap_operation_data_mapping_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Create_Operartion_Data_Mapping";
			jsonResponse["data"]["message"] = "create operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Create_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Update_Operartion_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "operation_key", "index","byte_offset", "bit_offset","tag_key" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (opcua_umap_operation_datamapping_config_metadata.find(j["id"]) == opcua_umap_operation_datamapping_config_metadata.end()) {
				errorDetails.push_back("operation data mapping id not exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation data mapping id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // operation_key
			if (opcua_umap_operation_config_metadata.find(j["operation_key"]) == opcua_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation key not exists:" + j["operation_key"].get<std::string>());
			}
			break;
		case 2: //index
		{
			regex pattern_index("^([0-9]|[1-9][0-9]{1,4})$");
			if (!regex_match(to_string(INT(j["index"])), pattern_index)) {
				errorDetails.push_back("invalid index (range: 0 ~ 99,999)" + to_string(INT(j["index"])));
			}
		}
		break;
		case 3: //byte_offset
		{
			regex pattern_byte_offset("^(0|[1-9][0-9]{0,2}|1000)$");
			if (!regex_match(to_string(INT(j["byte_offset"])), pattern_byte_offset)) {
				errorDetails.push_back("invalid byte offset (range: 0 ~ 1,000)" + to_string(INT(j["byte_offset"])));
			}
		}
		break;
		case 4: //bit_offset
		{
			regex pattern_bit_offset("^[0-7]$");
			if (!regex_match(to_string(INT(j["bit_offset"])), pattern_bit_offset)) {
				errorDetails.push_back("invalid bit offset (range: 0 ~ 7)" + to_string(INT(j["bit_offset"])));
			}
		}
		break;
		case 5: // tag_key
			//use getDataTypeForKey function to check
			if (getDataTypeForKey(j["tag_key"].get<std::string>()) == TagDataType::UNKNOWN_TYPE) {
				errorDetails.push_back("invalid tag key (ex. must start with BO-BY-WO-...etc and then four numbers)" + j["tag_key"].get<std::string>());
			}
			break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Update_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "update operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcua_umap_operation_data_mapping_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Update_Operartion_Data_Mapping";
			jsonResponse["data"]["message"] = "update operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Update_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Delete_Operation_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcua_umap_operation_datamapping_config_metadata.find(j["id"]) == opcua_umap_operation_datamapping_config_metadata.end()) {
			errorDetails.push_back("operation data mapping id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Delete_Operation_Data_Mapping";
		jsonResponse["data"]["message"] = "delete operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcua_umap_operation_data_mapping_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Delete_Operation_Data_Mapping";
			jsonResponse["data"]["message"] = "delete operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Delete_Operation_Data_Mapping";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Get_Single_Operation_Data_Mapping_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcua_umap_operation_datamapping_config_metadata.find(j["id"]) == opcua_umap_operation_datamapping_config_metadata.end()) {
			errorDetails.push_back("operation data mapping id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Get_Single_Operation_Data_Mapping_Config";
		jsonResponse["data"]["message"] = "getting operation data mapping config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = opcua_umap_operation_data_mapping_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Get_Single_Operation_Data_Mapping_Config";
			jsonResponse["data"]["message"] = "getting operation data mapping config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Get_Single_Operation_Data_Mapping_Config";
		jsonResponse["data"]["message"] = "getting operation data mapping config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Get_All_Operation_Data_Mapping_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = opcua_umap_operation_data_mapping_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the operations data mapping map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Get_All_Operation_Data_Mapping_Configs";
		jsonResponse["data"]["message"] = "getting all operation data mapping configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUA_Get_All_Operation_Data_Mapping_Configs";
	jsonResponse["data"]["message"] = "getting all operation data mapping configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_OPCUA_Delete_All_Operation_Data_Mapping_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = opcua_umap_operation_data_mapping_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the operations data mapping map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Delete_All_Operation_Data_Mapping_Configs";
		jsonResponse["data"]["message"] = "delete all operation data mapping configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUA_Delete_All_Operation_Data_Mapping_Configs";
	jsonResponse["data"]["message"] = "delete all operation data mapping configs done";
	return jsonResponse;
}
json HANDLE_OPCUA_Save_All_Configs(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "path" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // path
		{
			regex pattern_path("^.{1,255}$");
			if (!regex_match(j["path"].get<std::string>(), pattern_path)) {
				errorDetails.push_back("invalid path (min 1 char - max 255 char)" + j["path"].get<std::string>());
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Save_All_Configs";
		jsonResponse["data"]["message"] = "saving all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcua_save_all_configs(j);
		if (result != 0) {
			errorDetails.push_back("coudn't create or overwrite to the file");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Save_All_Configs";
			jsonResponse["data"]["message"] = "saving all configs fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Save_All_Configs";
		jsonResponse["data"]["message"] = "saving all configs done";
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Load_All_Configs(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "path" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // path
		{
			regex pattern_path("^.{1,255}$");
			if (!regex_match(j["path"].get<std::string>(), pattern_path)) {
				errorDetails.push_back("invalid path (min 1 char - max 255 char)" + j["path"].get<std::string>());
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Load_All_Configs";
		jsonResponse["data"]["message"] = "loading all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcua_load_all_configs(j);
		if (result != 0) {
			errorDetails.push_back("coudn't open the file");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Load_All_Configs";
			jsonResponse["data"]["message"] = "loading all configs fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Load_All_Configs";
		jsonResponse["data"]["message"] = "loading all configs done";
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Get_All_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = opcua_umaps_configs_get_all_metadata();
	if (result.empty()) {
		errorDetails.push_back("error access the configs");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Get_All_Configs";
		jsonResponse["data"]["message"] = "getting all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUA_Get_All_Configs";
	jsonResponse["data"]["message"] = "getting all configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_OPCUA_Stop_Process(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = opcua_stop_process();
	if (result != 0) {
		errorDetails.push_back("error sending process signal");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Stop_Process";
		jsonResponse["data"]["message"] = "stop process fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUA_Stop_Process";
	jsonResponse["data"]["message"] = "stop process done";
	return jsonResponse;
}
json HANDLE_OPCUA_Get_Child_Status(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	string result = opcua_get_child_process_status();
	if (result == "") {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Get_Child_Status";
		jsonResponse["data"]["message"] = "getting child status fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUA_Get_Child_Status";
	jsonResponse["data"]["message"] = "getting child status done";
	jsonResponse["data"]["status"] = result;
	return jsonResponse;
}
json HANDLE_OPCUA_Process_Update(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","value" };

	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 1 && opcua_umap_operation_config_metadata[j["id"]]["operation_type"] == 0) { // if it's read operation don't check the value field
			continue;
		}
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // id
			if (opcua_umap_operation_config_metadata.find(j["id"]) == opcua_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
				break;
			}
			break;
		case 1: // value
		{
			int data_type = opcua_umap_operation_config_metadata[j["id"]]["data_type"];
			switch (data_type)
			{

			case 1://byte
			{
				regex pattern_sint_value("^(-?(12[0-7]|1[01][0-9]|[1-9]?[0-9]))$");
				if (!regex_match(to_string(INT(j["value"])), pattern_sint_value)) {
					errorDetails.push_back("invalid value for Byte data type (-128 to 127)" + to_string(INT(j["value"])));
				}
			}
			break;
			case 2: //int
			{
				regex pattern_int_value("^(-?(3276[0-7]|327[0-5][0-9]|32[0-6][0-9]{2}|[1-9]?[0-9]{1,3}))$");
				if (!regex_match(to_string(INT(j["value"])), pattern_int_value)) {
					errorDetails.push_back("invalid value for INT data type (-32,768 to 32,767)" + to_string(INT(j["value"])));
				}
			}
			break;
			case 3://dint
			{
				regex pattern_dint_value("^(-?(214748364[0-7]|21474836[0-3][0-9]|2147483[0-5][0-9]{2}|214748[0-2][0-9]{3}|21474[0-7][0-9]{4}|2147[0-3][0-9]{5}|214[0-6][0-9]{6}|21[0-3][0-9]{7}|2[01][0-9]{8}|[1-9][0-9]{0,8}))$");
				if (!regex_match(to_string(INT(j["value"])), pattern_dint_value)) {
					errorDetails.push_back("invalid value for DINT data type (-2,147,483,648 to 2,147,483,647)" + to_string(INT(j["value"])));
				}
			}
			break;
			case 4://longlong
			{
				regex pattern_long_value("^-?[0-9]+$");
				if (!regex_match(to_string(INT(j["value"])), pattern_long_value)) {
					errorDetails.push_back("invalid value for LONG data type (-2^63 to 2^63-1)" + to_string(INT(j["value"])));
				}
			}
			break;
			case 5://real
			{
				regex pattern_real_value("^-?([0-9]+(\.[0-9]+)?([eE][-+]?[0-9]+)?)$");
				if (!regex_match(to_string(FLOAT(j["value"])), pattern_real_value)) {
					errorDetails.push_back("invalid value for REAL data type (IEEE 754 floating point)" + to_string(INT(j["value"])));
				}
			}
			break;
			case 6://bool
			{
				regex pattern_boolean_value("^(0|1)$");
				if (!regex_match(to_string(INT(j["value"])), pattern_boolean_value)) {
					errorDetails.push_back("invalid value for Bool data type (0 - 1)" + to_string(INT(j["value"])));
				}
			}
			break;
			case 7://string
			{
				regex pattern_string_value("^.{1,50}$");
				if (!regex_match(j["value"].get<std::string>(), pattern_string_value)) {
					errorDetails.push_back("invalid value for STRING data type (1 char to 50 char)" + to_string(INT(j["value"])));
				}
			}
			break;
			default:
				break;
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Process_Update";
		jsonResponse["data"]["message"] = "process update value fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else if (opcua_umap_operation_config_metadata[j["id"]]["operation_type"] == 0) {
		// read
		string result = opcua_umap_operation_read_value(j);
		if (result == "") {
			errorDetails.push_back("error reading the operation value");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Process_Update";
			jsonResponse["data"]["message"] = "process update value fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Process_Update";
		jsonResponse["data"]["message"] = "process update value done";
		jsonResponse["data"]["value"] = result;
		return jsonResponse;

	}
	else {
		// write
		int result = opcua_umap_operation_write_value(j);
		if (result != 0) {
			errorDetails.push_back("error writing the operation value");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Process_Update";
			jsonResponse["data"]["message"] = "process update value fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Process_Update";
		jsonResponse["data"]["message"] = "process update value done";
		return jsonResponse;
	}
}
json HANDLE_OPCUA_Process_Execute(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcua_umap_operation_config_metadata.find(j["id"]) == opcua_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Process_Execute";
		jsonResponse["data"]["message"] = "process execute order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcua_operation_execute_order(j);
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("operation id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Process_Execute";
			jsonResponse["data"]["message"] = "process execute order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Process_Execute";
		jsonResponse["data"]["message"] = "process execute order done";
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Server_Connect(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcua_umap_server_config_metadata.find(j["id"]) == opcua_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Server_Connect";
		jsonResponse["data"]["message"] = "connection server order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcua_server_connection_order(j);
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("server id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Server_Connect";
			jsonResponse["data"]["message"] = "connection server order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Server_Connect";
		jsonResponse["data"]["message"] = "connection server order done";
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Server_Disconnect(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcua_umap_server_config_metadata.find(j["id"]) == opcua_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Server_Disconnect";
		jsonResponse["data"]["message"] = "disconnection server order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcua_server_disconnection_order(j);
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("server id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Server_Disconnect";
			jsonResponse["data"]["message"] = "disconnection server order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Server_Disconnect";
		jsonResponse["data"]["message"] = "disconnection server order done";
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Server_Reconnect(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "enable" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcua_umap_server_config_metadata.find(j["id"]) == opcua_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}

		switch (i)
		{
		case 0: // id
			if (opcua_umap_server_config_metadata.find(j["id"]) == opcua_umap_server_config_metadata.end()) {
				errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
			}
			break;
		case 1: //enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid enable value (true - false)" + to_string(INT(j["enable"])));
			}
		}
		break;
		break;

		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Server_Reconnect";
		jsonResponse["data"]["message"] = "auto reconnect tag order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result;
		if (INT(j["enable"])) {
			result = opcua_server_reconnect_enable_order(j);
		}
		else {
			result = opcua_server_reconnect_disable_order(j);
		}
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("server id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUA_Server_Reconnect";
			jsonResponse["data"]["message"] = "auto reconnect server order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUA_Server_Reconnect";
		jsonResponse["data"]["message"] = "auto reconnect server order done";
	}
	return jsonResponse;
}
json HANDLE_OPCUA_Get_Connection_Statuses(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = opcua_get_servers_connection_status();
	if (result.empty()) {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Get_Connection_Statuses";
		jsonResponse["data"]["message"] = "getting connection statuses fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUA_Get_Connection_Statuses";
	jsonResponse["data"]["message"] = "getting connection statuses done";
	jsonResponse["data"]["statuses"] = result;
	return jsonResponse;
}
json HANDLE_OPCUA_Get_Operation_Count(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = opcua_get_operations_execute_count();
	if (result.empty()) {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Get_Operation_Count";
		jsonResponse["data"]["message"] = "getting operations execution count fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUA_Get_Operation_Count";
	jsonResponse["data"]["message"] = "getting operations execution count done";
	jsonResponse["data"]["statuses"] = result;
	return jsonResponse;
}
json HANDLE_OPCUA_Apply_Data(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = opcua_apply_action();
	if (result != 0) {
		if (result == -1) {
			errorDetails.push_back("child process is terminated");
		}
		else {
			errorDetails.push_back("error storing data in the shared memory");
		}
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUA_Apply_Data";
		jsonResponse["data"]["message"] = "apply data fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUA_Apply_Data";
	jsonResponse["data"]["message"] = "apply data done";
	jsonResponse["data"]["data"] = result;
	return jsonResponse;
}

//TCPC
json HANDLE_TCPC_Create_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","server_name", "ip", "port", "mandatory", "auto_reconnect"};
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (tcpc_umap_server_config_metadata.find(j["id"]) != tcpc_umap_server_config_metadata.end()) {
				errorDetails.push_back("server id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid server id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_name
			if (isUnique(tcpc_umap_server_config_metadata, "server_name", j["server_name"].get<std::string>())) {
				errorDetails.push_back("server name already exists : " + j["server_name"].get<std::string>());
			}
			else {
				regex pattern_server_name("^.{1,40}$");
				if (!regex_match(j["server_name"].get<std::string>(), pattern_server_name)) {
					errorDetails.push_back("invalid server name (min 1 char - max 40 char)" + j["server_name"].get<std::string>());
				}
			}
			break;
		case 2: //ip
		{
			regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
			if (!regex_match(j["ip"].get<std::string>(), pattern_ip)) {
				errorDetails.push_back("invalid ip (xxx.xxx.xxx.xxx)" + j["ip"].get<std::string>());
			}
		}
		break;
		case 3: //port
		{
			regex pattern_port("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["port"])), pattern_port)) {
				errorDetails.push_back("invalid cpu port (range: 0 ~ 999,999)" + to_string(INT(j["port"])));
			}
		}
		break;
		case 4: //mandatory
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["mandatory"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid mandatory value (true - false)" + to_string(INT(j["mandatory"])));
			}
		}
		break;
		case 5: //auto_reconnect
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["auto_reconnect"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid auto reconnect value (true - false)" + to_string(INT(j["auto_reconnect"])));
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Create_Server";
		jsonResponse["data"]["message"] = "create server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = tcpc_umap_server_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Create_Server";
			jsonResponse["data"]["message"] = "create server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Create_Server";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_TCPC_Update_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","server_name", "ip", "port", "mandatory", "auto_reconnect"};
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (tcpc_umap_server_config_metadata.find(j["id"]) == tcpc_umap_server_config_metadata.end()) {
				errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid server id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_name
			if (isUnique_update(tcpc_umap_server_config_metadata, "server_name", j["server_name"].get<std::string>(), j["id"].get<std::string>())) {
				errorDetails.push_back("server name already exists : " + j["server_name"].get<std::string>());
			}
			else {
				regex pattern_server_name("^.{1,40}$");
				if (!regex_match(j["server_name"].get<std::string>(), pattern_server_name)) {
					errorDetails.push_back("invalid server name (min 1 char - max 40 char)" + j["server_name"].get<std::string>());
				}
			}
			break;
		case 2: //ip
		{
			regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
			if (!regex_match(j["ip"].get<std::string>(), pattern_ip)) {
				errorDetails.push_back("invalid ip (xxx.xxx.xxx.xxx)" + j["ip"].get<std::string>());
			}
		}
		break;
		case 3: //port
		{
			regex pattern_port("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["port"])), pattern_port)) {
				errorDetails.push_back("invalid cpu port (range: 0 ~ 999,999)" + to_string(INT(j["port"])));
			}
		}
		break;
		case 4: //mandatory
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["mandatory"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid mandatory value (true - false)" + to_string(INT(j["mandatory"])));
			}
		}
		break;
		case 5: //auto_reconnect
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["auto_reconnect"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid auto reconnect value (true - false)" + to_string(INT(j["auto_reconnect"])));
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Update_Server";
		jsonResponse["data"]["message"] = "update server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = tcpc_umap_server_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Update_Server";
			jsonResponse["data"]["message"] = "update server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Update_Server";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_TCPC_Delete_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (tcpc_umap_server_config_metadata.find(j["id"]) == tcpc_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Delete_Server";
		jsonResponse["data"]["message"] = "delete server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = tcpc_umap_server_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Delete_Server";
			jsonResponse["data"]["message"] = "delete server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Delete_Server";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_TCPC_Get_Single_Server_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (tcpc_umap_server_config_metadata.find(j["id"]) == tcpc_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Get_Single_Server_Config";
		jsonResponse["data"]["message"] = "getting server config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = tcpc_umap_server_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Get_Single_Server_Config";
			jsonResponse["data"]["message"] = "getting server config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Get_Single_Server_Config";
		jsonResponse["data"]["message"] = "getting server config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_TCPC_Get_All_Server_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = tcpc_umap_server_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the servers map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Get_All_Server_Configs";
		jsonResponse["data"]["message"] = "getting all server configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_TCPC_Get_All_Server_Configs";
	jsonResponse["data"]["message"] = "getting all server configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_TCPC_Delete_All_Server_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = tcpc_umap_server_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the servers map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Delete_All_Server_Configs";
		jsonResponse["data"]["message"] = "delete all server configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_TCPC_Delete_All_Server_Configs";
	jsonResponse["data"]["message"] = "delete all server configs done";
	return jsonResponse;
}
json HANDLE_TCPC_Create_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "server_key", "data_size", "read_timeout_ms", "no_of_data", "operation_type","operation_mode", "on_write_new_value","cyclic_time","on_change_bool_index" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 8 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "2")) { // the cyclic_time is not required if operation_mode is 0 or 2
			continue;
		}
		if (i == 9 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "1")) { // the on_change_bool_index is not required if operation_mode is 0 or 1
			continue;
		}
		if (i == 3 && to_string(INT(j["operation_type"])) == "1" ) { // the read_timeout_ms is not required if operation_type is 1(write)
			continue;
		}

		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (tcpc_umap_operation_config_metadata.find(j["id"]) != tcpc_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_key
			if (tcpc_umap_server_config_metadata.find(j["server_key"]) == tcpc_umap_server_config_metadata.end()) {
				errorDetails.push_back("server key not exists:" + j["server_key"].get<std::string>());
			}
			break;
		case 2: //data_size
		{
			regex pattern_data_size("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["data_size"])), pattern_data_size)) {
				errorDetails.push_back("invalid data size (byte) (range: 1 ~ 999,999)" + to_string(INT(j["data_size"])));
			}
		}
		break;
		case 3: //read_timeout_ms
		{
			regex pattern_read_timeout_ms("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["read_timeout_ms"])), pattern_read_timeout_ms)) {
				errorDetails.push_back("invalid read timeout (ms) (range: 0 ~ 999,999)" + to_string(INT(j["read_timeout_ms"])));
			}
		}
		break;
		case 4: //no_of_data
		{
			regex pattern_no_of_data("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["no_of_data"])), pattern_no_of_data)) {
				errorDetails.push_back("invalid No of Values (range: 1 ~ 999,999)" + to_string(INT(j["no_of_data"])));
			}
		}
		break;
		case 5: //operation_type
		{
			regex pattern_operation_type("^(0|1)$");
			if (!regex_match(to_string(INT(j["operation_type"])), pattern_operation_type)) {
				errorDetails.push_back("invalid operation type value (0 - 1)" + to_string(INT(j["operation_type"])));
			}
		}
		break;
		case 6: //operation_mode
		{
			regex pattern_operation_mode("^(0|1|2)$");
			if (!regex_match(to_string(INT(j["operation_mode"])), pattern_operation_mode)) {
				errorDetails.push_back("invalid operation mode value (0 - 1 - 2)" + to_string(INT(j["operation_mode"])));
			}
		}
		break;
		case 7: //on_write_new_value
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["on_write_new_value"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (on write new value) enable value (true - false)" + to_string(INT(j["on_write_new_value"])));
			}
		}
		break;
		case 8: //cyclic_time
		{
			regex pattern_cyclic_time("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["cyclic_time"])), pattern_cyclic_time)) {
				errorDetails.push_back("invalid cyclic time (range: 1 ~ 999,999)" + to_string(INT(j["cyclic_time"])));
			}
		}
		break;
		case 9: //on_change_bool_index
		{
			regex pattern_on_change_bool_index("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["on_change_bool_index"])), pattern_on_change_bool_index)) {
				errorDetails.push_back("invalid on-change bool index (range: 0 ~ 999,999)" + to_string(INT(j["on_change_bool_index"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Create_Operation";
		jsonResponse["data"]["message"] = "create operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = tcpc_umap_operation_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Create_Operation";
			jsonResponse["data"]["message"] = "create operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Create_Operation";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_TCPC_Update_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "server_key", "data_size", "read_timeout_ms", "no_of_data", "operation_type","operation_mode", "on_write_new_value","cyclic_time","on_change_bool_index" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 8 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "2")) { // the cyclic_time is not required if operation_mode is 0 or 2
			continue;
		}
		if (i == 9 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "1")) { // the on_change_bool_index is not required if operation_mode is 0 or 1
			continue;
		}
		if (i == 3 && to_string(INT(j["operation_type"])) == "1") { // the read_timeout_ms is not required if operation_type is 1(write)
			continue;
		}

		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (tcpc_umap_operation_config_metadata.find(j["id"]) == tcpc_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_key
			if (tcpc_umap_server_config_metadata.find(j["server_key"]) == tcpc_umap_server_config_metadata.end()) {
				errorDetails.push_back("server key not exists:" + j["server_key"].get<std::string>());
			}
			break;
		case 2: //data_size
		{
			regex pattern_data_size("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["data_size"])), pattern_data_size)) {
				errorDetails.push_back("invalid data size (byte) (range: 1 ~ 999,999)" + to_string(INT(j["data_size"])));
			}
		}
		break;
		case 3: //read_timeout_ms
		{
			regex pattern_read_timeout_ms("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["read_timeout_ms"])), pattern_read_timeout_ms)) {
				errorDetails.push_back("invalid read timeout (ms) (range: 0 ~ 999,999)" + to_string(INT(j["read_timeout_ms"])));
			}
		}
		break;
		case 4: //no_of_data
		{
			regex pattern_no_of_data("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["no_of_data"])), pattern_no_of_data)) {
				errorDetails.push_back("invalid No of Values (range: 1 ~ 999,999)" + to_string(INT(j["no_of_data"])));
			}
		}
		break;
		case 5: //operation_type
		{
			regex pattern_operation_type("^(0|1)$");
			if (!regex_match(to_string(INT(j["operation_type"])), pattern_operation_type)) {
				errorDetails.push_back("invalid operation type value (0 - 1)" + to_string(INT(j["operation_type"])));
			}
		}
		break;
		case 6: //operation_mode
		{
			regex pattern_operation_mode("^(0|1|2)$");
			if (!regex_match(to_string(INT(j["operation_mode"])), pattern_operation_mode)) {
				errorDetails.push_back("invalid operation mode value (0 - 1 - 2)" + to_string(INT(j["operation_mode"])));
			}
		}
		break;
		case 7: //on_write_new_value
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["on_write_new_value"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (on write new value) enable value (true - false)" + to_string(INT(j["on_write_new_value"])));
			}
		}
		break;
		case 8: //cyclic_time
		{
			regex pattern_cyclic_time("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["cyclic_time"])), pattern_cyclic_time)) {
				errorDetails.push_back("invalid cyclic time (range: 1 ~ 999,999)" + to_string(INT(j["cyclic_time"])));
			}
		}
		break;
		case 9: //on_change_bool_index
		{
			regex pattern_on_change_bool_index("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["on_change_bool_index"])), pattern_on_change_bool_index)) {
				errorDetails.push_back("invalid on-change bool index (range: 0 ~ 999,999)" + to_string(INT(j["on_change_bool_index"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Update_Operation";
		jsonResponse["data"]["message"] = "update operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = tcpc_umap_operation_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Update_Operation";
			jsonResponse["data"]["message"] = "update operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Update_Operation";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_TCPC_Delete_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (tcpc_umap_operation_config_metadata.find(j["id"]) == tcpc_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Delete_Operation";
		jsonResponse["data"]["message"] = "delete operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = tcpc_umap_operation_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Delete_Operation";
			jsonResponse["data"]["message"] = "delete operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Delete_Operation";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_TCPC_Get_Single_Operation_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (tcpc_umap_operation_config_metadata.find(j["id"]) == tcpc_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Get_Single_Operation_Config";
		jsonResponse["data"]["message"] = "getting operation config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = tcpc_umap_operation_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Get_Single_Operation_Config";
			jsonResponse["data"]["message"] = "getting operation config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Get_Single_Operation_Config";
		jsonResponse["data"]["message"] = "getting operation config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_TCPC_Get_All_Operation_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = tcpc_umap_operation_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the operations map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Get_All_Operation_Configs";
		jsonResponse["data"]["message"] = "getting all operation configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_TCPC_Get_All_Operation_Configs";
	jsonResponse["data"]["message"] = "getting all operation configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_TCPC_Delete_All_Operation_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = tcpc_umap_operation_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the operations map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Delete_All_Operation_Configs";
		jsonResponse["data"]["message"] = "delete all operation configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_TCPC_Delete_All_Operation_Configs";
	jsonResponse["data"]["message"] = "delete all operation configs done";
	return jsonResponse;
}
json HANDLE_TCPC_Get_Diagnostics(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = tcpc_getDiagTillEnd();
	if (result.empty()) {
		errorDetails.push_back("error access the diag shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Get_Diagnostics";
		jsonResponse["data"]["message"] = "getting diagnostics data fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_TCPC_Get_Diagnostics";
	jsonResponse["data"]["message"] = "getting diagnostics data done";
	jsonResponse["data"]["diagnostics"] = result;
	return jsonResponse;
}
json HANDLE_TCPC_Create_Operartion_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "operation_key", "index","byte_offset", "bit_offset","tag_key" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (tcpc_umap_operation_datamapping_config_metadata.find(j["id"]) != tcpc_umap_operation_datamapping_config_metadata.end()) {
				errorDetails.push_back("operation data mapping id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation data mapping id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // operation_key
			if (tcpc_umap_operation_config_metadata.find(j["operation_key"]) == tcpc_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation key not exists:" + j["operation_key"].get<std::string>());
			}
			break;
		case 2: //index
		{
			regex pattern_index("^([0-9]|[1-9][0-9]{1,4})$");
			if (!regex_match(to_string(INT(j["index"])), pattern_index)) {
				errorDetails.push_back("invalid index (range: 0 ~ 99,999)" + to_string(INT(j["index"])));
			}
		}
		break;
		case 3: //byte_offset
		{
			regex pattern_byte_offset("^(0|[1-9][0-9]{0,2}|1000)$");
			if (!regex_match(to_string(INT(j["byte_offset"])), pattern_byte_offset)) {
				errorDetails.push_back("invalid byte offset (range: 0 ~ 1,000)" + to_string(INT(j["byte_offset"])));
			}
		}
		break;
		case 4: //bit_offset
		{
			regex pattern_bit_offset("^[0-7]$");
			if (!regex_match(to_string(INT(j["bit_offset"])), pattern_bit_offset)) {
				errorDetails.push_back("invalid bit offset (range: 0 ~ 7)" + to_string(INT(j["bit_offset"])));
			}
		}
		break;
		case 5: // tag_key
			//use getDataTypeForKey function to check
			if (getDataTypeForKey(j["tag_key"].get<std::string>()) == TagDataType::UNKNOWN_TYPE) {
				errorDetails.push_back("invalid tag key (ex. must start with BO-BY-WO-...etc and then four numbers)" + j["tag_key"].get<std::string>());
			}
			break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Create_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "create operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = tcpc_umap_operation_data_mapping_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Create_Operartion_Data_Mapping";
			jsonResponse["data"]["message"] = "create operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Create_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_TCPC_Update_Operartion_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "operation_key", "index","byte_offset", "bit_offset","tag_key" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (tcpc_umap_operation_datamapping_config_metadata.find(j["id"]) == tcpc_umap_operation_datamapping_config_metadata.end()) {
				errorDetails.push_back("operation data mapping id not exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation data mapping id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // operation_key
			if (tcpc_umap_operation_config_metadata.find(j["operation_key"]) == tcpc_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation key not exists:" + j["operation_key"].get<std::string>());
			}
			break;
		case 2: //index
		{
			regex pattern_index("^([0-9]|[1-9][0-9]{1,4})$");
			if (!regex_match(to_string(INT(j["index"])), pattern_index)) {
				errorDetails.push_back("invalid index (range: 0 ~ 99,999)" + to_string(INT(j["index"])));
			}
		}
		break;
		case 3: //byte_offset
		{
			regex pattern_byte_offset("^(0|[1-9][0-9]{0,2}|1000)$");
			if (!regex_match(to_string(INT(j["byte_offset"])), pattern_byte_offset)) {
				errorDetails.push_back("invalid byte offset (range: 0 ~ 1,000)" + to_string(INT(j["byte_offset"])));
			}
		}
		break;
		case 4: //bit_offset
		{
			regex pattern_bit_offset("^[0-7]$");
			if (!regex_match(to_string(INT(j["bit_offset"])), pattern_bit_offset)) {
				errorDetails.push_back("invalid bit offset (range: 0 ~ 7)" + to_string(INT(j["bit_offset"])));
			}
		}
		break;
		case 5: // tag_key
			//use getDataTypeForKey function to check
			if (getDataTypeForKey(j["tag_key"].get<std::string>()) == TagDataType::UNKNOWN_TYPE) {
				errorDetails.push_back("invalid tag key (ex. must start with BO-BY-WO-...etc and then four numbers)" + j["tag_key"].get<std::string>());
			}
			break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Update_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "update operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = tcpc_umap_operation_data_mapping_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Update_Operartion_Data_Mapping";
			jsonResponse["data"]["message"] = "update operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Update_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_TCPC_Delete_Operation_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (tcpc_umap_operation_datamapping_config_metadata.find(j["id"]) == tcpc_umap_operation_datamapping_config_metadata.end()) {
			errorDetails.push_back("operation data mapping id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Delete_Operation_Data_Mapping";
		jsonResponse["data"]["message"] = "delete operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = tcpc_umap_operation_data_mapping_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Delete_Operation_Data_Mapping";
			jsonResponse["data"]["message"] = "delete operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Delete_Operation_Data_Mapping";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_TCPC_Get_Single_Operation_Data_Mapping_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (tcpc_umap_operation_datamapping_config_metadata.find(j["id"]) == tcpc_umap_operation_datamapping_config_metadata.end()) {
			errorDetails.push_back("operation data mapping id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Get_Single_Operation_Data_Mapping_Config";
		jsonResponse["data"]["message"] = "getting operation data mapping config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = tcpc_umap_operation_data_mapping_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Get_Single_Operation_Data_Mapping_Config";
			jsonResponse["data"]["message"] = "getting operation data mapping config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Get_Single_Operation_Data_Mapping_Config";
		jsonResponse["data"]["message"] = "getting operation data mapping config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_TCPC_Get_All_Operation_Data_Mapping_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = tcpc_umap_operation_data_mapping_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the operations data mapping map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Get_All_Operation_Data_Mapping_Configs";
		jsonResponse["data"]["message"] = "getting all operation data mapping configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_TCPC_Get_All_Operation_Data_Mapping_Configs";
	jsonResponse["data"]["message"] = "getting all operation data mapping configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_TCPC_Delete_All_Operation_Data_Mapping_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = tcpc_umap_operation_data_mapping_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the operations data mapping map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Delete_All_Operation_Data_Mapping_Configs";
		jsonResponse["data"]["message"] = "delete all operation data mapping configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_TCPC_Delete_All_Operation_Data_Mapping_Configs";
	jsonResponse["data"]["message"] = "delete all operation data mapping configs done";
	return jsonResponse;
}
json HANDLE_TCPC_Save_All_Configs(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "path" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // path
		{
			regex pattern_path("^.{1,255}$");
			if (!regex_match(j["path"].get<std::string>(), pattern_path)) {
				errorDetails.push_back("invalid path (min 1 char - max 255 char)" + j["path"].get<std::string>());
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Save_All_Configs";
		jsonResponse["data"]["message"] = "saving all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = tcpc_save_all_configs(j);
		if (result != 0) {
			errorDetails.push_back("coudn't create or overwrite to the file");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Save_All_Configs";
			jsonResponse["data"]["message"] = "saving all configs fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Save_All_Configs";
		jsonResponse["data"]["message"] = "saving all configs done";
	}
	return jsonResponse;
}
json HANDLE_TCPC_Load_All_Configs(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "path" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // path
		{
			regex pattern_path("^.{1,255}$");
			if (!regex_match(j["path"].get<std::string>(), pattern_path)) {
				errorDetails.push_back("invalid path (min 1 char - max 255 char)" + j["path"].get<std::string>());
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Load_All_Configs";
		jsonResponse["data"]["message"] = "loading all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = tcpc_load_all_configs(j);
		if (result != 0) {
			errorDetails.push_back("coudn't open the file");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Load_All_Configs";
			jsonResponse["data"]["message"] = "loading all configs fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Load_All_Configs";
		jsonResponse["data"]["message"] = "loading all configs done";
	}
	return jsonResponse;
}
json HANDLE_TCPC_Get_All_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = tcpc_umaps_configs_get_all_metadata();
	if (result.empty()) {
		errorDetails.push_back("error access the configs");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Get_All_Configs";
		jsonResponse["data"]["message"] = "getting all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_TCPC_Get_All_Configs";
	jsonResponse["data"]["message"] = "getting all configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_TCPC_Stop_Process(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = tcpc_stop_process();
	if (result != 0) {
		errorDetails.push_back("error sending process signal");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Stop_Process";
		jsonResponse["data"]["message"] = "stop process fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_TCPC_Stop_Process";
	jsonResponse["data"]["message"] = "stop process done";
	return jsonResponse;
}
json HANDLE_TCPC_Get_Child_Status(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	string result = tcpc_get_child_process_status();
	if (result == "") {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Get_Child_Status";
		jsonResponse["data"]["message"] = "getting child status fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_TCPC_Get_Child_Status";
	jsonResponse["data"]["message"] = "getting child status done";
	jsonResponse["data"]["status"] = result;
	return jsonResponse;
}
json HANDLE_TCPC_Process_Update(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","value" };

	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 1 && tcpc_umap_operation_config_metadata[j["id"]]["operation_type"] == 0) { // if it's read operation don't check the value field
			continue;
		}
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // id
			if (tcpc_umap_operation_config_metadata.find(j["id"]) == tcpc_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
				break;
			}
			break;
		case 1: // value (string)
		{
			regex pattern_string_value("^.{1,50}$");
			if (!regex_match(j["value"].get<std::string>(), pattern_string_value)) {
				errorDetails.push_back("invalid value for STRING data type (1 char to 50 char)" + to_string(INT(j["value"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Process_Update";
		jsonResponse["data"]["message"] = "process update value fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else if (tcpc_umap_operation_config_metadata[j["id"]]["operation_type"] == 0) {
		// read
		string result = tcpc_umap_operation_read_value(j);
		if (result == "") {
			errorDetails.push_back("error reading the operation value");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Process_Update";
			jsonResponse["data"]["message"] = "process update value fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Process_Update";
		jsonResponse["data"]["message"] = "process update value done";
		jsonResponse["data"]["value"] = result;
		return jsonResponse;

	}
	else {
		// write
		int result = tcpc_umap_operation_write_value(j);
		if (result != 0) {
			errorDetails.push_back("error writing the operation value");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Process_Update";
			jsonResponse["data"]["message"] = "process update value fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Process_Update";
		jsonResponse["data"]["message"] = "process update value done";
		return jsonResponse;
	}
}
json HANDLE_TCPC_Process_Execute(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (tcpc_umap_operation_config_metadata.find(j["id"]) == tcpc_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Process_Execute";
		jsonResponse["data"]["message"] = "process execute order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = tcpc_operation_execute_order(j);
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("operation id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Process_Execute";
			jsonResponse["data"]["message"] = "process execute order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Process_Execute";
		jsonResponse["data"]["message"] = "process execute order done";
	}
	return jsonResponse;
}
json HANDLE_TCPC_Server_Connect(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (tcpc_umap_server_config_metadata.find(j["id"]) == tcpc_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Server_Connect";
		jsonResponse["data"]["message"] = "connection server order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = tcpc_server_connection_order(j);
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("server id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Server_Connect";
			jsonResponse["data"]["message"] = "connection server order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Server_Connect";
		jsonResponse["data"]["message"] = "connection server order done";
	}
	return jsonResponse;
}
json HANDLE_TCPC_Server_Disconnect(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (tcpc_umap_server_config_metadata.find(j["id"]) == tcpc_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Server_Disconnect";
		jsonResponse["data"]["message"] = "disconnection server order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = tcpc_server_disconnection_order(j);
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("server id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Server_Disconnect";
			jsonResponse["data"]["message"] = "disconnection server order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Server_Disconnect";
		jsonResponse["data"]["message"] = "disconnection server order done";
	}
	return jsonResponse;
}
json HANDLE_TCPC_Server_Reconnect(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "enable" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (tcpc_umap_server_config_metadata.find(j["id"]) == tcpc_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}

		switch (i)
		{
		case 0: // id
			if (tcpc_umap_server_config_metadata.find(j["id"]) == tcpc_umap_server_config_metadata.end()) {
				errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
			}
			break;
		case 1: //enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid enable value (true - false)" + to_string(INT(j["enable"])));
			}
		}
		break;
		break;

		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Server_Reconnect";
		jsonResponse["data"]["message"] = "auto reconnect tag order fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result;
		if (INT(j["enable"])) {
			result = tcpc_server_reconnect_enable_order(j);
		}
		else {
			result = tcpc_server_reconnect_disable_order(j);
		}
		if (result != 0) {
			if (result == -1) {
				errorDetails.push_back("server id: " + j["id"].get<std::string>() + " not sync with the child process");
			}
			else {
				errorDetails.push_back("error access the shared memory");
			}
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_TCPC_Server_Reconnect";
			jsonResponse["data"]["message"] = "auto reconnect server order fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_TCPC_Server_Reconnect";
		jsonResponse["data"]["message"] = "auto reconnect server order done";
	}
	return jsonResponse;
}
json HANDLE_TCPC_Get_Connection_Statuses(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = tcpc_get_servers_connection_status();
	if (result.empty()) {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Get_Connection_Statuses";
		jsonResponse["data"]["message"] = "getting connection statuses fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_TCPC_Get_Connection_Statuses";
	jsonResponse["data"]["message"] = "getting connection statuses done";
	jsonResponse["data"]["statuses"] = result;
	return jsonResponse;
}
json HANDLE_TCPC_Get_Operation_Count(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = tcpc_get_operations_execute_count();
	if (result.empty()) {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Get_Operation_Count";
		jsonResponse["data"]["message"] = "getting operations execution count fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_TCPC_Get_Operation_Count";
	jsonResponse["data"]["message"] = "getting operations execution count done";
	jsonResponse["data"]["statuses"] = result;
	return jsonResponse;
}
json HANDLE_TCPC_Apply_Data(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = tcpc_apply_action();
	if (result != 0) {
		if (result == -1) {
			errorDetails.push_back("child process is terminated");
		}
		else {
			errorDetails.push_back("error storing data in the shared memory");
		}
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_TCPC_Apply_Data";
		jsonResponse["data"]["message"] = "apply data fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_TCPC_Apply_Data";
	jsonResponse["data"]["message"] = "apply data done";
	jsonResponse["data"]["data"] = result;
	return jsonResponse;
}

//MBTCPS
json HANDLE_MBTCPS_Create_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","server_name", "ip", "port", "indication_timeout_sec", "indication_timeout_usec","no_of_connection", "start_address_bits", "start_address_input_bits", "start_address_registers", "start_address_input_registers", "no_of_bits", "no_of_input_bits","no_of_registers","no_of_input_registers", "mandatory" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (mbtcps_umap_server_config_metadata.find(j["id"]) != mbtcps_umap_server_config_metadata.end()) {
				errorDetails.push_back("server id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid server id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_name
			if (isUnique(mbtcps_umap_server_config_metadata, "server_name", j["server_name"].get<std::string>())) {
				errorDetails.push_back("server name already exists : " + j["server_name"].get<std::string>());
			}
			else {
				regex pattern_server_name("^.{1,40}$");
				if (!regex_match(j["server_name"].get<std::string>(), pattern_server_name)) {
					errorDetails.push_back("invalid server name (min 1 char - max 40 char)" + j["server_name"].get<std::string>());
				}
			}
			break;
		case 2: //ip
		{
			regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
			if (!regex_match(j["ip"].get<std::string>(), pattern_ip)) {
				errorDetails.push_back("invalid ip (xxx.xxx.xxx.xxx)" + j["ip"].get<std::string>());
			}
		}
		break;
		case 3: //port
		{
			regex pattern_port("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["port"])), pattern_port)) {
				errorDetails.push_back("invalid cpu port (range: 0 ~ 999,999)" + to_string(INT(j["port"])));
			}
		}
		break;
		case 4: //indication_timeout_sec
		{
			regex pattern_indication_timeout_sec("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["indication_timeout_sec"])), pattern_indication_timeout_sec)) {
				errorDetails.push_back("invalid indication timeout sec (range: 0 ~ 999,999)" + to_string(INT(j["indication_timeout_sec"])));
			}
		}
		break;
		case 5: //indication_timeout_usec
		{
			regex pattern_indication_timeout_usec("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["indication_timeout_usec"])), pattern_indication_timeout_usec)) {
				errorDetails.push_back("invalid indication timeout usec (range: 0 ~ 999,999)" + to_string(INT(j["indication_timeout_usec"])));
			}
		}
		break;
		case 6: //no_of_connection
		{
			regex pattern_no_of_connection("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["no_of_connection"])), pattern_no_of_connection)) {
				errorDetails.push_back("invalid no of connection (range: 1 ~ 999,999)" + to_string(INT(j["no_of_connection"])));
			}
		}
		break;
		case 7: //start_address_bits
		{
			regex pattern_start_address_bits("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["start_address_bits"])), pattern_start_address_bits)) {
				errorDetails.push_back("invalid start address bits (range: 0 ~ 999,999)" + to_string(INT(j["start_address_bits"])));
			}
		}
		break;
		case 8: //start_address_input_bits
		{
			regex pattern_start_address_input_bits("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["start_address_input_bits"])), pattern_start_address_input_bits)) {
				errorDetails.push_back("invalid start address input bits (range: 0 ~ 999,999)" + to_string(INT(j["start_address_input_bits"])));
			}
		}
		break;
		case 9: //start_address_registers
		{
			regex pattern_start_address_registers("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["start_address_registers"])), pattern_start_address_registers)) {
				errorDetails.push_back("invalid start address registers (range: 0 ~ 999,999)" + to_string(INT(j["start_address_registers"])));
			}
		}
		break;
		case 10: //start_address_input_registers
		{
			regex pattern_start_address_input_registers("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["start_address_input_registers"])), pattern_start_address_input_registers)) {
				errorDetails.push_back("invalid start address input registers (range: 0 ~ 999,999)" + to_string(INT(j["start_address_input_registers"])));
			}
		}
		break;
		case 11: //no_of_bits
		{
			regex pattern_no_of_bits("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["no_of_bits"])), pattern_no_of_bits)) {
				errorDetails.push_back("invalid no of bits (range: 0 ~ 999,999)" + to_string(INT(j["no_of_bits"])));
			}
		}
		break;
		case 12: //no_of_input_bits
		{
			regex pattern_no_of_input_bits("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["no_of_input_bits"])), pattern_no_of_input_bits)) {
				errorDetails.push_back("invalid no of input bits (range: 0 ~ 999,999)" + to_string(INT(j["no_of_input_bits"])));
			}
		}
		break;
		case 13: //no_of_registers
		{
			regex pattern_no_of_registers("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["no_of_registers"])), pattern_no_of_registers)) {
				errorDetails.push_back("invalid no of registers (range: 0 ~ 999,999)" + to_string(INT(j["no_of_registers"])));
			}
		}
		break;
		case 14: //no_of_input_registers
		{
			regex pattern_no_of_input_registers("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["no_of_input_registers"])), pattern_no_of_input_registers)) {
				errorDetails.push_back("invalid no of input registers (range: 0 ~ 999,999)" + to_string(INT(j["no_of_input_registers"])));
			}
		}
		break;
		case 15: //mandatory
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["mandatory"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid mandatory value (true - false)" + to_string(INT(j["mandatory"])));
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Create_Server";
		jsonResponse["data"]["message"] = "create server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcps_umap_server_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPS_Create_Server";
			jsonResponse["data"]["message"] = "create server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPS_Create_Server";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPS_Update_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","server_name", "ip", "port", "indication_timeout_sec", "indication_timeout_usec","no_of_connection", "start_address_bits", "start_address_input_bits", "start_address_registers", "start_address_input_registers", "no_of_bits", "no_of_input_bits","no_of_registers","no_of_input_registers", "mandatory" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (mbtcps_umap_server_config_metadata.find(j["id"]) == mbtcps_umap_server_config_metadata.end()) {
				errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid server id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_name
			if (isUnique_update(mbtcps_umap_server_config_metadata, "server_name", j["server_name"].get<std::string>(), j["id"].get<std::string>())) {
				errorDetails.push_back("server name already exists : " + j["server_name"].get<std::string>());
			}
			else {
				regex pattern_server_name("^.{1,40}$");
				if (!regex_match(j["server_name"].get<std::string>(), pattern_server_name)) {
					errorDetails.push_back("invalid server name (min 1 char - max 40 char)" + j["server_name"].get<std::string>());
				}
			}
			break;
		case 2: //ip
		{
			regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
			if (!regex_match(j["ip"].get<std::string>(), pattern_ip)) {
				errorDetails.push_back("invalid ip (xxx.xxx.xxx.xxx)" + j["ip"].get<std::string>());
			}
		}
		break;
		case 3: //port
		{
			regex pattern_port("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["port"])), pattern_port)) {
				errorDetails.push_back("invalid cpu port (range: 0 ~ 999,999)" + to_string(INT(j["port"])));
			}
		}
		break;
		case 4: //indication_timeout_sec
		{
			regex pattern_indication_timeout_sec("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["indication_timeout_sec"])), pattern_indication_timeout_sec)) {
				errorDetails.push_back("invalid indication timeout sec (range: 0 ~ 999,999)" + to_string(INT(j["indication_timeout_sec"])));
			}
		}
		break;
		case 5: //indication_timeout_usec
		{
			regex pattern_indication_timeout_usec("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["indication_timeout_usec"])), pattern_indication_timeout_usec)) {
				errorDetails.push_back("invalid indication timeout usec (range: 0 ~ 999,999)" + to_string(INT(j["indication_timeout_usec"])));
			}
		}
		break;
		case 6: //no_of_connection
		{
			regex pattern_no_of_connection("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["no_of_connection"])), pattern_no_of_connection)) {
				errorDetails.push_back("invalid no of connection (range: 1 ~ 999,999)" + to_string(INT(j["no_of_connection"])));
			}
		}
		break;
		case 7: //start_address_bits
		{
			regex pattern_start_address_bits("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["start_address_bits"])), pattern_start_address_bits)) {
				errorDetails.push_back("invalid start address bits (range: 0 ~ 999,999)" + to_string(INT(j["start_address_bits"])));
			}
		}
		break;
		case 8: //start_address_input_bits
		{
			regex pattern_start_address_input_bits("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["start_address_input_bits"])), pattern_start_address_input_bits)) {
				errorDetails.push_back("invalid start address input bits (range: 0 ~ 999,999)" + to_string(INT(j["start_address_input_bits"])));
			}
		}
		break;
		case 9: //start_address_registers
		{
			regex pattern_start_address_registers("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["start_address_registers"])), pattern_start_address_registers)) {
				errorDetails.push_back("invalid start address registers (range: 0 ~ 999,999)" + to_string(INT(j["start_address_registers"])));
			}
		}
		break;
		case 10: //start_address_input_registers
		{
			regex pattern_start_address_input_registers("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["start_address_input_registers"])), pattern_start_address_input_registers)) {
				errorDetails.push_back("invalid start address input registers (range: 0 ~ 999,999)" + to_string(INT(j["start_address_input_registers"])));
			}
		}
		break;
		case 11: //no_of_bits
		{
			regex pattern_no_of_bits("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["no_of_bits"])), pattern_no_of_bits)) {
				errorDetails.push_back("invalid no of bits (range: 0 ~ 999,999)" + to_string(INT(j["no_of_bits"])));
			}
		}
		break;
		case 12: //no_of_input_bits
		{
			regex pattern_no_of_input_bits("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["no_of_input_bits"])), pattern_no_of_input_bits)) {
				errorDetails.push_back("invalid no of input bits (range: 0 ~ 999,999)" + to_string(INT(j["no_of_input_bits"])));
			}
		}
		break;
		case 13: //no_of_registers
		{
			regex pattern_no_of_registers("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["no_of_registers"])), pattern_no_of_registers)) {
				errorDetails.push_back("invalid no of registers (range: 0 ~ 999,999)" + to_string(INT(j["no_of_registers"])));
			}
		}
		break;
		case 14: //no_of_input_registers
		{
			regex pattern_no_of_input_registers("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["no_of_input_registers"])), pattern_no_of_input_registers)) {
				errorDetails.push_back("invalid no of input registers (range: 0 ~ 999,999)" + to_string(INT(j["no_of_input_registers"])));
			}
		}
		break;
		case 15: //mandatory
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["mandatory"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid mandatory value (true - false)" + to_string(INT(j["mandatory"])));
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Update_Server";
		jsonResponse["data"]["message"] = "update server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcps_umap_server_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPS_Update_Server";
			jsonResponse["data"]["message"] = "update server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPS_Update_Server";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPS_Delete_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (mbtcps_umap_server_config_metadata.find(j["id"]) == mbtcps_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Delete_Server";
		jsonResponse["data"]["message"] = "delete server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcps_umap_server_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPS_Delete_Server";
			jsonResponse["data"]["message"] = "delete server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPS_Delete_Server";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPS_Get_Single_Server_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (mbtcps_umap_server_config_metadata.find(j["id"]) == mbtcps_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Get_Single_Server_Config";
		jsonResponse["data"]["message"] = "getting server config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = mbtcps_umap_server_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPS_Get_Single_Server_Config";
			jsonResponse["data"]["message"] = "getting server config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPS_Get_Single_Server_Config";
		jsonResponse["data"]["message"] = "getting server config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_MBTCPS_Get_All_Server_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = mbtcps_umap_server_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the servers map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Get_All_Server_Configs";
		jsonResponse["data"]["message"] = "getting all server configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPS_Get_All_Server_Configs";
	jsonResponse["data"]["message"] = "getting all server configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_MBTCPS_Delete_All_Server_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = mbtcps_umap_server_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the servers map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Delete_All_Server_Configs";
		jsonResponse["data"]["message"] = "delete all server configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPS_Delete_All_Server_Configs";
	jsonResponse["data"]["message"] = "delete all server configs done";
	return jsonResponse;
}
json HANDLE_MBTCPS_Create_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "server_key", "start_address", "data_type", "no_of_addresses", "operation_type"};
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		//if (i == 8 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "2")) { // the cyclic_time is not required if operation_mode is 0 or 2
		//	continue;
		//}
		//if (i == 9 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "1")) { // the on_change_bool_index is not required if operation_mode is 0 or 1
		//	continue;
		//}

		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (mbtcps_umap_operation_config_metadata.find(j["id"]) != mbtcps_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_key
			if (mbtcps_umap_server_config_metadata.find(j["server_key"]) == mbtcps_umap_server_config_metadata.end()) {
				errorDetails.push_back("server key not exists:" + j["server_key"].get<std::string>());
			}
			break;
		case 2: //start_address
		{
			regex pattern_start_address("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["start_address"])), pattern_start_address)) {
				errorDetails.push_back("invalid Start Address (range: 0 ~ 999,999)" + to_string(INT(j["start_address"])));
			}
		}
		break;
		case 3: //data_type
		{
			regex pattern_data_type("^(0|1|2|3)$");
			if (!regex_match(to_string(INT(j["data_type"])), pattern_data_type)) {
				errorDetails.push_back("invalid Data Type Index Value (0~3) ('BITS':0,'REGISTERS':1,'INPUT_BITS':2,'INPUT_REGISTERS':3 )" + to_string(INT(j["data_type"])));
			}
		}
		break;
		case 4: //no_of_addresses
		{
			regex pattern_no_of_addresses("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["no_of_addresses"])), pattern_no_of_addresses)) {
				errorDetails.push_back("invalid No of Values (range: 1 ~ 999,999)" + to_string(INT(j["no_of_addresses"])));
			}
		}
		break;
		case 5: //operation_type
		{
			regex pattern_operation_type("^(0|1)$");
			if (!regex_match(to_string(INT(j["operation_type"])), pattern_operation_type)) {
				errorDetails.push_back("invalid operation type value (0 - 1)" + to_string(INT(j["operation_type"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Create_Operation";
		jsonResponse["data"]["message"] = "create operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcps_umap_operation_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPS_Create_Operation";
			jsonResponse["data"]["message"] = "create operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPS_Create_Operation";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPS_Update_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "server_key", "start_address", "data_type", "no_of_addresses", "operation_type" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		//if (i == 8 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "2")) { // the cyclic_time is not required if operation_mode is 0 or 2
		//	continue;
		//}
		//if (i == 9 && (to_string(INT(j["operation_mode"])) == "0" || to_string(INT(j["operation_mode"])) == "1")) { // the on_change_bool_index is not required if operation_mode is 0 or 1
		//	continue;
		//}

		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (mbtcps_umap_operation_config_metadata.find(j["id"]) == mbtcps_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_key
			if (mbtcps_umap_server_config_metadata.find(j["server_key"]) == mbtcps_umap_server_config_metadata.end()) {
				errorDetails.push_back("server key not exists:" + j["server_key"].get<std::string>());
			}
			break;
		case 2: //start_address
		{
			regex pattern_start_address("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["start_address"])), pattern_start_address)) {
				errorDetails.push_back("invalid Start Address (range: 0 ~ 999,999)" + to_string(INT(j["start_address"])));
			}
		}
		break;
		case 3: //data_type
		{
			regex pattern_data_type("^(0|1|2|3)$");
			if (!regex_match(to_string(INT(j["data_type"])), pattern_data_type)) {
				errorDetails.push_back("invalid Data Type Index Value (0~3) ('BITS':0,'REGISTERS':1,'INPUT_BITS':2,'INPUT_REGISTERS':3 )" + to_string(INT(j["data_type"])));
			}
		}
		break;
		case 4: //no_of_addresses
		{
			regex pattern_no_of_addresses("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["no_of_addresses"])), pattern_no_of_addresses)) {
				errorDetails.push_back("invalid No of Values (range: 1 ~ 999,999)" + to_string(INT(j["no_of_addresses"])));
			}
		}
		break;
		case 5: //operation_type
		{
			regex pattern_operation_type("^(0|1)$");
			if (!regex_match(to_string(INT(j["operation_type"])), pattern_operation_type)) {
				errorDetails.push_back("invalid operation type value (0 - 1)" + to_string(INT(j["operation_type"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Update_Operation";
		jsonResponse["data"]["message"] = "update operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcps_umap_operation_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPS_Update_Operation";
			jsonResponse["data"]["message"] = "update operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPS_Update_Operation";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPS_Delete_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (mbtcps_umap_operation_config_metadata.find(j["id"]) == mbtcps_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Delete_Operation";
		jsonResponse["data"]["message"] = "delete operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcps_umap_operation_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPS_Delete_Operation";
			jsonResponse["data"]["message"] = "delete operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPS_Delete_Operation";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPS_Get_Single_Operation_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (mbtcps_umap_operation_config_metadata.find(j["id"]) == mbtcps_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Get_Single_Operation_Config";
		jsonResponse["data"]["message"] = "getting operation config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = mbtcps_umap_operation_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPS_Get_Single_Operation_Config";
			jsonResponse["data"]["message"] = "getting operation config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPS_Get_Single_Operation_Config";
		jsonResponse["data"]["message"] = "getting operation config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_MBTCPS_Get_All_Operation_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = mbtcps_umap_operation_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the operations map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Get_All_Operation_Configs";
		jsonResponse["data"]["message"] = "getting all operation configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPS_Get_All_Operation_Configs";
	jsonResponse["data"]["message"] = "getting all operation configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_MBTCPS_Delete_All_Operation_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = mbtcps_umap_operation_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the operations map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Delete_All_Operation_Configs";
		jsonResponse["data"]["message"] = "delete all operation configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPS_Delete_All_Operation_Configs";
	jsonResponse["data"]["message"] = "delete all operation configs done";
	return jsonResponse;
}
json HANDLE_MBTCPS_Get_Diagnostics(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = mbtcps_getDiagTillEnd();
	if (result.empty()) {
		errorDetails.push_back("error access the diag shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Get_Diagnostics";
		jsonResponse["data"]["message"] = "getting diagnostics data fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPS_Get_Diagnostics";
	jsonResponse["data"]["message"] = "getting diagnostics data done";
	jsonResponse["data"]["diagnostics"] = result;
	return jsonResponse;
}
json HANDLE_MBTCPS_Create_Operartion_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "operation_key", "index","byte_offset", "bit_offset","tag_key" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (mbtcps_umap_operation_datamapping_config_metadata.find(j["id"]) != mbtcps_umap_operation_datamapping_config_metadata.end()) {
				errorDetails.push_back("operation data mapping id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation data mapping id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // operation_key
			if (mbtcps_umap_operation_config_metadata.find(j["operation_key"]) == mbtcps_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation key not exists:" + j["operation_key"].get<std::string>());
			}
			break;
		case 2: //index
		{
			regex pattern_index("^([0-9]|[1-9][0-9]{1,4})$");
			if (!regex_match(to_string(INT(j["index"])), pattern_index)) {
				errorDetails.push_back("invalid index (range: 0 ~ 99,999)" + to_string(INT(j["index"])));
			}
		}
		break;
		case 3: //byte_offset
		{
			regex pattern_byte_offset("^(0|[1-9][0-9]{0,2}|1000)$");
			if (!regex_match(to_string(INT(j["byte_offset"])), pattern_byte_offset)) {
				errorDetails.push_back("invalid byte offset (range: 0 ~ 1,000)" + to_string(INT(j["byte_offset"])));
			}
		}
		break;
		case 4: //bit_offset
		{
			regex pattern_bit_offset("^[0-7]$");
			if (!regex_match(to_string(INT(j["bit_offset"])), pattern_bit_offset)) {
				errorDetails.push_back("invalid bit offset (range: 0 ~ 7)" + to_string(INT(j["bit_offset"])));
			}
		}
		break;
		case 5: // tag_key
			//use getDataTypeForKey function to check
			if (getDataTypeForKey(j["tag_key"].get<std::string>()) == TagDataType::UNKNOWN_TYPE) {
				errorDetails.push_back("invalid tag key (ex. must start with BO-BY-WO-...etc and then four numbers)" + j["tag_key"].get<std::string>());
			}
			break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Create_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "create operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcps_umap_operation_data_mapping_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPS_Create_Operartion_Data_Mapping";
			jsonResponse["data"]["message"] = "create operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPS_Create_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPS_Update_Operartion_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "operation_key", "index","byte_offset", "bit_offset","tag_key" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (mbtcps_umap_operation_datamapping_config_metadata.find(j["id"]) == mbtcps_umap_operation_datamapping_config_metadata.end()) {
				errorDetails.push_back("operation data mapping id not exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation data mapping id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // operation_key
			if (mbtcps_umap_operation_config_metadata.find(j["operation_key"]) == mbtcps_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation key not exists:" + j["operation_key"].get<std::string>());
			}
			break;
		case 2: //index
		{
			regex pattern_index("^([0-9]|[1-9][0-9]{1,4})$");
			if (!regex_match(to_string(INT(j["index"])), pattern_index)) {
				errorDetails.push_back("invalid index (range: 0 ~ 99,999)" + to_string(INT(j["index"])));
			}
		}
		break;
		case 3: //byte_offset
		{
			regex pattern_byte_offset("^(0|[1-9][0-9]{0,2}|1000)$");
			if (!regex_match(to_string(INT(j["byte_offset"])), pattern_byte_offset)) {
				errorDetails.push_back("invalid byte offset (range: 0 ~ 1,000)" + to_string(INT(j["byte_offset"])));
			}
		}
		break;
		case 4: //bit_offset
		{
			regex pattern_bit_offset("^[0-7]$");
			if (!regex_match(to_string(INT(j["bit_offset"])), pattern_bit_offset)) {
				errorDetails.push_back("invalid bit offset (range: 0 ~ 7)" + to_string(INT(j["bit_offset"])));
			}
		}
		break;
		case 5: // tag_key
			//use getDataTypeForKey function to check
			if (getDataTypeForKey(j["tag_key"].get<std::string>()) == TagDataType::UNKNOWN_TYPE) {
				errorDetails.push_back("invalid tag key (ex. must start with BO-BY-WO-...etc and then four numbers)" + j["tag_key"].get<std::string>());
			}
			break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Update_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "update operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcps_umap_operation_data_mapping_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPS_Update_Operartion_Data_Mapping";
			jsonResponse["data"]["message"] = "update operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPS_Update_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPS_Delete_Operation_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (mbtcps_umap_operation_datamapping_config_metadata.find(j["id"]) == mbtcps_umap_operation_datamapping_config_metadata.end()) {
			errorDetails.push_back("operation data mapping id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Delete_Operation_Data_Mapping";
		jsonResponse["data"]["message"] = "delete operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcps_umap_operation_data_mapping_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPS_Delete_Operation_Data_Mapping";
			jsonResponse["data"]["message"] = "delete operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPS_Delete_Operation_Data_Mapping";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPS_Get_Single_Operation_Data_Mapping_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (mbtcps_umap_operation_datamapping_config_metadata.find(j["id"]) == mbtcps_umap_operation_datamapping_config_metadata.end()) {
			errorDetails.push_back("operation data mapping id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Get_Single_Operation_Data_Mapping_Config";
		jsonResponse["data"]["message"] = "getting operation data mapping config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = mbtcps_umap_operation_data_mapping_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPS_Get_Single_Operation_Data_Mapping_Config";
			jsonResponse["data"]["message"] = "getting operation data mapping config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPS_Get_Single_Operation_Data_Mapping_Config";
		jsonResponse["data"]["message"] = "getting operation data mapping config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_MBTCPS_Get_All_Operation_Data_Mapping_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = mbtcps_umap_operation_data_mapping_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the operations data mapping map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Get_All_Operation_Data_Mapping_Configs";
		jsonResponse["data"]["message"] = "getting all operation data mapping configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPS_Get_All_Operation_Data_Mapping_Configs";
	jsonResponse["data"]["message"] = "getting all operation data mapping configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_MBTCPS_Delete_All_Operation_Data_Mapping_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = mbtcps_umap_operation_data_mapping_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the operations data mapping map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Delete_All_Operation_Data_Mapping_Configs";
		jsonResponse["data"]["message"] = "delete all operation data mapping configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPS_Delete_All_Operation_Data_Mapping_Configs";
	jsonResponse["data"]["message"] = "delete all operation data mapping configs done";
	return jsonResponse;
}
json HANDLE_MBTCPS_Save_All_Configs(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "path" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // path
		{
			regex pattern_path("^.{1,255}$");
			if (!regex_match(j["path"].get<std::string>(), pattern_path)) {
				errorDetails.push_back("invalid path (min 1 char - max 255 char)" + j["path"].get<std::string>());
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Save_All_Configs";
		jsonResponse["data"]["message"] = "saving all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcps_save_all_configs(j);
		if (result != 0) {
			errorDetails.push_back("coudn't create or overwrite to the file");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPS_Save_All_Configs";
			jsonResponse["data"]["message"] = "saving all configs fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPS_Save_All_Configs";
		jsonResponse["data"]["message"] = "saving all configs done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPS_Load_All_Configs(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "path" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // path
		{
			regex pattern_path("^.{1,255}$");
			if (!regex_match(j["path"].get<std::string>(), pattern_path)) {
				errorDetails.push_back("invalid path (min 1 char - max 255 char)" + j["path"].get<std::string>());
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Load_All_Configs";
		jsonResponse["data"]["message"] = "loading all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = mbtcps_load_all_configs(j);
		if (result != 0) {
			errorDetails.push_back("coudn't open the file");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPS_Load_All_Configs";
			jsonResponse["data"]["message"] = "loading all configs fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPS_Load_All_Configs";
		jsonResponse["data"]["message"] = "loading all configs done";
	}
	return jsonResponse;
}
json HANDLE_MBTCPS_Get_All_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = mbtcps_umaps_configs_get_all_metadata();
	if (result.empty()) {
		errorDetails.push_back("error access the configs");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Get_All_Configs";
		jsonResponse["data"]["message"] = "getting all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPS_Get_All_Configs";
	jsonResponse["data"]["message"] = "getting all configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_MBTCPS_Stop_Process(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = mbtcps_stop_process();
	if (result != 0) {
		errorDetails.push_back("error sending process signal");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Stop_Process";
		jsonResponse["data"]["message"] = "stop process fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPS_Stop_Process";
	jsonResponse["data"]["message"] = "stop process done";
	return jsonResponse;
}
json HANDLE_MBTCPS_Get_Child_Status(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	string result = mbtcps_get_child_process_status();
	if (result == "") {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Get_Child_Status";
		jsonResponse["data"]["message"] = "getting child status fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPS_Get_Child_Status";
	jsonResponse["data"]["message"] = "getting child status done";
	jsonResponse["data"]["status"] = result;
	return jsonResponse;
}
json HANDLE_MBTCPS_Process_Update(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","value" };

	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 1 && mbtcps_umap_operation_config_metadata[j["id"]]["operation_type"] == 0) { // if it's read operation don't check the value field
			continue;
		}
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // id
			if (mbtcps_umap_operation_config_metadata.find(j["id"]) == mbtcps_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
				break;
			}
			break;
		case 1: // value
		{
			int data_type = mbtcps_umap_operation_config_metadata[j["id"]]["data_type"];
			switch (data_type)
			{
			case 0://bit
			case 2://input bit
			{
				regex pattern_boolean_value("^(0|1)$");
				if (!regex_match(to_string(INT(j["value"])), pattern_boolean_value)) {
					errorDetails.push_back("invalid value for Bool data type (0 - 1)" + to_string(INT(j["value"])));
				}
			}
			break;
			case 1://register
			case 3://input register
			{
				regex pattern_register_value("^(6553[0-5]|655[0-2][0-9]|65[0-4][0-9]{2}|6[0-4][0-9]{3}|[1-5][0-9]{4}|[1-9][0-9]{0,3}|0)$");
				if (!regex_match(to_string(INT(j["value"])), pattern_register_value)) {
					errorDetails.push_back("invalid value for Register data type (0 to 65,535)" + to_string(INT(j["value"])));
				}
			}
			break;
			default:
				break;
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Process_Update";
		jsonResponse["data"]["message"] = "process update value fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else if (mbtcps_umap_operation_config_metadata[j["id"]]["operation_type"] == 0) {
		// read
		string result = mbtcps_umap_operation_read_value(j);
		if (result == "") {
			errorDetails.push_back("error reading the operation value");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPS_Process_Update";
			jsonResponse["data"]["message"] = "process update value fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPS_Process_Update";
		jsonResponse["data"]["message"] = "process update value done";
		jsonResponse["data"]["value"] = result;
		return jsonResponse;

	}
	else {
		// write
		int result = mbtcps_umap_operation_write_value(j);
		if (result != 0) {
			errorDetails.push_back("error writing the operation value");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_MBTCPS_Process_Update";
			jsonResponse["data"]["message"] = "process update value fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_MBTCPS_Process_Update";
		jsonResponse["data"]["message"] = "process update value done";
		return jsonResponse;
	}
}
json HANDLE_MBTCPS_Get_Operation_Count(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = mbtcps_get_operations_execute_count();
	if (result.empty()) {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Get_Operation_Count";
		jsonResponse["data"]["message"] = "getting operations execution count fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPS_Get_Operation_Count";
	jsonResponse["data"]["message"] = "getting operations execution count done";
	jsonResponse["data"]["statuses"] = result;
	return jsonResponse;
}
json HANDLE_MBTCPS_Get_Connection_Statuses(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = mbtcps_get_servers_connection_status();
	if (result.empty()) {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Get_Connection_Statuses";
		jsonResponse["data"]["message"] = "getting connection statuses fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPS_Get_Connection_Statuses";
	jsonResponse["data"]["message"] = "getting connection statuses done";
	jsonResponse["data"]["statuses"] = result;
	return jsonResponse;
}
json HANDLE_MBTCPS_Apply_Data(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = mbtcps_apply_action();
	if (result != 0) {
		if (result == -1) {
			errorDetails.push_back("child process is terminated");
		}
		else {
			errorDetails.push_back("error storing data in the shared memory");
		}
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_MBTCPS_Apply_Data";
		jsonResponse["data"]["message"] = "apply data fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_MBTCPS_Apply_Data";
	jsonResponse["data"]["message"] = "apply data done";
	jsonResponse["data"]["data"] = result;
	return jsonResponse;
}

//OPCUAS
json HANDLE_OPCUAS_Create_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "server_name", "port", "custom_nameSpaces", "mandatory"};
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (opcuas_umap_server_config_metadata.find(j["id"]) != opcuas_umap_server_config_metadata.end()) {
				errorDetails.push_back("server id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid server id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_name
			if (isUnique(opcuas_umap_server_config_metadata, "server_name", j["server_name"].get<std::string>())) {
				errorDetails.push_back("server name already exists : " + j["server_name"].get<std::string>());
			}
			else {
				regex pattern_server_name("^.{1,40}$");
				if (!regex_match(j["server_name"].get<std::string>(), pattern_server_name)) {
					errorDetails.push_back("invalid server name (min 1 char - max 40 char)" + j["server_name"].get<std::string>());
				}
			}
			break;
		case 2: //port
		{
			regex pattern_port("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["port"])), pattern_port)) {
				errorDetails.push_back("invalid cpu port (range: 0 ~ 999,999)" + to_string(INT(j["port"])));
			}
		}
		break;
		case 3: //custom_nameSpaces
		{
			regex pattern_custom_nameSpaces(R"(^\[\s*"[^"\r\n]{1,40}"(?:\s*,\s*"[^"\r\n]{1,40}")*\s*\]$)");
			if (!regex_match(to_string(j["custom_nameSpaces"]), pattern_custom_nameSpaces)) {
				errorDetails.push_back("invalid custom nameSpaces Array of String (min 1 char - max 40 char)" + to_string(INT(j["custom_nameSpaces"])));
			}
		}
		break;
		case 4: //mandatory
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["mandatory"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid mandatory value (true - false)" + to_string(INT(j["mandatory"])));
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Create_Server";
		jsonResponse["data"]["message"] = "create server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcuas_umap_server_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Create_Server";
			jsonResponse["data"]["message"] = "create server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Create_Server";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Update_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "server_name", "port", "custom_nameSpaces", "mandatory" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (opcuas_umap_server_config_metadata.find(j["id"]) == opcuas_umap_server_config_metadata.end()) {
				errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid server id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_name
			if (isUnique_update(opcuas_umap_server_config_metadata, "server_name", j["server_name"].get<std::string>(), j["id"].get<std::string>())) {
				errorDetails.push_back("server name already exists : " + j["server_name"].get<std::string>());
			}
			else {
				regex pattern_server_name("^.{1,40}$");
				if (!regex_match(j["server_name"].get<std::string>(), pattern_server_name)) {
					errorDetails.push_back("invalid server name (min 1 char - max 40 char)" + j["server_name"].get<std::string>());
				}
			}
			break;
		case 2: //port
		{
			regex pattern_port("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["port"])), pattern_port)) {
				errorDetails.push_back("invalid cpu port (range: 0 ~ 999,999)" + to_string(INT(j["port"])));
			}
		}
		break;
		case 3: //custom_nameSpaces
		{
			regex pattern_custom_nameSpaces(R"(^\[\s*"[^"\r\n]{1,40}"(?:\s*,\s*"[^"\r\n]{1,40}")*\s*\]$)");
			if (!regex_match(to_string(j["custom_nameSpaces"]), pattern_custom_nameSpaces)) {
				errorDetails.push_back("invalid custom nameSpaces Array of String (min 1 char - max 40 char)" + to_string(INT(j["custom_nameSpaces"])));
			}
		}
		break;
		case 4: //mandatory
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["mandatory"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid mandatory value (true - false)" + to_string(INT(j["mandatory"])));
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Update_Server";
		jsonResponse["data"]["message"] = "update server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcuas_umap_server_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Update_Server";
			jsonResponse["data"]["message"] = "update server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Update_Server";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Delete_Server(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcuas_umap_server_config_metadata.find(j["id"]) == opcuas_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Delete_Server";
		jsonResponse["data"]["message"] = "delete server fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcuas_umap_server_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Delete_Server";
			jsonResponse["data"]["message"] = "delete server fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Delete_Server";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Get_Single_Server_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcuas_umap_server_config_metadata.find(j["id"]) == opcuas_umap_server_config_metadata.end()) {
			errorDetails.push_back("server id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_Single_Server_Config";
		jsonResponse["data"]["message"] = "getting server config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = opcuas_umap_server_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the servers map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Get_Single_Server_Config";
			jsonResponse["data"]["message"] = "getting server config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_Single_Server_Config";
		jsonResponse["data"]["message"] = "getting server config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Get_All_Server_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = opcuas_umap_server_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the servers map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_All_Server_Configs";
		jsonResponse["data"]["message"] = "getting all server configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUAS_Get_All_Server_Configs";
	jsonResponse["data"]["message"] = "getting all server configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_OPCUAS_Delete_All_Server_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = opcuas_umap_server_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the servers map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Delete_All_Server_Configs";
		jsonResponse["data"]["message"] = "delete all server configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUAS_Delete_All_Server_Configs";
	jsonResponse["data"]["message"] = "delete all server configs done";
	return jsonResponse;
}
json HANDLE_OPCUAS_Create_Node(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "server_key", "display_name", "nameSpace_typeString_enable", "nameSpace_typeString_value", "nameSpace_typeNum", "nodeId_typeString_enable", "nodeId_typeString_value", "nodeId_typeNum", "nodeId_noOfAddresses", "data_type", "access_level_mask" };
	// Loop to check if every value in the node data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 4 && to_string(INT(j["nameSpace_typeString_enable"])) == "0") { // the nameSpace_typeString_value is not required if nameSpace_typeString_enable is false
			continue;
		}
		if (i == 5 && to_string(INT(j["nameSpace_typeString_enable"])) == "1") { // the nameSpace_typeNum is not required if nameSpace_typeString_enable is true
			continue;
		}

		if (i == 7 && to_string(INT(j["nodeId_typeString_enable"])) == "0") { // the nodeId_typeString_value is not required if nodeId_typeString_enable is false
			continue;
		}
		if ((i == 8 || i == 9) && to_string(INT(j["nodeId_typeString_enable"])) == "1") { // the nodeId_typeNum and nodeId_noOfAddresses are not required if nodeId_typeString_enable is true
			continue;
		}
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (opcuas_umap_node_config_metadata.find(j["id"]) != opcuas_umap_node_config_metadata.end()) {
				errorDetails.push_back("node id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid node id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_key
			if (opcuas_umap_server_config_metadata.find(j["server_key"]) == opcuas_umap_server_config_metadata.end()) {
				errorDetails.push_back("server name not exists:" + j["server_key"].get<std::string>());
			}
			break;
		case 2: //display_name
		{
			regex pattern_display_name("^.{1,40}$");
			if (!regex_match(to_string(j["display_name"]), pattern_display_name)) {
				errorDetails.push_back("invalid display_name (min 1 char - max 40 char)" + to_string(INT(j["display_name"])));
			}
		}
		break;
		case 3: //nameSpace_typeString_enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["nameSpace_typeString_enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (name Space type String) enable value (true - false)" + to_string(INT(j["nameSpace_typeString_enable"])));
			}
		}
		break;
		case 4: //nameSpace_typeString_value
		{
			regex pattern_nameSpace_typeString_value("^.{1,40}$");
			if (!regex_match(j["nameSpace_typeString_value"].get<std::string>(), pattern_nameSpace_typeString_value)) {
				errorDetails.push_back("invalid name Space type String value (min 1 char - max 40 char)" + j["nameSpace_typeString_value"].get<std::string>());
			}
		}
		break;
		case 5: //nameSpace_typeNum
		{
			regex pattern_nameSpace_typeNum("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["nameSpace_typeNum"])), pattern_nameSpace_typeNum)) {
				errorDetails.push_back("invalid name Space type Num (range: 0 ~ 999,999)" + to_string(INT(j["nameSpace_typeNum"])));
			}
		}
		break;

		case 6: //nodeId_typeString_enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["nodeId_typeString_enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (node Id type String) enable value (true - false)" + to_string(INT(j["nodeId_typeString_enable"])));
			}
		}
		break;
		case 7: //nodeId_typeString_value
		{
			regex pattern_nodeId_typeString_value("^.{1,40}$");
			if (!regex_match(j["nodeId_typeString_value"].get<std::string>(), pattern_nodeId_typeString_value)) {
				errorDetails.push_back("invalid node Id type String value (min 1 char - max 40 char)" + j["nodeId_typeString_value"].get<std::string>());
			}
		}
		break;
		case 8: //nodeId_typeNum
		{
			regex pattern_nodeId_typeNum("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["nodeId_typeNum"])), pattern_nodeId_typeNum)) {
				errorDetails.push_back("invalid node Id type Num (range: 0 ~ 999,999)" + to_string(INT(j["nodeId_typeNum"])));
			}
		}
		break;
		case 9: //nodeId_noOfAddresses
		{
			regex pattern_nodeId_noOfAddresses("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["nodeId_noOfAddresses"])), pattern_nodeId_noOfAddresses)) {
				errorDetails.push_back("invalid node Id no Of Addresses of type Num (range: 1 ~ 999,999)" + to_string(INT(j["nodeId_noOfAddresses"])));
			}
		}
		break;
		case 10: //data_type
		{
			regex pattern_data_type("^(1|2|3|4|5|6|7)$");
			if (!regex_match(to_string(INT(j["data_type"])), pattern_data_type)) {
				errorDetails.push_back("invalid Data Type Index Value (1~7) ('BYTE':1,'INT':2,'DINT':3,'LONGLONG':4,'REAL':5,'BOOL':6,'STRING':7)" + to_string(INT(j["data_type"])));
			}
		}
		break;
		case 11: //access_level_mask
		{
			regex pattern_access_level_mask("^(0|1|2)$");
			if (!regex_match(to_string(INT(j["access_level_mask"])), pattern_access_level_mask)) {
				errorDetails.push_back("invalid access level mask Index Value (0~2) ('read only':0,'write only':1,'read write':2 )" + to_string(INT(j["access_level_mask"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Create_Node";
		jsonResponse["data"]["message"] = "create node fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcuas_umap_node_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the nodes map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Create_Node";
			jsonResponse["data"]["message"] = "create node fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Create_Node";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Update_Node(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "server_key", "display_name", "nameSpace_typeString_enable", "nameSpace_typeString_value", "nameSpace_typeNum", "nodeId_typeString_enable", "nodeId_typeString_value", "nodeId_typeNum", "nodeId_noOfAddresses", "data_type", "access_level_mask" };
	// Loop to check if every value in the node data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 4 && to_string(INT(j["nameSpace_typeString_enable"])) == "0") { // the nameSpace_typeString_value is not required if nameSpace_typeString_enable is false
			continue;
		}
		if (i == 5 && to_string(INT(j["nameSpace_typeString_enable"])) == "1") { // the nameSpace_typeNum is not required if nameSpace_typeString_enable is true
			continue;
		}

		if (i == 7 && to_string(INT(j["nodeId_typeString_enable"])) == "0") { // the nodeId_typeString_value is not required if nodeId_typeString_enable is false
			continue;
		}
		if ((i == 8 || i == 9) && to_string(INT(j["nodeId_typeString_enable"])) == "1") { // the nodeId_typeNum and nodeId_noOfAddresses are not required if nodeId_typeString_enable is true
			continue;
		}
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (opcuas_umap_node_config_metadata.find(j["id"]) == opcuas_umap_node_config_metadata.end()) {
				errorDetails.push_back("node id not exists:" + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid node id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // server_key
			if (opcuas_umap_server_config_metadata.find(j["server_key"]) == opcuas_umap_server_config_metadata.end()) {
				errorDetails.push_back("server name not exists:" + j["server_key"].get<std::string>());
			}
			break;
		case 2: //display_name
		{
			regex pattern_display_name("^.{1,40}$");
			if (!regex_match(to_string(j["display_name"]), pattern_display_name)) {
				errorDetails.push_back("invalid display_name (min 1 char - max 40 char)" + to_string(INT(j["display_name"])));
			}
		}
		break;
		case 3: //nameSpace_typeString_enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["nameSpace_typeString_enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (name Space type String) enable value (true - false)" + to_string(INT(j["nameSpace_typeString_enable"])));
			}
		}
		break;
		case 4: //nameSpace_typeString_value
		{
			regex pattern_nameSpace_typeString_value("^.{1,40}$");
			if (!regex_match(j["nameSpace_typeString_value"].get<std::string>(), pattern_nameSpace_typeString_value)) {
				errorDetails.push_back("invalid name Space type String value (min 1 char - max 40 char)" + j["nameSpace_typeString_value"].get<std::string>());
			}
		}
		break;
		case 5: //nameSpace_typeNum
		{
			regex pattern_nameSpace_typeNum("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["nameSpace_typeNum"])), pattern_nameSpace_typeNum)) {
				errorDetails.push_back("invalid name Space type Num (range: 0 ~ 999,999)" + to_string(INT(j["nameSpace_typeNum"])));
			}
		}
		break;

		case 6: //nodeId_typeString_enable
		{
			regex pattern_boolean_value("^(0|1)$");
			if (!regex_match(to_string(INT(j["nodeId_typeString_enable"])), pattern_boolean_value)) {
				errorDetails.push_back("invalid (node Id type String) enable value (true - false)" + to_string(INT(j["nodeId_typeString_enable"])));
			}
		}
		break;
		case 7: //nodeId_typeString_value
		{
			regex pattern_nodeId_typeString_value("^.{1,40}$");
			if (!regex_match(j["nodeId_typeString_value"].get<std::string>(), pattern_nodeId_typeString_value)) {
				errorDetails.push_back("invalid node Id type String value (min 1 char - max 40 char)" + j["nodeId_typeString_value"].get<std::string>());
			}
		}
		break;
		case 8: //nodeId_typeNum
		{
			regex pattern_nodeId_typeNum("^([0-9]|[1-9][0-9]{1,5})$");
			if (!regex_match(to_string(INT(j["nodeId_typeNum"])), pattern_nodeId_typeNum)) {
				errorDetails.push_back("invalid node Id type Num (range: 0 ~ 999,999)" + to_string(INT(j["nodeId_typeNum"])));
			}
		}
		break;
		case 9: //nodeId_noOfAddresses
		{
			regex pattern_nodeId_noOfAddresses("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["nodeId_noOfAddresses"])), pattern_nodeId_noOfAddresses)) {
				errorDetails.push_back("invalid node Id no Of Addresses of type Num (range: 1 ~ 999,999)" + to_string(INT(j["nodeId_noOfAddresses"])));
			}
		}
		break;
		case 10: //data_type
		{
			regex pattern_data_type("^(1|2|3|4|5|6|7)$");
			if (!regex_match(to_string(INT(j["data_type"])), pattern_data_type)) {
				errorDetails.push_back("invalid Data Type Index Value (1~7) ('BYTE':1,'INT':2,'DINT':3,'LONGLONG':4,'REAL':5,'BOOL':6,'STRING':7)" + to_string(INT(j["data_type"])));
			}
		}
		break;
		case 11: //access_level_mask
		{
			regex pattern_access_level_mask("^(0|1|2)$");
			if (!regex_match(to_string(INT(j["access_level_mask"])), pattern_access_level_mask)) {
				errorDetails.push_back("invalid access level mask Index Value (0~2) ('read only':0,'write only':1,'read write':2 )" + to_string(INT(j["access_level_mask"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Update_Node";
		jsonResponse["data"]["message"] = "update node fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcuas_umap_node_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the nodes map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Update_Node";
			jsonResponse["data"]["message"] = "update node fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Update_Node";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Delete_Node(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the node data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcuas_umap_node_config_metadata.find(j["id"]) == opcuas_umap_node_config_metadata.end()) {
			errorDetails.push_back("node id not exists:" + j["id"].get<std::string>());
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Delete_Node";
		jsonResponse["data"]["message"] = "delete node fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcuas_umap_node_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the nodes map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Delete_Node";
			jsonResponse["data"]["message"] = "delete node fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Delete_Node";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Get_Single_Node_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the node data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcuas_umap_node_config_metadata.find(j["id"]) == opcuas_umap_node_config_metadata.end()) {
			errorDetails.push_back("node id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_Single_Node_Config";
		jsonResponse["data"]["message"] = "getting node config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = opcuas_umap_node_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the nodes map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Get_Single_Node_Config";
			jsonResponse["data"]["message"] = "getting node config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_Single_Node_Config";
		jsonResponse["data"]["message"] = "getting node config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Get_All_Node_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = opcuas_umap_node_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the nodes map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_All_Node_Configs";
		jsonResponse["data"]["message"] = "getting all node configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUAS_Get_All_Node_Configs";
	jsonResponse["data"]["message"] = "getting all node configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_OPCUAS_Delete_All_Node_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = opcuas_umap_node_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the nodes map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Delete_All_Node_Configs";
		jsonResponse["data"]["message"] = "delete all node configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUAS_Delete_All_Node_Configs";
	jsonResponse["data"]["message"] = "delete all node configs done";
	return jsonResponse;
}
json HANDLE_OPCUAS_Create_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "node_key", "no_of_addresses", "operation_type" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];

		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (opcuas_umap_operation_config_metadata.find(j["id"]) != opcuas_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // node_key
			if (opcuas_umap_node_config_metadata.find(j["node_key"]) == opcuas_umap_node_config_metadata.end()) {
				errorDetails.push_back("node key not exists:" + j["node_key"].get<std::string>());
			}
			break;
		case 2: //no_of_addresses
		{
			regex pattern_no_of_addresses("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["no_of_addresses"])), pattern_no_of_addresses)) {
				errorDetails.push_back("invalid No of Values (range: 1 ~ 999,999)" + to_string(INT(j["no_of_addresses"])));
			}
		}
		break;
		case 3: //operation_type
		{
			regex pattern_operation_type("^(0|1)$");
			if (!regex_match(to_string(INT(j["operation_type"])), pattern_operation_type)) {
				errorDetails.push_back("invalid operation type value (0 - 1)" + to_string(INT(j["operation_type"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Create_Operation";
		jsonResponse["data"]["message"] = "create operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcuas_umap_operation_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Create_Operation";
			jsonResponse["data"]["message"] = "create operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Create_Operation";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Update_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "node_key", "no_of_addresses", "operation_type" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];

		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (opcuas_umap_operation_config_metadata.find(j["id"]) == opcuas_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // node_key
			if (opcuas_umap_node_config_metadata.find(j["node_key"]) == opcuas_umap_node_config_metadata.end()) {
				errorDetails.push_back("node key not exists:" + j["node_key"].get<std::string>());
			}
			break;
		case 2: //no_of_addresses
		{
			regex pattern_no_of_addresses("^([1-9][0-9]{0,5})$");
			if (!regex_match(to_string(INT(j["no_of_addresses"])), pattern_no_of_addresses)) {
				errorDetails.push_back("invalid No of Values (range: 1 ~ 999,999)" + to_string(INT(j["no_of_addresses"])));
			}
		}
		break;
		case 3: //operation_type
		{
			regex pattern_operation_type("^(0|1)$");
			if (!regex_match(to_string(INT(j["operation_type"])), pattern_operation_type)) {
				errorDetails.push_back("invalid operation type value (0 - 1)" + to_string(INT(j["operation_type"])));
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Update_Operation";
		jsonResponse["data"]["message"] = "update operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcuas_umap_operation_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Update_Operation";
			jsonResponse["data"]["message"] = "update operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Update_Operation";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Delete_Operation(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcuas_umap_operation_config_metadata.find(j["id"]) == opcuas_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Delete_Operation";
		jsonResponse["data"]["message"] = "delete operation fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcuas_umap_operation_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Delete_Operation";
			jsonResponse["data"]["message"] = "delete operation fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Delete_Operation";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Get_Single_Operation_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcuas_umap_operation_config_metadata.find(j["id"]) == opcuas_umap_operation_config_metadata.end()) {
			errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_Single_Operation_Config";
		jsonResponse["data"]["message"] = "getting operation config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = opcuas_umap_operation_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the operations map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Get_Single_Operation_Config";
			jsonResponse["data"]["message"] = "getting operation config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_Single_Operation_Config";
		jsonResponse["data"]["message"] = "getting operation config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Get_All_Operation_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = opcuas_umap_operation_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the operations map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_All_Operation_Configs";
		jsonResponse["data"]["message"] = "getting all operation configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUAS_Get_All_Operation_Configs";
	jsonResponse["data"]["message"] = "getting all operation configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_OPCUAS_Delete_All_Operation_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = opcuas_umap_operation_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the operations map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Delete_All_Operation_Configs";
		jsonResponse["data"]["message"] = "delete all operation configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUAS_Delete_All_Operation_Configs";
	jsonResponse["data"]["message"] = "delete all operation configs done";
	return jsonResponse;
}
json HANDLE_OPCUAS_Get_Diagnostics(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = opcuas_getDiagTillEnd();
	if (result.empty()) {
		errorDetails.push_back("error access the diag shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_Diagnostics";
		jsonResponse["data"]["message"] = "getting diagnostics data fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUAS_Get_Diagnostics";
	jsonResponse["data"]["message"] = "getting diagnostics data done";
	jsonResponse["data"]["diagnostics"] = result;
	return jsonResponse;
}
json HANDLE_OPCUAS_Process_Update(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id","value" };

	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (i == 1 && opcuas_umap_operation_config_metadata[j["id"]]["operation_type"] == 0) { // if it's read operation don't check the value field
			continue;
		}
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // id
			if (opcuas_umap_operation_config_metadata.find(j["id"]) == opcuas_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation id not exists:" + j["id"].get<std::string>());
				break;
			}
			break;
		case 1: // value
		{
			int data_type = opcuas_umap_node_config_metadata[opcuas_umap_operation_config_metadata[j["id"]]["node_key"]]["data_type"];
			switch (data_type)
			{

			case 1://byte
			{
				regex pattern_sint_value("^(-?(12[0-7]|1[01][0-9]|[1-9]?[0-9]))$");
				if (!regex_match(to_string(INT(j["value"])), pattern_sint_value)) {
					errorDetails.push_back("invalid value for Byte data type (-128 to 127)" + to_string(INT(j["value"])));
				}
			}
			break;
			case 2: //int
			{
				regex pattern_int_value("^(-?(3276[0-7]|327[0-5][0-9]|32[0-6][0-9]{2}|[1-9]?[0-9]{1,3}))$");
				if (!regex_match(to_string(INT(j["value"])), pattern_int_value)) {
					errorDetails.push_back("invalid value for INT data type (-32,768 to 32,767)" + to_string(INT(j["value"])));
				}
			}
			break;
			case 3://dint
			{
				regex pattern_dint_value("^(-?(214748364[0-7]|21474836[0-3][0-9]|2147483[0-5][0-9]{2}|214748[0-2][0-9]{3}|21474[0-7][0-9]{4}|2147[0-3][0-9]{5}|214[0-6][0-9]{6}|21[0-3][0-9]{7}|2[01][0-9]{8}|[1-9][0-9]{0,8}))$");
				if (!regex_match(to_string(INT(j["value"])), pattern_dint_value)) {
					errorDetails.push_back("invalid value for DINT data type (-2,147,483,648 to 2,147,483,647)" + to_string(INT(j["value"])));
				}
			}
			break;
			case 4://longlong
			{
				regex pattern_long_value("^-?[0-9]+$");
				if (!regex_match(to_string(INT(j["value"])), pattern_long_value)) {
					errorDetails.push_back("invalid value for LONG data type (-2^63 to 2^63-1)" + to_string(INT(j["value"])));
				}
			}
			break;
			case 5://real
			{
				regex pattern_real_value("^-?([0-9]+(\.[0-9]+)?([eE][-+]?[0-9]+)?)$");
				if (!regex_match(to_string(FLOAT(j["value"])), pattern_real_value)) {
					errorDetails.push_back("invalid value for REAL data type (IEEE 754 floating point)" + to_string(INT(j["value"])));
				}
			}
			break;
			case 6://bool
			{
				regex pattern_boolean_value("^(0|1)$");
				if (!regex_match(to_string(INT(j["value"])), pattern_boolean_value)) {
					errorDetails.push_back("invalid value for Bool data type (0 - 1)" + to_string(INT(j["value"])));
				}
			}
			break;
			case 7://string
			{
				regex pattern_string_value("^.{1,50}$");
				if (!regex_match(j["value"].get<std::string>(), pattern_string_value)) {
					errorDetails.push_back("invalid value for STRING data type (1 char to 50 char)" + to_string(INT(j["value"])));
				}
			}
			break;
			default:
				break;
			}
		}
		break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Process_Update";
		jsonResponse["data"]["message"] = "process update value fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else if (opcuas_umap_operation_config_metadata[j["id"]]["operation_type"] == 0) {
		// read
		string result = opcuas_umap_operation_read_value(j);
		if (result == "") {
			errorDetails.push_back("error reading the operation value");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Process_Update";
			jsonResponse["data"]["message"] = "process update value fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Process_Update";
		jsonResponse["data"]["message"] = "process update value done";
		jsonResponse["data"]["value"] = result;
		return jsonResponse;

	}
	else {
		// write
		int result = opcuas_umap_operation_write_value(j);
		if (result != 0) {
			errorDetails.push_back("error writing the operation value");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Process_Update";
			jsonResponse["data"]["message"] = "process update value fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Process_Update";
		jsonResponse["data"]["message"] = "process update value done";
		return jsonResponse;
	}
}
json HANDLE_OPCUAS_Create_Operartion_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "operation_key", "index","byte_offset", "bit_offset","tag_key" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (opcuas_umap_operation_datamapping_config_metadata.find(j["id"]) != opcuas_umap_operation_datamapping_config_metadata.end()) {
				errorDetails.push_back("operation data mapping id already exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation data mapping id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // operation_key
			if (opcuas_umap_operation_config_metadata.find(j["operation_key"]) == opcuas_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation key not exists:" + j["operation_key"].get<std::string>());
			}
			break;
		case 2: //index
		{
			regex pattern_index("^([0-9]|[1-9][0-9]{1,4})$");
			if (!regex_match(to_string(INT(j["index"])), pattern_index)) {
				errorDetails.push_back("invalid index (range: 0 ~ 99,999)" + to_string(INT(j["index"])));
			}
		}
		break;
		case 3: //byte_offset
		{
			regex pattern_byte_offset("^(0|[1-9][0-9]{0,2}|1000)$");
			if (!regex_match(to_string(INT(j["byte_offset"])), pattern_byte_offset)) {
				errorDetails.push_back("invalid byte offset (range: 0 ~ 1,000)" + to_string(INT(j["byte_offset"])));
			}
		}
		break;
		case 4: //bit_offset
		{
			regex pattern_bit_offset("^[0-7]$");
			if (!regex_match(to_string(INT(j["bit_offset"])), pattern_bit_offset)) {
				errorDetails.push_back("invalid bit offset (range: 0 ~ 7)" + to_string(INT(j["bit_offset"])));
			}
		}
		break;
		case 5: // tag_key
			//use getDataTypeForKey function to check
			if (getDataTypeForKey(j["tag_key"].get<std::string>()) == TagDataType::UNKNOWN_TYPE) {
				errorDetails.push_back("invalid tag key (ex. must start with BO-BY-WO-...etc and then four numbers)" + j["tag_key"].get<std::string>());
			}
			break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Create_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "create operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcuas_umap_operation_data_mapping_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Create_Operartion_Data_Mapping";
			jsonResponse["data"]["message"] = "create operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Create_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "create done";
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Update_Operartion_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id", "operation_key", "index","byte_offset", "bit_offset","tag_key" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
		}
		switch (i)
		{
		case 0: // id
			if (opcuas_umap_operation_datamapping_config_metadata.find(j["id"]) == opcuas_umap_operation_datamapping_config_metadata.end()) {
				errorDetails.push_back("operation data mapping id not exists : " + j["id"].get<std::string>());
			}
			else {
				regex pattern_id("^.{1,40}$");
				if (!regex_match(j["id"].get<std::string>(), pattern_id)) {
					errorDetails.push_back("invalid operation data mapping id (min 1 char - max 40 char)" + j["id"].get<std::string>());
				}
			}
			break;
		case 1: // operation_key
			if (opcuas_umap_operation_config_metadata.find(j["operation_key"]) == opcuas_umap_operation_config_metadata.end()) {
				errorDetails.push_back("operation key not exists:" + j["operation_key"].get<std::string>());
			}
			break;
		case 2: //index
		{
			regex pattern_index("^([0-9]|[1-9][0-9]{1,4})$");
			if (!regex_match(to_string(INT(j["index"])), pattern_index)) {
				errorDetails.push_back("invalid index (range: 0 ~ 99,999)" + to_string(INT(j["index"])));
			}
		}
		break;
		case 3: //byte_offset
		{
			regex pattern_byte_offset("^(0|[1-9][0-9]{0,2}|1000)$");
			if (!regex_match(to_string(INT(j["byte_offset"])), pattern_byte_offset)) {
				errorDetails.push_back("invalid byte offset (range: 0 ~ 1,000)" + to_string(INT(j["byte_offset"])));
			}
		}
		break;
		case 4: //bit_offset
		{
			regex pattern_bit_offset("^[0-7]$");
			if (!regex_match(to_string(INT(j["bit_offset"])), pattern_bit_offset)) {
				errorDetails.push_back("invalid bit offset (range: 0 ~ 7)" + to_string(INT(j["bit_offset"])));
			}
		}
		break;
		case 5: // tag_key
			//use getDataTypeForKey function to check
			if (getDataTypeForKey(j["tag_key"].get<std::string>()) == TagDataType::UNKNOWN_TYPE) {
				errorDetails.push_back("invalid tag key (ex. must start with BO-BY-WO-...etc and then four numbers)" + j["tag_key"].get<std::string>());
			}
			break;
		default:
			break;
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Update_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "update operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcuas_umap_operation_data_mapping_config_add(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Update_Operartion_Data_Mapping";
			jsonResponse["data"]["message"] = "update operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Update_Operartion_Data_Mapping";
		jsonResponse["data"]["message"] = "update done";
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Delete_Operation_Data_Mapping(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcuas_umap_operation_datamapping_config_metadata.find(j["id"]) == opcuas_umap_operation_datamapping_config_metadata.end()) {
			errorDetails.push_back("operation data mapping id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Delete_Operation_Data_Mapping";
		jsonResponse["data"]["message"] = "delete operation data mapping fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcuas_umap_operation_data_mapping_config_delete(j);
		if (result != 0) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Delete_Operation_Data_Mapping";
			jsonResponse["data"]["message"] = "delete operation data mapping fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Delete_Operation_Data_Mapping";
		jsonResponse["data"]["message"] = "delete done";
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Get_Single_Operation_Data_Mapping_Config(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "id" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}

		if (opcuas_umap_operation_datamapping_config_metadata.find(j["id"]) == opcuas_umap_operation_datamapping_config_metadata.end()) {
			errorDetails.push_back("operation data mapping id not exists:" + j["id"].get<std::string>());
		}
	}


	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_Single_Operation_Data_Mapping_Config";
		jsonResponse["data"]["message"] = "getting operation data mapping config fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		json result = opcuas_umap_operation_data_mapping_config_get(j);
		if (result.empty()) {
			errorDetails.push_back("error access the operations data mapping map");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Get_Single_Operation_Data_Mapping_Config";
			jsonResponse["data"]["message"] = "getting operation data mapping config fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_Single_Operation_Data_Mapping_Config";
		jsonResponse["data"]["message"] = "getting operation data mapping config done";
		jsonResponse["data"]["config"] = result;
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Get_All_Operation_Data_Mapping_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = opcuas_umap_operation_data_mapping_config_get_all();
	if (result.empty()) {
		errorDetails.push_back("error access the operations data mapping map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_All_Operation_Data_Mapping_Configs";
		jsonResponse["data"]["message"] = "getting all operation data mapping configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUAS_Get_All_Operation_Data_Mapping_Configs";
	jsonResponse["data"]["message"] = "getting all operation data mapping configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_OPCUAS_Delete_All_Operation_Data_Mapping_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = opcuas_umap_operation_data_mapping_config_delete_all();
	if (result != 0) {
		errorDetails.push_back("error access the operations data mapping map");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Delete_All_Operation_Data_Mapping_Configs";
		jsonResponse["data"]["message"] = "delete all operation data mapping configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUAS_Delete_All_Operation_Data_Mapping_Configs";
	jsonResponse["data"]["message"] = "delete all operation data mapping configs done";
	return jsonResponse;
}
json HANDLE_OPCUAS_Save_All_Configs(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "path" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // path
		{
			regex pattern_path("^.{1,255}$");
			if (!regex_match(j["path"].get<std::string>(), pattern_path)) {
				errorDetails.push_back("invalid path (min 1 char - max 255 char)" + j["path"].get<std::string>());
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Save_All_Configs";
		jsonResponse["data"]["message"] = "saving all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcuas_save_all_configs(j);
		if (result != 0) {
			errorDetails.push_back("coudn't create or overwrite to the file");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Save_All_Configs";
			jsonResponse["data"]["message"] = "saving all configs fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Save_All_Configs";
		jsonResponse["data"]["message"] = "saving all configs done";
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Load_All_Configs(const json& data) {
	json j = data;
	json jsonResponse;
	std::vector<string> errorDetails;
	json tag_data = { "path" };
	// Loop to check if every value in the tag data is present and valid
	for (int i = 0; i < tag_data.size(); i++) {
		const std::string& field = tag_data[i];
		if (j.find(field) == j.end()) {
			errorDetails.push_back(field + " missing");
			break;
		}
		switch (i)
		{
		case 0: // path
		{
			regex pattern_path("^.{1,255}$");
			if (!regex_match(j["path"].get<std::string>(), pattern_path)) {
				errorDetails.push_back("invalid path (min 1 char - max 255 char)" + j["path"].get<std::string>());
			}
		}
		break;
		default:
			break;
		}
	}

	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Load_All_Configs";
		jsonResponse["data"]["message"] = "loading all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
	}
	else {
		int result = opcuas_load_all_configs(j);
		if (result != 0) {
			errorDetails.push_back("coudn't open the file");
		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "fail";
			jsonResponse["action"] = "HANDLE_OPCUAS_Load_All_Configs";
			jsonResponse["data"]["message"] = "loading all configs fail";
			jsonResponse["data"]["details"] = errorDetails;
			return jsonResponse;
		}
		jsonResponse["status"] = "ok";
		jsonResponse["action"] = "HANDLE_OPCUAS_Load_All_Configs";
		jsonResponse["data"]["message"] = "loading all configs done";
	}
	return jsonResponse;
}
json HANDLE_OPCUAS_Get_All_Configs(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = opcuas_umaps_configs_get_all_metadata();
	if (result.empty()) {
		errorDetails.push_back("error access the configs");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_All_Configs";
		jsonResponse["data"]["message"] = "getting all configs fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUAS_Get_All_Configs";
	jsonResponse["data"]["message"] = "getting all configs done";
	jsonResponse["data"]["config"] = result;
	return jsonResponse;
}
json HANDLE_OPCUAS_Stop_Process(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = opcuas_stop_process();
	if (result != 0) {
		errorDetails.push_back("error sending process signal");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Stop_Process";
		jsonResponse["data"]["message"] = "stop process fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUAS_Stop_Process";
	jsonResponse["data"]["message"] = "stop process done";
	return jsonResponse;
}
json HANDLE_OPCUAS_Get_Child_Status(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	string result = opcuas_get_child_process_status();
	if (result == "") {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_Child_Status";
		jsonResponse["data"]["message"] = "getting child status fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUAS_Get_Child_Status";
	jsonResponse["data"]["message"] = "getting child status done";
	jsonResponse["data"]["status"] = result;
	return jsonResponse;
}
json HANDLE_OPCUAS_Get_Connection_Statuses(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = opcuas_get_servers_connection_status();
	if (result.empty()) {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_Connection_Statuses";
		jsonResponse["data"]["message"] = "getting connection statuses fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUAS_Get_Connection_Statuses";
	jsonResponse["data"]["message"] = "getting connection statuses done";
	jsonResponse["data"]["statuses"] = result;
	return jsonResponse;
}
json HANDLE_OPCUAS_Get_Operation_Count(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	json result = opcuas_get_operations_execute_count();
	if (result.empty()) {
		errorDetails.push_back("error access the shared memory");
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Get_Operation_Count";
		jsonResponse["data"]["message"] = "getting operations execution count fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUAS_Get_Operation_Count";
	jsonResponse["data"]["message"] = "getting operations execution count done";
	jsonResponse["data"]["statuses"] = result;
	return jsonResponse;
}
json HANDLE_OPCUAS_Apply_Data(const json& data) {
	json jsonResponse;
	std::vector<string> errorDetails;

	int result = opcuas_apply_action();
	if (result != 0) {
		if (result == -1) {
			errorDetails.push_back("child process is terminated");
		}
		else {
			errorDetails.push_back("error storing data in the shared memory");
		}
	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "fail";
		jsonResponse["action"] = "HANDLE_OPCUAS_Apply_Data";
		jsonResponse["data"]["message"] = "apply data fail";
		jsonResponse["data"]["details"] = errorDetails;
		return jsonResponse;
	}
	jsonResponse["status"] = "ok";
	jsonResponse["action"] = "HANDLE_OPCUAS_Apply_Data";
	jsonResponse["data"]["message"] = "apply data done";
	jsonResponse["data"]["data"] = result;
	return jsonResponse;
}


bool initializeHandlerMap() {
	actions["HANDLE_ABPLC_Create_Server"] = HANDLE_ABPLC_Create_Server;
	actions["HANDLE_ABPLC_Update_Server"] = HANDLE_ABPLC_Update_Server;
	actions["HANDLE_ABPLC_Delete_Server"] = HANDLE_ABPLC_Delete_Server;
	actions["HANDLE_ABPLC_Get_Single_Server_Config"] = HANDLE_ABPLC_Get_Single_Server_Config;
	actions["HANDLE_ABPLC_Create_Tag"] = HANDLE_ABPLC_Create_Tag;
	actions["HANDLE_ABPLC_Update_Tag"] = HANDLE_ABPLC_Update_Tag;
	actions["HANDLE_ABPLC_Delete_Tag"] = HANDLE_ABPLC_Delete_Tag;
	actions["HANDLE_ABPLC_Get_Single_Tag_Config"] = HANDLE_ABPLC_Get_Single_Tag_Config;
	actions["HANDLE_ABPLC_Create_Operation"] = HANDLE_ABPLC_Create_Operation;
	actions["HANDLE_ABPLC_Update_Operation"] = HANDLE_ABPLC_Update_Operation;
	actions["HANDLE_ABPLC_Delete_Operation"] = HANDLE_ABPLC_Delete_Operation;
	actions["HANDLE_ABPLC_Get_Single_Operation_Config"] = HANDLE_ABPLC_Get_Single_Operation_Config;
	actions["HANDLE_ABPLC_Delete_All_Server_Configs"] = HANDLE_ABPLC_Delete_All_Server_Configs;
	actions["HANDLE_ABPLC_Get_All_Server_Configs"] = HANDLE_ABPLC_Get_All_Server_Configs;
	actions["HANDLE_ABPLC_Delete_All_Tag_Configs"] = HANDLE_ABPLC_Delete_All_Tag_Configs;
	actions["HANDLE_ABPLC_Get_All_Tag_Configs"] = HANDLE_ABPLC_Get_All_Tag_Configs;
	actions["HANDLE_ABPLC_Delete_All_Operation_Configs"] = HANDLE_ABPLC_Delete_All_Operation_Configs;
	actions["HANDLE_ABPLC_Get_All_Operation_Configs"] = HANDLE_ABPLC_Get_All_Operation_Configs;
	actions["HANDLE_ABPLC_Get_Diagnostics"] = HANDLE_ABPLC_Get_Diagnostics;
	actions["HANDLE_ABPLC_Process_Update"] = HANDLE_ABPLC_Process_Update;
	actions["HANDLE_ABPLC_Create_Operartion_Data_Mapping"] = HANDLE_ABPLC_Create_Operartion_Data_Mapping;
	actions["HANDLE_ABPLC_Update_Operartion_Data_Mapping"] = HANDLE_ABPLC_Update_Operartion_Data_Mapping;
	actions["HANDLE_ABPLC_Delete_Operation_Data_Mapping"] = HANDLE_ABPLC_Delete_Operation_Data_Mapping;
	actions["HANDLE_ABPLC_Get_Single_Operation_Data_Mapping_Config"] = HANDLE_ABPLC_Get_Single_Operation_Data_Mapping_Config;
	actions["HANDLE_ABPLC_Get_All_Operation_Data_Mapping_Configs"] = HANDLE_ABPLC_Get_All_Operation_Data_Mapping_Configs;
	actions["HANDLE_ABPLC_Delete_All_Operation_Data_Mapping_Configs"] = HANDLE_ABPLC_Delete_All_Operation_Data_Mapping_Configs;
	actions["HANDLE_ABPLC_Save_All_Configs"] = HANDLE_ABPLC_Save_All_Configs;
	actions["HANDLE_ABPLC_Load_All_Configs"] = HANDLE_ABPLC_Load_All_Configs;
	actions["HANDLE_ABPLC_Get_All_Configs"] = HANDLE_ABPLC_Get_All_Configs;
	actions["HANDLE_ABPLC_Stop_Process"] = HANDLE_ABPLC_Stop_Process;
	actions["HANDLE_ABPLC_Get_Child_Status"] = HANDLE_ABPLC_Get_Child_Status;
	actions["HANDLE_ABPLC_Process_Execute"] = HANDLE_ABPLC_Process_Execute;
	actions["HANDLE_ABPLC_Tag_Connect"] = HANDLE_ABPLC_Tag_Connect;
	actions["HANDLE_ABPLC_Tag_Disconnect"] = HANDLE_ABPLC_Tag_Disconnect;
	actions["HANDLE_ABPLC_Tag_Reconnect"] = HANDLE_ABPLC_Tag_Reconnect;
	actions["HANDLE_ABPLC_Get_Connection_Statuses"] = HANDLE_ABPLC_Get_Connection_Statuses;
	actions["HANDLE_ABPLC_Get_Operation_Count"] = HANDLE_ABPLC_Get_Operation_Count;
	actions["HANDLE_ABPLC_Apply_Data"] = HANDLE_ABPLC_Apply_Data;

	actions["HANDLE_S7_Create_Server"] = HANDLE_S7_Create_Server;
	actions["HANDLE_S7_Update_Server"] = HANDLE_S7_Update_Server;
	actions["HANDLE_S7_Delete_Server"] = HANDLE_S7_Delete_Server;
	actions["HANDLE_S7_Get_Single_Server_Config"] = HANDLE_S7_Get_Single_Server_Config;
	actions["HANDLE_S7_Create_Operation"] = HANDLE_S7_Create_Operation;
	actions["HANDLE_S7_Update_Operation"] = HANDLE_S7_Update_Operation;
	actions["HANDLE_S7_Delete_Operation"] = HANDLE_S7_Delete_Operation;
	actions["HANDLE_S7_Get_Single_Operation_Config"] = HANDLE_S7_Get_Single_Operation_Config;
	actions["HANDLE_S7_Delete_All_Server_Configs"] = HANDLE_S7_Delete_All_Server_Configs;
	actions["HANDLE_S7_Get_All_Server_Configs"] = HANDLE_S7_Get_All_Server_Configs;
	actions["HANDLE_S7_Delete_All_Operation_Configs"] = HANDLE_S7_Delete_All_Operation_Configs;
	actions["HANDLE_S7_Get_All_Operation_Configs"] = HANDLE_S7_Get_All_Operation_Configs;
	actions["HANDLE_S7_Get_Diagnostics"] = HANDLE_S7_Get_Diagnostics;
	actions["HANDLE_S7_Process_Update"] = HANDLE_S7_Process_Update;
	actions["HANDLE_S7_Create_Operartion_Data_Mapping"] = HANDLE_S7_Create_Operartion_Data_Mapping;
	actions["HANDLE_S7_Update_Operartion_Data_Mapping"] = HANDLE_S7_Update_Operartion_Data_Mapping;
	actions["HANDLE_S7_Delete_Operation_Data_Mapping"] = HANDLE_S7_Delete_Operation_Data_Mapping;
	actions["HANDLE_S7_Get_Single_Operation_Data_Mapping_Config"] = HANDLE_S7_Get_Single_Operation_Data_Mapping_Config;
	actions["HANDLE_S7_Get_All_Operation_Data_Mapping_Configs"] = HANDLE_S7_Get_All_Operation_Data_Mapping_Configs;
	actions["HANDLE_S7_Delete_All_Operation_Data_Mapping_Configs"] = HANDLE_S7_Delete_All_Operation_Data_Mapping_Configs;
	actions["HANDLE_S7_Save_All_Configs"] = HANDLE_S7_Save_All_Configs;
	actions["HANDLE_S7_Load_All_Configs"] = HANDLE_S7_Load_All_Configs;
	actions["HANDLE_S7_Get_All_Configs"] = HANDLE_S7_Get_All_Configs;
	actions["HANDLE_S7_Stop_Process"] = HANDLE_S7_Stop_Process;
	actions["HANDLE_S7_Get_Child_Status"] = HANDLE_S7_Get_Child_Status;
	actions["HANDLE_S7_Process_Execute"] = HANDLE_S7_Process_Execute;
	actions["HANDLE_S7_Server_Connect"] = HANDLE_S7_Server_Connect;
	actions["HANDLE_S7_Server_Disconnect"] = HANDLE_S7_Server_Disconnect;
	actions["HANDLE_S7_Server_Reconnect"] = HANDLE_S7_Server_Reconnect;
	actions["HANDLE_S7_Get_Connection_Statuses"] = HANDLE_S7_Get_Connection_Statuses;
	actions["HANDLE_S7_Get_Operation_Count"] = HANDLE_S7_Get_Operation_Count;
	actions["HANDLE_S7_Apply_Data"] = HANDLE_S7_Apply_Data;

	actions["HANDLE_MBTCPC_Create_Server"] = HANDLE_MBTCPC_Create_Server;
	actions["HANDLE_MBTCPC_Update_Server"] = HANDLE_MBTCPC_Update_Server;
	actions["HANDLE_MBTCPC_Delete_Server"] = HANDLE_MBTCPC_Delete_Server;
	actions["HANDLE_MBTCPC_Get_Single_Server_Config"] = HANDLE_MBTCPC_Get_Single_Server_Config;
	actions["HANDLE_MBTCPC_Create_Operation"] = HANDLE_MBTCPC_Create_Operation;
	actions["HANDLE_MBTCPC_Update_Operation"] = HANDLE_MBTCPC_Update_Operation;
	actions["HANDLE_MBTCPC_Delete_Operation"] = HANDLE_MBTCPC_Delete_Operation;
	actions["HANDLE_MBTCPC_Get_Single_Operation_Config"] = HANDLE_MBTCPC_Get_Single_Operation_Config;
	actions["HANDLE_MBTCPC_Delete_All_Server_Configs"] = HANDLE_MBTCPC_Delete_All_Server_Configs;
	actions["HANDLE_MBTCPC_Get_All_Server_Configs"] = HANDLE_MBTCPC_Get_All_Server_Configs;
	actions["HANDLE_MBTCPC_Delete_All_Operation_Configs"] = HANDLE_MBTCPC_Delete_All_Operation_Configs;
	actions["HANDLE_MBTCPC_Get_All_Operation_Configs"] = HANDLE_MBTCPC_Get_All_Operation_Configs;
	actions["HANDLE_MBTCPC_Get_Diagnostics"] = HANDLE_MBTCPC_Get_Diagnostics;
	actions["HANDLE_MBTCPC_Process_Update"] = HANDLE_MBTCPC_Process_Update;
	actions["HANDLE_MBTCPC_Create_Operartion_Data_Mapping"] = HANDLE_MBTCPC_Create_Operartion_Data_Mapping;
	actions["HANDLE_MBTCPC_Update_Operartion_Data_Mapping"] = HANDLE_MBTCPC_Update_Operartion_Data_Mapping;
	actions["HANDLE_MBTCPC_Delete_Operation_Data_Mapping"] = HANDLE_MBTCPC_Delete_Operation_Data_Mapping;
	actions["HANDLE_MBTCPC_Get_Single_Operation_Data_Mapping_Config"] = HANDLE_MBTCPC_Get_Single_Operation_Data_Mapping_Config;
	actions["HANDLE_MBTCPC_Get_All_Operation_Data_Mapping_Configs"] = HANDLE_MBTCPC_Get_All_Operation_Data_Mapping_Configs;
	actions["HANDLE_MBTCPC_Delete_All_Operation_Data_Mapping_Configs"] = HANDLE_MBTCPC_Delete_All_Operation_Data_Mapping_Configs;
	actions["HANDLE_MBTCPC_Save_All_Configs"] = HANDLE_MBTCPC_Save_All_Configs;
	actions["HANDLE_MBTCPC_Load_All_Configs"] = HANDLE_MBTCPC_Load_All_Configs;
	actions["HANDLE_MBTCPC_Get_All_Configs"] = HANDLE_MBTCPC_Get_All_Configs;
	actions["HANDLE_MBTCPC_Stop_Process"] = HANDLE_MBTCPC_Stop_Process;
	actions["HANDLE_MBTCPC_Get_Child_Status"] = HANDLE_MBTCPC_Get_Child_Status;
	actions["HANDLE_MBTCPC_Process_Execute"] = HANDLE_MBTCPC_Process_Execute;
	actions["HANDLE_MBTCPC_Server_Connect"] = HANDLE_MBTCPC_Server_Connect;
	actions["HANDLE_MBTCPC_Server_Disconnect"] = HANDLE_MBTCPC_Server_Disconnect;
	actions["HANDLE_MBTCPC_Server_Reconnect"] = HANDLE_MBTCPC_Server_Reconnect;
	actions["HANDLE_MBTCPC_Get_Connection_Statuses"] = HANDLE_MBTCPC_Get_Connection_Statuses;
	actions["HANDLE_MBTCPC_Get_Operation_Count"] = HANDLE_MBTCPC_Get_Operation_Count;
	actions["HANDLE_MBTCPC_Apply_Data"] = HANDLE_MBTCPC_Apply_Data;

	actions["HANDLE_OPCUA_Create_Server"] = HANDLE_OPCUA_Create_Server;
	actions["HANDLE_OPCUA_Update_Server"] = HANDLE_OPCUA_Update_Server;
	actions["HANDLE_OPCUA_Delete_Server"] = HANDLE_OPCUA_Delete_Server;
	actions["HANDLE_OPCUA_Get_Single_Server_Config"] = HANDLE_OPCUA_Get_Single_Server_Config;
	actions["HANDLE_OPCUA_Create_Operation"] = HANDLE_OPCUA_Create_Operation;
	actions["HANDLE_OPCUA_Update_Operation"] = HANDLE_OPCUA_Update_Operation;
	actions["HANDLE_OPCUA_Delete_Operation"] = HANDLE_OPCUA_Delete_Operation;
	actions["HANDLE_OPCUA_Get_Single_Operation_Config"] = HANDLE_OPCUA_Get_Single_Operation_Config;
	actions["HANDLE_OPCUA_Delete_All_Server_Configs"] = HANDLE_OPCUA_Delete_All_Server_Configs;
	actions["HANDLE_OPCUA_Get_All_Server_Configs"] = HANDLE_OPCUA_Get_All_Server_Configs;
	actions["HANDLE_OPCUA_Delete_All_Operation_Configs"] = HANDLE_OPCUA_Delete_All_Operation_Configs;
	actions["HANDLE_OPCUA_Get_All_Operation_Configs"] = HANDLE_OPCUA_Get_All_Operation_Configs;
	actions["HANDLE_OPCUA_Get_Diagnostics"] = HANDLE_OPCUA_Get_Diagnostics;
	actions["HANDLE_OPCUA_Process_Update"] = HANDLE_OPCUA_Process_Update;
	actions["HANDLE_OPCUA_Create_Operartion_Data_Mapping"] = HANDLE_OPCUA_Create_Operartion_Data_Mapping;
	actions["HANDLE_OPCUA_Update_Operartion_Data_Mapping"] = HANDLE_OPCUA_Update_Operartion_Data_Mapping;
	actions["HANDLE_OPCUA_Delete_Operation_Data_Mapping"] = HANDLE_OPCUA_Delete_Operation_Data_Mapping;
	actions["HANDLE_OPCUA_Get_Single_Operation_Data_Mapping_Config"] = HANDLE_OPCUA_Get_Single_Operation_Data_Mapping_Config;
	actions["HANDLE_OPCUA_Get_All_Operation_Data_Mapping_Configs"] = HANDLE_OPCUA_Get_All_Operation_Data_Mapping_Configs;
	actions["HANDLE_OPCUA_Delete_All_Operation_Data_Mapping_Configs"] = HANDLE_OPCUA_Delete_All_Operation_Data_Mapping_Configs;
	actions["HANDLE_OPCUA_Save_All_Configs"] = HANDLE_OPCUA_Save_All_Configs;
	actions["HANDLE_OPCUA_Load_All_Configs"] = HANDLE_OPCUA_Load_All_Configs;
	actions["HANDLE_OPCUA_Get_All_Configs"] = HANDLE_OPCUA_Get_All_Configs;
	actions["HANDLE_OPCUA_Stop_Process"] = HANDLE_OPCUA_Stop_Process;
	actions["HANDLE_OPCUA_Get_Child_Status"] = HANDLE_OPCUA_Get_Child_Status;
	actions["HANDLE_OPCUA_Process_Execute"] = HANDLE_OPCUA_Process_Execute;
	actions["HANDLE_OPCUA_Server_Connect"] = HANDLE_OPCUA_Server_Connect;
	actions["HANDLE_OPCUA_Server_Disconnect"] = HANDLE_OPCUA_Server_Disconnect;
	actions["HANDLE_OPCUA_Server_Reconnect"] = HANDLE_OPCUA_Server_Reconnect;
	actions["HANDLE_OPCUA_Get_Connection_Statuses"] = HANDLE_OPCUA_Get_Connection_Statuses;
	actions["HANDLE_OPCUA_Get_Operation_Count"] = HANDLE_OPCUA_Get_Operation_Count;
	actions["HANDLE_OPCUA_Apply_Data"] = HANDLE_OPCUA_Apply_Data;

	actions["HANDLE_TCPC_Create_Server"] = HANDLE_TCPC_Create_Server;
	actions["HANDLE_TCPC_Update_Server"] = HANDLE_TCPC_Update_Server;
	actions["HANDLE_TCPC_Delete_Server"] = HANDLE_TCPC_Delete_Server;
	actions["HANDLE_TCPC_Get_Single_Server_Config"] = HANDLE_TCPC_Get_Single_Server_Config;
	actions["HANDLE_TCPC_Create_Operation"] = HANDLE_TCPC_Create_Operation;
	actions["HANDLE_TCPC_Update_Operation"] = HANDLE_TCPC_Update_Operation;
	actions["HANDLE_TCPC_Delete_Operation"] = HANDLE_TCPC_Delete_Operation;
	actions["HANDLE_TCPC_Get_Single_Operation_Config"] = HANDLE_TCPC_Get_Single_Operation_Config;
	actions["HANDLE_TCPC_Delete_All_Server_Configs"] = HANDLE_TCPC_Delete_All_Server_Configs;
	actions["HANDLE_TCPC_Get_All_Server_Configs"] = HANDLE_TCPC_Get_All_Server_Configs;
	actions["HANDLE_TCPC_Delete_All_Operation_Configs"] = HANDLE_TCPC_Delete_All_Operation_Configs;
	actions["HANDLE_TCPC_Get_All_Operation_Configs"] = HANDLE_TCPC_Get_All_Operation_Configs;
	actions["HANDLE_TCPC_Get_Diagnostics"] = HANDLE_TCPC_Get_Diagnostics;
	actions["HANDLE_TCPC_Process_Update"] = HANDLE_TCPC_Process_Update;
	actions["HANDLE_TCPC_Create_Operartion_Data_Mapping"] = HANDLE_TCPC_Create_Operartion_Data_Mapping;
	actions["HANDLE_TCPC_Update_Operartion_Data_Mapping"] = HANDLE_TCPC_Update_Operartion_Data_Mapping;
	actions["HANDLE_TCPC_Delete_Operation_Data_Mapping"] = HANDLE_TCPC_Delete_Operation_Data_Mapping;
	actions["HANDLE_TCPC_Get_Single_Operation_Data_Mapping_Config"] = HANDLE_TCPC_Get_Single_Operation_Data_Mapping_Config;
	actions["HANDLE_TCPC_Get_All_Operation_Data_Mapping_Configs"] = HANDLE_TCPC_Get_All_Operation_Data_Mapping_Configs;
	actions["HANDLE_TCPC_Delete_All_Operation_Data_Mapping_Configs"] = HANDLE_TCPC_Delete_All_Operation_Data_Mapping_Configs;
	actions["HANDLE_TCPC_Save_All_Configs"] = HANDLE_TCPC_Save_All_Configs;
	actions["HANDLE_TCPC_Load_All_Configs"] = HANDLE_TCPC_Load_All_Configs;
	actions["HANDLE_TCPC_Get_All_Configs"] = HANDLE_TCPC_Get_All_Configs;
	actions["HANDLE_TCPC_Stop_Process"] = HANDLE_TCPC_Stop_Process;
	actions["HANDLE_TCPC_Get_Child_Status"] = HANDLE_TCPC_Get_Child_Status;
	actions["HANDLE_TCPC_Process_Execute"] = HANDLE_TCPC_Process_Execute;
	actions["HANDLE_TCPC_Server_Connect"] = HANDLE_TCPC_Server_Connect;
	actions["HANDLE_TCPC_Server_Disconnect"] = HANDLE_TCPC_Server_Disconnect;
	actions["HANDLE_TCPC_Server_Reconnect"] = HANDLE_TCPC_Server_Reconnect;
	actions["HANDLE_TCPC_Get_Connection_Statuses"] = HANDLE_TCPC_Get_Connection_Statuses;
	actions["HANDLE_TCPC_Get_Operation_Count"] = HANDLE_TCPC_Get_Operation_Count;
	actions["HANDLE_TCPC_Apply_Data"] = HANDLE_TCPC_Apply_Data;

	actions["HANDLE_MBTCPS_Create_Server"] = HANDLE_MBTCPS_Create_Server;
	actions["HANDLE_MBTCPS_Update_Server"] = HANDLE_MBTCPS_Update_Server;
	actions["HANDLE_MBTCPS_Delete_Server"] = HANDLE_MBTCPS_Delete_Server;
	actions["HANDLE_MBTCPS_Get_Single_Server_Config"] = HANDLE_MBTCPS_Get_Single_Server_Config;
	actions["HANDLE_MBTCPS_Create_Operation"] = HANDLE_MBTCPS_Create_Operation;
	actions["HANDLE_MBTCPS_Update_Operation"] = HANDLE_MBTCPS_Update_Operation;
	actions["HANDLE_MBTCPS_Delete_Operation"] = HANDLE_MBTCPS_Delete_Operation;
	actions["HANDLE_MBTCPS_Get_Single_Operation_Config"] = HANDLE_MBTCPS_Get_Single_Operation_Config;
	actions["HANDLE_MBTCPS_Delete_All_Server_Configs"] = HANDLE_MBTCPS_Delete_All_Server_Configs;
	actions["HANDLE_MBTCPS_Get_All_Server_Configs"] = HANDLE_MBTCPS_Get_All_Server_Configs;
	actions["HANDLE_MBTCPS_Delete_All_Operation_Configs"] = HANDLE_MBTCPS_Delete_All_Operation_Configs;
	actions["HANDLE_MBTCPS_Get_All_Operation_Configs"] = HANDLE_MBTCPS_Get_All_Operation_Configs;
	actions["HANDLE_MBTCPS_Get_Diagnostics"] = HANDLE_MBTCPS_Get_Diagnostics;
	actions["HANDLE_MBTCPS_Process_Update"] = HANDLE_MBTCPS_Process_Update;
	actions["HANDLE_MBTCPS_Create_Operartion_Data_Mapping"] = HANDLE_MBTCPS_Create_Operartion_Data_Mapping;
	actions["HANDLE_MBTCPS_Update_Operartion_Data_Mapping"] = HANDLE_MBTCPS_Update_Operartion_Data_Mapping;
	actions["HANDLE_MBTCPS_Delete_Operation_Data_Mapping"] = HANDLE_MBTCPS_Delete_Operation_Data_Mapping;
	actions["HANDLE_MBTCPS_Get_Single_Operation_Data_Mapping_Config"] = HANDLE_MBTCPS_Get_Single_Operation_Data_Mapping_Config;
	actions["HANDLE_MBTCPS_Get_All_Operation_Data_Mapping_Configs"] = HANDLE_MBTCPS_Get_All_Operation_Data_Mapping_Configs;
	actions["HANDLE_MBTCPS_Delete_All_Operation_Data_Mapping_Configs"] = HANDLE_MBTCPS_Delete_All_Operation_Data_Mapping_Configs;
	actions["HANDLE_MBTCPS_Save_All_Configs"] = HANDLE_MBTCPS_Save_All_Configs;
	actions["HANDLE_MBTCPS_Load_All_Configs"] = HANDLE_MBTCPS_Load_All_Configs;
	actions["HANDLE_MBTCPS_Get_All_Configs"] = HANDLE_MBTCPS_Get_All_Configs;
	actions["HANDLE_MBTCPS_Stop_Process"] = HANDLE_MBTCPS_Stop_Process;
	actions["HANDLE_MBTCPS_Get_Child_Status"] = HANDLE_MBTCPS_Get_Child_Status;
	actions["HANDLE_MBTCPS_Get_Connection_Statuses"] = HANDLE_MBTCPS_Get_Connection_Statuses;
	actions["HANDLE_MBTCPS_Get_Operation_Count"] = HANDLE_MBTCPS_Get_Operation_Count;
	actions["HANDLE_MBTCPS_Apply_Data"] = HANDLE_MBTCPS_Apply_Data;

	actions["HANDLE_OPCUAS_Create_Server"] = HANDLE_OPCUAS_Create_Server;
	actions["HANDLE_OPCUAS_Update_Server"] = HANDLE_OPCUAS_Update_Server;
	actions["HANDLE_OPCUAS_Delete_Server"] = HANDLE_OPCUAS_Delete_Server;
	actions["HANDLE_OPCUAS_Get_Single_Server_Config"] = HANDLE_OPCUAS_Get_Single_Server_Config;
	actions["HANDLE_OPCUAS_Create_Node"] = HANDLE_OPCUAS_Create_Node;
	actions["HANDLE_OPCUAS_Update_Node"] = HANDLE_OPCUAS_Update_Node;
	actions["HANDLE_OPCUAS_Delete_Node"] = HANDLE_OPCUAS_Delete_Node;
	actions["HANDLE_OPCUAS_Get_Single_Node_Config"] = HANDLE_OPCUAS_Get_Single_Node_Config;
	actions["HANDLE_OPCUAS_Create_Operation"] = HANDLE_OPCUAS_Create_Operation;
	actions["HANDLE_OPCUAS_Update_Operation"] = HANDLE_OPCUAS_Update_Operation;
	actions["HANDLE_OPCUAS_Delete_Operation"] = HANDLE_OPCUAS_Delete_Operation;
	actions["HANDLE_OPCUAS_Get_Single_Operation_Config"] = HANDLE_OPCUAS_Get_Single_Operation_Config;
	actions["HANDLE_OPCUAS_Delete_All_Server_Configs"] = HANDLE_OPCUAS_Delete_All_Server_Configs;
	actions["HANDLE_OPCUAS_Get_All_Server_Configs"] = HANDLE_OPCUAS_Get_All_Server_Configs;
	actions["HANDLE_OPCUAS_Delete_All_Node_Configs"] = HANDLE_OPCUAS_Delete_All_Node_Configs;
	actions["HANDLE_OPCUAS_Get_All_Node_Configs"] = HANDLE_OPCUAS_Get_All_Node_Configs;
	actions["HANDLE_OPCUAS_Delete_All_Operation_Configs"] = HANDLE_OPCUAS_Delete_All_Operation_Configs;
	actions["HANDLE_OPCUAS_Get_All_Operation_Configs"] = HANDLE_OPCUAS_Get_All_Operation_Configs;
	actions["HANDLE_OPCUAS_Get_Diagnostics"] = HANDLE_OPCUAS_Get_Diagnostics;
	actions["HANDLE_OPCUAS_Process_Update"] = HANDLE_OPCUAS_Process_Update;
	actions["HANDLE_OPCUAS_Create_Operartion_Data_Mapping"] = HANDLE_OPCUAS_Create_Operartion_Data_Mapping;
	actions["HANDLE_OPCUAS_Update_Operartion_Data_Mapping"] = HANDLE_OPCUAS_Update_Operartion_Data_Mapping;
	actions["HANDLE_OPCUAS_Delete_Operation_Data_Mapping"] = HANDLE_OPCUAS_Delete_Operation_Data_Mapping;
	actions["HANDLE_OPCUAS_Get_Single_Operation_Data_Mapping_Config"] = HANDLE_OPCUAS_Get_Single_Operation_Data_Mapping_Config;
	actions["HANDLE_OPCUAS_Get_All_Operation_Data_Mapping_Configs"] = HANDLE_OPCUAS_Get_All_Operation_Data_Mapping_Configs;
	actions["HANDLE_OPCUAS_Delete_All_Operation_Data_Mapping_Configs"] = HANDLE_OPCUAS_Delete_All_Operation_Data_Mapping_Configs;
	actions["HANDLE_OPCUAS_Save_All_Configs"] = HANDLE_OPCUAS_Save_All_Configs;
	actions["HANDLE_OPCUAS_Load_All_Configs"] = HANDLE_OPCUAS_Load_All_Configs;
	actions["HANDLE_OPCUAS_Get_All_Configs"] = HANDLE_OPCUAS_Get_All_Configs;
	actions["HANDLE_OPCUAS_Stop_Process"] = HANDLE_OPCUAS_Stop_Process;
	actions["HANDLE_OPCUAS_Get_Child_Status"] = HANDLE_OPCUAS_Get_Child_Status;
	actions["HANDLE_OPCUAS_Get_Connection_Statuses"] = HANDLE_OPCUAS_Get_Connection_Statuses;
	actions["HANDLE_OPCUAS_Get_Operation_Count"] = HANDLE_OPCUAS_Get_Operation_Count;
	actions["HANDLE_OPCUAS_Apply_Data"] = HANDLE_OPCUAS_Apply_Data;

	return 0;
}