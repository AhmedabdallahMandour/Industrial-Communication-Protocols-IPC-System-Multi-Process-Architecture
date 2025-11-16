#pragma once
#include "headers.h"

/***************************************** General *****************************************/
TagDataType getDataTypeForKey(const std::string& key) {
	LogsUpdate(source::Tags, Event::CHECK, result::Start, getFormattedTimestamp(), { "message","Getting Data Type For Tag Key" });
	if (std::regex_match(key, std::regex("BO\\d{4}")))  return BOOL_TYPE;
	if (std::regex_match(key, std::regex("BY\\d{4}")))  return BYTE_TYPE;
	if (std::regex_match(key, std::regex("WO\\d{4}")))  return WORD_TYPE;
	if (std::regex_match(key, std::regex("UI\\d{4}")))  return UINT_TYPE;
	if (std::regex_match(key, std::regex("LL\\d{4}")))  return LONG_LONG_TYPE;
	if (std::regex_match(key, std::regex("BI\\d{4}")))  return INT8_TYPE;
	if (std::regex_match(key, std::regex("WI\\d{4}")))  return INT16_TYPE;
	if (std::regex_match(key, std::regex("II\\d{4}")))  return INT32_TYPE;
	if (std::regex_match(key, std::regex("LI\\d{4}")))  return INT64_TYPE;
	if (std::regex_match(key, std::regex("FL\\d{4}")))  return FLOAT_TYPE;
	if (std::regex_match(key, std::regex("DO\\d{4}")))  return DOUBLE_TYPE;
	if (std::regex_match(key, std::regex("LD\\d{4}")))  return LONG_DOUBLE_TYPE;
	if (std::regex_match(key, std::regex("CH\\d{4}")))  return CHAR_TYPE;
	if (std::regex_match(key, std::regex("WC\\d{4}")))  return WIDE_CHAR_TYPE;
	if (std::regex_match(key, std::regex("ST\\d{4}")))  return STRING_TYPE;
	if (std::regex_match(key, std::regex("WS\\d{4}")))  return WIDE_STRING_TYPE;
	if (std::regex_match(key, std::regex("IN\\d{4}")))  return INT_TYPE;
	if (std::regex_match(key, std::regex("DU\\d{4}")))  return DURATION_TYPE;
	if (std::regex_match(key, std::regex("TI\\d{4}")))  return TIME_POINT_TYPE;
	if (std::regex_match(key, std::regex("SD\\d{4}")))  return STEADY_DURATION_TYPE;
	if (std::regex_match(key, std::regex("HR\\d{4}")))  return HIGH_RES_TIME_POINT_TYPE;
	if (std::regex_match(key, std::regex("MA\\d{4}")))  return MAT_TYPE;
	if (std::regex_match(key, std::regex("PO\\d{4}")))  return POINT_TYPE;
	if (std::regex_match(key, std::regex("RE\\d{4}")))  return RECT_TYPE;
	if (std::regex_match(key, std::regex("SC\\d{4}")))  return SCALAR_TYPE;
	if (std::regex_match(key, std::regex("SI\\d{4}")))  return SIZE_TYPE;
	if (std::regex_match(key, std::regex("CI\\d{4}")))  return CIRCLE_TYPE;
	if (std::regex_match(key, std::regex("EL\\d{4}")))  return ELLIPSE_TYPE;
	if (std::regex_match(key, std::regex("LN\\d{4}")))  return LINE_TYPE;
	if (std::regex_match(key, std::regex("PE\\d{4}")))  return PERSPECTIVE_TYPE;
	if (std::regex_match(key, std::regex("PL\\d{4}")))  return POLIGON_TYPE;
	if (std::regex_match(key, std::regex("CN\\d{4}")))  return  CONTOUR_TYPE;              // new iteam
	if (std::regex_match(key, std::regex("MG\\d{4}")))  return  MAT_GPU_TYPE;              // new iteam //33
	if (std::regex_match(key, std::regex("SI\\d{4}")))	return  SINT_TYPE;                 //for ABPLC
	if (std::regex_match(key, std::regex("VBO\\d{3}")))  return VEC_BOOL_TYPE;
	if (std::regex_match(key, std::regex("VBY\\d{3}")))  return VEC_BYTE_TYPE;
	if (std::regex_match(key, std::regex("VWO\\d{3}")))  return VEC_WORD_TYPE;
	if (std::regex_match(key, std::regex("VUI\\d{3}")))  return VEC_UINT_TYPE;
	if (std::regex_match(key, std::regex("VLL\\d{3}")))  return VEC_LONG_LONG_TYPE;
	if (std::regex_match(key, std::regex("VBI\\d{3}")))  return VEC_INT8_TYPE;
	if (std::regex_match(key, std::regex("VWI\\d{3}")))  return VEC_INT16_TYPE;
	if (std::regex_match(key, std::regex("VII\\d{3}")))  return VEC_INT32_TYPE;
	if (std::regex_match(key, std::regex("VLI\\d{3}")))  return VEC_INT64_TYPE;
	if (std::regex_match(key, std::regex("VFL\\d{3}")))  return VEC_FLOAT_TYPE;
	if (std::regex_match(key, std::regex("VDO\\d{3}")))  return VEC_DOUBLE_TYPE;
	if (std::regex_match(key, std::regex("VLD\\d{3}")))  return VEC_LONG_DOUBLE_TYPE;
	if (std::regex_match(key, std::regex("VCH\\d{3}")))  return VEC_CHAR_TYPE;
	if (std::regex_match(key, std::regex("VWC\\d{3}")))  return VEC_WIDE_CHAR_TYPE;
	if (std::regex_match(key, std::regex("VST\\d{3}")))  return VEC_STRING_TYPE;
	if (std::regex_match(key, std::regex("VWS\\d{3}")))  return VEC_WIDE_STRING_TYPE;
	if (std::regex_match(key, std::regex("VIN\\d{3}")))  return VEC_INT_TYPE;
	if (std::regex_match(key, std::regex("VDU\\d{3}")))  return VEC_DURATION_TYPE;
	if (std::regex_match(key, std::regex("VTI\\d{3}")))  return VEC_TIME_POINT_TYPE;
	if (std::regex_match(key, std::regex("VSD\\d{3}")))  return VEC_STEADY_DURATION_TYPE;
	if (std::regex_match(key, std::regex("VHR\\d{3}")))  return VEC_HIGH_RES_TIME_POINT_TYPE;
	if (std::regex_match(key, std::regex("VMA\\d{3}")))  return VEC_MAT_TYPE;
	if (std::regex_match(key, std::regex("VPO\\d{3}")))  return VEC_POINT_TYPE;
	if (std::regex_match(key, std::regex("VRE\\d{3}")))  return VEC_RECT_TYPE;
	if (std::regex_match(key, std::regex("VSC\\d{3}")))  return VEC_SCALAR_TYPE;
	if (std::regex_match(key, std::regex("VSI\\d{3}")))  return VEC_SIZE_TYPE;
	if (std::regex_match(key, std::regex("VCI\\d{3}")))  return VEC_CIRCLE_TYPE;
	if (std::regex_match(key, std::regex("VEL\\d{3}")))  return VEC_ELLIPSE_TYPE;
	if (std::regex_match(key, std::regex("VLN\\d{3}")))  return VEC_LINE_TYPE;
	if (std::regex_match(key, std::regex("VPE\\d{3}")))  return VEC_PERSPECTIVE_TYPE;
	if (std::regex_match(key, std::regex("VPL\\d{3}")))  return VEC_POLIGON_TYPE;


	//custom for commuincation 

	LogsUpdate(source::Tags, Event::CHECK, result::FAILURE, getFormattedTimestamp(), { "message","Getting Data Type For Tag Key" });

	return UNKNOWN_TYPE;
}
int data_length_from_data_type(TagDataType datatype) {
	LogsUpdate(source::Tags, Event::CHECK, result::Start, getFormattedTimestamp(), { "message","Getting Data Length From Data Type" });

	switch (datatype) {
	case BOOL_TYPE:          return sizeof(bool);
	case BYTE_TYPE:          return sizeof(unsigned char);
	case SINT_TYPE:          return sizeof(signed char);
	case WORD_TYPE:          return sizeof(unsigned short);
	case UINT_TYPE:          return sizeof(unsigned int);
	case LONG_LONG_TYPE:     return sizeof(long long);
	case INT8_TYPE:          return sizeof(int8_t);
	case INT16_TYPE:         return sizeof(int16_t);
	case INT32_TYPE:         return sizeof(int32_t);
	case INT64_TYPE:         return sizeof(int64_t);
	case FLOAT_TYPE:         return sizeof(float);
	case DOUBLE_TYPE:        return sizeof(double);
	case LONG_DOUBLE_TYPE:   return sizeof(long double);
	case CHAR_TYPE:          return sizeof(char);
	case WIDE_CHAR_TYPE:     return sizeof(wchar_t);
	case STRING_TYPE:        return 114;  // Pointer size
	case WIDE_STRING_TYPE:   return sizeof(wchar_t*); // Pointer size
	case INT_TYPE:           return sizeof(int);
	case UNKNOWN_TYPE:
	default:                 return -1;  // Indicate unknown type
	}
}

json industrial_programming_function(const json& request) {
	LogsUpdate(source::Server, Event::API_CALL, result::Start, getFormattedTimestamp(), { "message","API Request for industrial programming function" });

	json jsonResponse;
	std::vector<string> errorDetails;

	if (request.find("action") == request.end())
	{
		errorDetails.push_back("action key not found");
		LogsUpdate(source::Server, Event::API_CALL, result::FAILURE, getFormattedTimestamp(), { "message","action key not found" });

	}
	if (errorDetails.size()) {
		jsonResponse["status"] = "request error";
		jsonResponse["message"] = errorDetails;
		return jsonResponse;
	}
	std::string action_key = request["action"];
	auto action = actions.find(action_key);
	if (action != actions.end()) {
		if (request.find("data") == request.end())
		{
			LogsUpdate(source::Server, Event::API_CALL, result::FAILURE, getFormattedTimestamp(), { "message","action key not found" });
			errorDetails.push_back("action key not found");
			return "data  not found";

		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "request error";
			jsonResponse["message"] = errorDetails;
			return jsonResponse;
		}
		LogsUpdate(source::Server, Event::API_CALL, result::SUCCESS, getFormattedTimestamp(), { "message","action key found for API Request of industrial programming function" });

		jsonResponse = action->second(request["data"]);
		return jsonResponse;
	}
	else {
		errorDetails.push_back("action not found");
		if (errorDetails.size()) {
			jsonResponse["status"] = "request error";
			jsonResponse["message"] = errorDetails;
			return jsonResponse;
		}
	}
}
bool initializeTypesMap() {
	LogsUpdate(source::intialize_function, Event::INITIALIZATION, result::SUCCESS, getFormattedTimestamp(), { "message","Added Initialization Types Map function" });
	request_type["industrial_programming_function"] = industrial_programming_function;
	return 0;
}

json API_Test_Fn(const json& request)
{
	json jsonResponse;
	std::vector<string> errorDetails;
	try
	{
		json received_json = request;
		if (received_json.find("type") == received_json.end())
		{
			errorDetails.push_back("type parameter not found");
			LogsUpdate(source::Server, Event::API_CALL, result::FAILURE, getFormattedTimestamp(), { "message","type parameter not found" });

		}
		if (received_json.find("body") == received_json.end())
		{
			errorDetails.push_back("body parameter not found");
			LogsUpdate(source::Server, Event::API_CALL, result::FAILURE, getFormattedTimestamp(), { "message","body parameter not found" });

		}
		if (errorDetails.size()) {
			jsonResponse["status"] = "request error";
			jsonResponse["message"] = errorDetails;
			return jsonResponse;
		}

		std::string type_key = received_json["type"];
		auto request = request_type.find(type_key);
		if (request != request_type.end())
		{
			LogsUpdate(source::Server, Event::API_CALL, result::SUCCESS, getFormattedTimestamp(), { "message","API Test Function" });

			json response = request->second(received_json["body"]);
			//std::cout << "Received JSON: " << received_json.dump() << std::endl;	
			return response;
		}
		else
		{
			errorDetails.push_back("type not exist");
			LogsUpdate(source::Server, Event::API_CALL, result::FAILURE, getFormattedTimestamp(), { "message","type not exist" });

			jsonResponse["status"] = "request error";
			jsonResponse["message"] = errorDetails;
			return jsonResponse;
		}



	}
	catch (const std::exception& e)
	{
		LogsUpdate(source::Server, Event::API_CALL, result::FAILURE, getFormattedTimestamp(), { "message","Invalid JSON format during parsing" });

		errorDetails.push_back("Invalid JSON format during parsing");
		jsonResponse["status"] = "request error";
		jsonResponse["message"] = errorDetails;
		std::cerr << "Error: " << e.what() << std::endl;
		return jsonResponse;

	}
}

// Store JSON in shared memory
size_t storeJsonInSharedMemory(byte Buffer[], size_t startIndex, const json& jsonObject, int maxSize) {
	// Serialize JSON to string
	std::string jsonString = jsonObject.dump();
	size_t jsonSize = jsonString.size();

	if (jsonSize >= maxSize) {
		LogsUpdate(source::Server, Event::SHM_STORE, result::FAILURE, getFormattedTimestamp(), { "message","storing Json In SharedMemory size is too large" });

		cerr << "storing Json In SharedMemory size is too large" << endl;
		return 0;
	}
	// Write JSON string to shared memory at the specified index
	memcpy(Buffer + startIndex, jsonString.c_str(), jsonSize);
	LogsUpdate(source::Server, Event::SHM_STORE, result::SUCCESS, getFormattedTimestamp(), { "message","Storing Json In SharedMemory" });

	return jsonSize;
}

// check if unique in metadata umap
bool isUnique(const unordered_map<string, json>& config, const string& key, const string& targetValue) {
	LogsUpdate(source::Server, Event::UNIQUE_CHECK, result::Start, getFormattedTimestamp(), { "message","UNIQUE Checking" });

	for (unordered_map<string, json>::const_iterator it = config.begin(); it != config.end(); ++it) {
		const json& value = it->second; // Explicitly access the value
		if (value.contains(key) && value[key].is_string()) {
			if (value[key] == targetValue) {
				LogsUpdate(source::Server, Event::UNIQUE_CHECK, result::SUCCESS, getFormattedTimestamp(), { "message","UNIQUE Checking" });

				return true; // Found the given server_name
			}
		}
	}
	LogsUpdate(source::Server, Event::UNIQUE_CHECK, result::SUCCESS, getFormattedTimestamp(), { "message","UNIQUE Checking" });

	return false; // Not found
}
bool isUnique_update(const unordered_map<string, json>& config, const string& key, const string& targetValue, const string& id) {
	LogsUpdate(source::Server, Event::UNIQUE_CHECK, result::Start, getFormattedTimestamp(), { "message","UNIQUE Checking" });

	for (unordered_map<string, json>::const_iterator it = config.begin(); it != config.end(); ++it) {
		const json& value = it->second; // Explicitly access the value
		if (value.contains(key) && value[key].is_string()) {
			if (value[key] == targetValue) {
				if (value["id"] == id) {
					continue;
				}
				LogsUpdate(source::Server, Event::UNIQUE_CHECK, result::SUCCESS, getFormattedTimestamp(), { "message","UNIQUE Checking" });

				return true; // Found the given server_name
			}
		}
	}
	LogsUpdate(source::Server, Event::UNIQUE_CHECK, result::SUCCESS, getFormattedTimestamp(), { "message","UNIQUE Checking" });

	return false; // Not found
}

/***************************************** ABPLC *****************************************/
float abplc_calculate_operation_mapping_memory_offset(int index, int byte_offset, int bit_offset, int operation_tag_length) {
	int sub_offset = 0;
	sub_offset = ABPLC_SHM_VALUE_START_INDEX + (index * operation_tag_length) + byte_offset;
	return sub_offset + bit_offset / 10.0f;
}
// Function to extract the DLL
bool abplc_ExtractDLLFromResource() {
	LogsUpdate(source::ABPLC, Event::DLL_EXTRACTION, result::Start, getFormattedTimestamp(), { "message","Extract DLL From Resource" });

	HRSRC hRes = FindResource(NULL, MAKEINTRESOURCE(IDR_PLCTAG), RT_RCDATA);
	//if (!hRes) return false;

	HGLOBAL hData = LoadResource(NULL, hRes);
	//if (!hData) return false;

	DWORD dataSize = SizeofResource(NULL, hRes);
	void* data = LockResource(hData);
	//if (!data) return false;

	// Write the resource data to the DLL file
	std::ofstream outFile(DLL_FILENAME, std::ios::binary);
	//if (!outFile) return false;

	outFile.write(static_cast<char*>(data), dataSize);
	outFile.close();
	LogsUpdate(source::ABPLC, Event::DLL_EXTRACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Extract DLL From Resource" });

	return true;
}
// Function to delete the DLL when the program exits
void abplc_CleanupDLL() {
	if (DeleteFile(DLL_FILENAME)) {
		LogsUpdate(source::ABPLC, Event::DLL_CLEANUP, result::SUCCESS, getFormattedTimestamp(), { "message","Cleanup DLL" });

		std::cout << "DLL deleted successfully.\n";
	}
	else {
		LogsUpdate(source::ABPLC, Event::DLL_CLEANUP, result::FAILURE, getFormattedTimestamp(), { "message","Cleanup DLL" });

		std::cerr << "Failed to delete the DLL.\n";
	}
}
int abplc_init_sharedMemory_Events() {
	LogsUpdate(source::ABPLC, Event::SHM_INITIALIZATION, result::Start, getFormattedTimestamp(), { "message","Init Shared Memory and Events" });

	// Create a memory-mapped file
	abplc_hMapFile = CreateFileMapping(
		INVALID_HANDLE_VALUE,   // Use paging file
		NULL,                   // Default security
		PAGE_READWRITE,         // Read/write access
		0,                      // Maximum object size (high-order DWORD)
		ABPLC_SHM_SIZE,               // Maximum object size (low-order DWORD)
		ABPLC_SHM_NAME);              // Name of mapping object

	if (abplc_hMapFile == NULL) {
		LogsUpdate(source::ABPLC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create file mapping object" });

		std::cerr << "Could not create file mapping object (" << GetLastError() << ")" << std::endl;
		return 1;
	}


	// Map the file to the address space
	abplc_sharedData = (byte*)MapViewOfFile(
		abplc_hMapFile,               // Handle to map object
		FILE_MAP_ALL_ACCESS,    // Read/write permission
		0,
		0,
		ABPLC_SHM_SIZE);

	if (abplc_sharedData == NULL) {
		LogsUpdate(source::ABPLC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not map view of file" });

		std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
		CloseHandle(abplc_hMapFile);
		return 1;
	}

	//////////////////////////////////////////////// Shared Memory for Config ////////////////////////////////////////////////
	// Create a memory-mapped file
	abplc_hMapFileConfig = CreateFileMapping(
		INVALID_HANDLE_VALUE,   // Use paging file
		NULL,                   // Default security
		PAGE_READWRITE,         // Read/write access
		0,                      // Maximum object size (high-order DWORD)
		ABPLC_SHM_SIZE_CONFIG,               // Maximum object size (low-order DWORD)
		ABPLC_SHM_NAME_CONFIG);              // Name of mapping object

	if (abplc_hMapFileConfig == NULL) {
		LogsUpdate(source::ABPLC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create file mapping object" });

		std::cerr << "Could not create file mapping object (" << GetLastError() << ")" << std::endl;
		return 1;
	}

	abplc_sharedDataConfig = (byte*)MapViewOfFile(
		abplc_hMapFileConfig,               // Handle to map object
		FILE_MAP_ALL_ACCESS,    // Read/write permission
		0,
		0,
		ABPLC_SHM_SIZE_CONFIG);

	if (abplc_sharedDataConfig == NULL) {
		LogsUpdate(source::ABPLC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not map view of file" });

		std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
		CloseHandle(abplc_hMapFileConfig);
		CloseHandle(abplc_hMapFile);
		return 1;
	}
	//////////////////////////////////////////////// Shared Memory for Diagnostics ////////////////////////////////////////////////
	abplc_diagQueuep = new abplc_SharedMemoryQueue(ABPLC_SHM_NAME_DIAG, 1);

	//////////////////////////////////////////////// Events ////////////////////////////////////////////////
	// Create event objects for synchronization
	abplc_startEvent = CreateEvent(NULL, TRUE, FALSE, ABPLC_EVENT_START);
	if (abplc_startEvent == NULL) {
		LogsUpdate(source::ABPLC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - START" });

		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		UnmapViewOfFile(abplc_sharedData);
		CloseHandle(abplc_hMapFile);
		UnmapViewOfFile(abplc_sharedDataConfig);
		CloseHandle(abplc_hMapFileConfig);
		delete abplc_diagQueuep;
		return 1;
	}
	abplc_endEvent = CreateEvent(NULL, TRUE, FALSE, ABPLC_EVENT_END);
	if (abplc_endEvent == NULL) {
		LogsUpdate(source::ABPLC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - END" });

		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		CloseHandle(abplc_startEvent);
		UnmapViewOfFile(abplc_sharedData);
		CloseHandle(abplc_hMapFile);
		UnmapViewOfFile(abplc_sharedDataConfig);
		CloseHandle(abplc_hMapFileConfig);
		delete abplc_diagQueuep;
		return 1;
	}
	abplc_ackEvent = CreateEvent(NULL, TRUE, FALSE, ABPLC_EVENT_ACK);
	if (abplc_ackEvent == NULL) {
		LogsUpdate(source::ABPLC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - ACK" });

		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		CloseHandle(abplc_startEvent);
		CloseHandle(abplc_endEvent);
		UnmapViewOfFile(abplc_sharedData);
		CloseHandle(abplc_hMapFile);
		UnmapViewOfFile(abplc_sharedDataConfig);
		CloseHandle(abplc_hMapFileConfig);
		delete abplc_diagQueuep;
		return 1;
	}
	Sleep(100);
	LogsUpdate(source::ABPLC, Event::SHM_INITIALIZATION, result::SUCCESS, getFormattedTimestamp(), { "message","Init Shared Memory and Events" });
}
// Function to process specific signals
void abplc_processSignal(int signal) {

	switch (signal)
	{
	case 0:
		//do nothing
		LogsUpdate(source::ABPLC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Do Nothing" });
		abplc_socketOperation.store(0);
		break;
	case 1:
		// begin
		LogsUpdate(source::ABPLC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Begin" });
		abplc_socketOperation.store(1);
		break;
	case 2:
		//terminate
		abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX] = ABPLC_PROCESS_CONTROL_STOP;
		Sleep(3000);
		abplc_socketOperation.store(2);
		LogsUpdate(source::ABPLC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Terminate" });
		abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX] = ABPLC_PROCESS_CONTROL_TERMINATE;
		break;
	case 3:
		// start
		if (abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX] == ABPLC_PROCESS_CONTROL_STOP) {
			LogsUpdate(source::ABPLC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Start" });
			abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX] = ABPLC_PROCESS_CONTROL_START;
		}
		break;
	case 4:
		// stop
		LogsUpdate(source::ABPLC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Stop" });
		abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX] = ABPLC_PROCESS_CONTROL_STOP;
		break;
	case 5:
		//reconfig
		LogsUpdate(source::ABPLC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Reconfig" });
		abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX] = ABPLC_PROCESS_CONTROL_RECONFIG;
		break;
	default:
		LogsUpdate(source::ABPLC, Event::SIGNAL_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Unknown signal received" });
		std::cerr << "Unknown signal received (ABPLC): " << signal << std::endl;
		break;
	}
}
int abplc_runChildProcess() {

	// Get the parent process's starting directory
	wchar_t parentDirectory[MAX_PATH];
	GetCurrentDirectory(MAX_PATH, parentDirectory);

	// Start the child process
	STARTUPINFO si1 = { sizeof(si1) };
	PROCESS_INFORMATION pi1;
	ZeroMemory(&si1, sizeof(si1));
	si1.cb = sizeof(si1);

	// Extract DLL
	if (!abplc_ExtractDLLFromResource()) {
		LogsUpdate(source::ABPLC, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Failed to extract the DLL" });
		std::cerr << "Failed to extract the DLL.\n";
		return 1;
	}
	// Register cleanup function
	atexit(abplc_CleanupDLL);

	// Load the DLL dynamically
	HMODULE hDLL = LoadLibrary(DLL_FILENAME);
	if (!hDLL) {
		LogsUpdate(source::ABPLC, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Failed to load the DLL" });
		std::cerr << "Failed to load the DLL.\n";
		return 1;
	}
	bool startIndex = false;
	bool terminateIndex = false;
	DWORD exitCode;
	while (true) {

		switch (abplc_socketOperation.load())
		{
		case 1:
		{
			std::string cmdLine1s = "IPC_Child_ABPLC.exe" + (string)" ";  // Pass parameters to the child process
			std::wstring cmdLine1ws(cmdLine1s.begin(), cmdLine1s.end());
			cmdLine1ws.append(ABPLC_SHM_NAME_CONFIG); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(L"1"); // add shared memory operations name and events names config name with id to the arguments of the child
			cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(ABPLC_SHM_NAME_DIAG); // add shared memory diagnostics name to the arguments of the child and default size is 100 KB


			if (!CreateProcess(
				NULL,   // Name of the child process executable
				(LPWSTR)cmdLine1ws.c_str(),           // Command line
				NULL,           // Process handle not inheritable
				NULL,           // Thread handle not inheritable
				FALSE,          // Set handle inheritance to FALSE
				0,              // No creation flags
				NULL,           // Use parent's environment block
				parentDirectory,// Use parent's starting directory
				&si1,            // Pointer to STARTUPINFO structure
				&pi1)) {         // Pointer to PROCESS_INFORMATION structure
				LogsUpdate(source::ABPLC, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Create Process failed" });
				std::cerr << "CreateProcess failed (" << GetLastError() << ")" << std::endl;
				UnmapViewOfFile(abplc_sharedData);
				CloseHandle(abplc_hMapFile);
				return 1;
			}
			LogsUpdate(source::ABPLC, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Running Child Process" });

			//Sleep(100);// Wait for a brief period to allow the child process to initialize

			//abplc_sharedData[ABPLC_SHM_SIZE - 1] = 1;   // to stop the cyclic operation and the communication update the value to 0

			//thread t1(my_handler, abplc_sharedData, ABPLC_SHM_SIZE - 1);


			/************************************** S7_final (Begin) ************************************************/

				// Set the system timer resolution to 1 millisecond
				//timeBeginPeriod(1);
			WaitForSingleObject(abplc_startEvent, 5000);
			ResetEvent(abplc_startEvent);

			abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX] = ABPLC_PROCESS_CONTROL_START;
			startIndex = true;
			while (abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX] != ABPLC_PROCESS_CONTROL_TERMINATE) {
				switch (abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX])
				{
				case ABPLC_PROCESS_CONTROL_START:
				case ABPLC_PROCESS_CONTROL_STOP:
					GetExitCodeProcess(pi1.hProcess, &exitCode);
					if (exitCode != STILL_ACTIVE) {
						LogsUpdate(source::ABPLC, Event::CHILD_PROCESS, result::Terminated, getFormattedTimestamp(), { "message","Child process exited" });

						std::cout << "Child process exited with code: " << exitCode << "\n";
						abplc_processSignal(2);
						break;
					}
					Sleep(1000); // Poll every second
					break;
				case ABPLC_PROCESS_CONTROL_RECONFIG:
					ResetEvent(abplc_startEvent);
					ResetEvent(abplc_endEvent);
					ResetEvent(abplc_ackEvent);
					WaitForSingleObject(pi1.hProcess, INFINITE);

					//CloseHandle(pi1.hProcess);
					//CloseHandle(pi1.hThread);
					ZeroMemory(&pi1, sizeof(PROCESS_INFORMATION));

					cmdLine1s = "IPC_Child_ABPLC.exe" + (string)" ";  // Pass parameters to the child process
					cmdLine1ws.assign(cmdLine1s.begin(), cmdLine1s.end());
					cmdLine1ws.append(ABPLC_SHM_NAME_CONFIG); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(L"1"); // add shared memory operations name and events names config name with id to the arguments of the child
					cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(ABPLC_SHM_NAME_DIAG); // add shared memory diagnostics name to the arguments of the child and default size is 100 KB

					abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX] = ABPLC_PROCESS_CONTROL_START;

					if (!CreateProcess(
						NULL,   // Name of the child process executable
						(LPWSTR)cmdLine1ws.c_str(),           // Command line
						NULL,           // Process handle not inheritable
						NULL,           // Thread handle not inheritable
						FALSE,          // Set handle inheritance to FALSE
						0,              // No creation flags
						NULL,           // Use parent's environment block
						parentDirectory,// Use parent's starting directory
						&si1,            // Pointer to STARTUPINFO structure
						&pi1)) {         // Pointer to PROCESS_INFORMATION structure
						LogsUpdate(source::ABPLC, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Create Process failed" });
						std::cerr << "CreateProcess failed (" << GetLastError() << ")" << std::endl;
						UnmapViewOfFile(abplc_sharedData);
						CloseHandle(abplc_hMapFile);
						UnmapViewOfFile(abplc_sharedDataConfig);
						CloseHandle(abplc_hMapFileConfig);
						delete abplc_diagQueuep;
						return 1;
					}
					LogsUpdate(source::ABPLC, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Running Child Process" });
					WaitForSingleObject(abplc_startEvent, 5000);
					ResetEvent(abplc_startEvent);
					break;

				default:
					std::cerr << "Unsupported Process control flag " << abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX] << std::endl;
					break;
				}

			}
			// Restore the original system timer resolution
			//timeEndPeriod(1);
			SetEvent(abplc_ackEvent);
			ResetEvent(abplc_startEvent);
			ResetEvent(abplc_endEvent);
			ResetEvent(abplc_ackEvent);
			WaitForSingleObject(pi1.hProcess, INFINITE);
			//setDiagToJsonFileTillEnd();
			//t1.detach();

			// Clean up
			delete abplc_diagQueuep;
			CloseHandle(abplc_startEvent);
			CloseHandle(abplc_endEvent);
			CloseHandle(abplc_ackEvent);
			UnmapViewOfFile(abplc_sharedData);
			UnmapViewOfFile(abplc_sharedDataConfig);
			CloseHandle(abplc_hMapFile);
			CloseHandle(abplc_hMapFileConfig);
			CloseHandle(pi1.hProcess);
			CloseHandle(pi1.hThread);

			// Clean up allocated memory
			FreeLibrary(hDLL);

			terminateIndex = true;

			LogsUpdate(source::ABPLC, Event::CHILD_PROCESS, result::Terminated, getFormattedTimestamp(), { "message","Child process exited" });

		}
		break;
		default:
			break;
		}
		if (terminateIndex) {
			break;
		}
	}

	return 0;
}
void abplc_setDataToSharedMemory_fromJson(byte* abplc_sharedDataConfig, json& myJsonTags, json& myJsonOperations) {
	json fullConfig;
	fullConfig["tags"] = myJsonTags;
	fullConfig["operations"] = myJsonOperations;

	std::string jsonString = fullConfig.dump(); // Convert to string
	cout << jsonString << endl;
	if (jsonString.size() > ABPLC_SHM_SIZE_CONFIG) {
		LogsUpdate(source::ABPLC, Event::SHM_STORE, result::FAILURE, getFormattedTimestamp(), { "message","JSON file too large for shared memory" });
		std::cerr << "JSON file too large for shared memory" << std::endl;
		return;
	}
	memcpy(abplc_sharedDataConfig, jsonString.c_str(), jsonString.size() + 1); // +1 for null terminator
	LogsUpdate(source::ABPLC, Event::SHM_STORE, result::SUCCESS, getFormattedTimestamp(), { "message","Setting Data To Shared Memory from Json" });
}
json abplc_getDiagTillEnd() {
	int result = 0;
	json jsonData;
	json fullJsonData;
	while (true) {
		result = abplc_diagQueuep->pop(jsonData);
		// Step 4: Parse the JSON string back to JSON object
		if (result != 0) {
			break;
		}

		// Append new log entry
		fullJsonData.push_back(jsonData);
	}
	LogsUpdate(source::ABPLC, Event::DIAGNOSTICS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Diagnostics" });

	return fullJsonData;

}

int abplc_SHM_updateServersStatusControl(byte abplc_sharedData[], string key, string connectionControl, bool autoReconnect, bool autoReconnectChangeState) {
	json serverStatusControlJsonFull;

	if (S7_GetDIntAt(abplc_sharedData, ABPLC_SHM_DIAG_CONN_CONTROL_SIZE) == 0) {
		string statusJsonString = R"( {"type": "connectionStatusControl", "statuses": {}} )";
		try {
			serverStatusControlJsonFull = json::parse(statusJsonString);
			LogsUpdate(source::ABPLC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Connection Status Control" });

		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::ABPLC, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Connection Status Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	else {
		std::string jsonStringFull(((char*)abplc_sharedData) + ABPLC_SHM_DIAG_CONN_CONTROL, S7_GetDIntAt(abplc_sharedData, ABPLC_SHM_DIAG_CONN_CONTROL_SIZE));
		try {
			LogsUpdate(source::ABPLC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Connection Status Control" });
			serverStatusControlJsonFull = json::parse(jsonStringFull);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::ABPLC, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Connection Status Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}

	json statusJson;
	if (!autoReconnectChangeState) {
		statusJson[key]["connect_control"] = connectionControl;
		statusJson[key]["done"] = false;
	}
	else {
		statusJson[key]["auto_reconnect"] = autoReconnect;
	}
	serverStatusControlJsonFull["statuses"].update(statusJson, true);
	int size = storeJsonInSharedMemory(abplc_sharedData, ABPLC_SHM_DIAG_CONN_CONTROL, serverStatusControlJsonFull, ABPLC_SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
	if (size) {
		S7_SetDIntAt(abplc_sharedData, ABPLC_SHM_DIAG_CONN_CONTROL_SIZE, size);
	}
	return size;
}
int abplc_SHM_updateOperationsExecuteControl(byte abplc_sharedData[], string key, string executeCommand) {
	json operationStatusControlJsonFull;
	if (S7_GetDIntAt(abplc_sharedData, ABPLC_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE) == 0) {
		string statusJsonString = R"( {"type": "execute", "statuses": {}} )";
		try {
			LogsUpdate(source::ABPLC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Operations Execute Control" });
			operationStatusControlJsonFull = json::parse(statusJsonString);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::ABPLC, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Operations Execute Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	else {
		std::string jsonStringFull(((char*)abplc_sharedData) + ABPLC_SHM_DIAG_OP_EXECUTE_CONTROL, S7_GetDIntAt(abplc_sharedData, ABPLC_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE));
		try {
			LogsUpdate(source::ABPLC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Operations Execute Control" });
			operationStatusControlJsonFull = json::parse(jsonStringFull);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::ABPLC, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Operations Execute Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}

	json statusJson;
	statusJson[key]["execute_command"] = executeCommand;
	statusJson[key]["done"] = false;


	operationStatusControlJsonFull["statuses"].update(statusJson, true);
	int size = storeJsonInSharedMemory(abplc_sharedData, ABPLC_SHM_DIAG_OP_EXECUTE_CONTROL, operationStatusControlJsonFull, ABPLC_SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE);
	if (size) {
		S7_SetDIntAt(abplc_sharedData, ABPLC_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE, size);
	}
	return size;
}
string abplc_getValueFromTagPathString(const std::string& TagPath, const std::string& key) {
	// Build the key pattern to search for (e.g., "cpu=")
	std::string keyPattern = key + "=";
	size_t startPos = TagPath.find(keyPattern);

	// If the key is not found, return an empty string
	if (startPos == std::string::npos) {
		return "";
	}

	// Move startPos to the end of the keyPattern to get the start of the value
	startPos += keyPattern.length();
	size_t endPos = TagPath.find('&', startPos);

	// Extract the value substring
	return TagPath.substr(startPos, endPos - startPos);
}
void abplc_myDataIndexCalaculation(json& operations) {
	int myDataIndex_bool = 0;
	int myDataIndex_sint = 0;
	int myDataIndex_int = 0;
	int myDataIndex_dint = 0;
	int myDataIndex_long = 0;
	int myDataIndex_float = 0;
	int myDataIndex_string = 0;
	json tempOperations = operations; // Ensure deep copy



	for (json::iterator it = tempOperations.begin(); it != tempOperations.end(); ++it) {
		int element_size = stoi(abplc_getValueFromTagPathString(abplc_umap_tags[abplc_umap_operations[it.key()].tag_name].path, "elem_size"));
		string type = abplc_getValueFromTagPathString(abplc_umap_tags[abplc_umap_operations[it.key()].tag_name].path, "type");

		switch (element_size)
		{
		case 4: //DATA_TYPE_DINT or DATA_TYPE_REAL

			if (type == "DINT") {
				if (operations.contains(it.key())) {
					abplc_umap_operations[it.key()].myData_index = myDataIndex_dint;
					operations[it.key()]["myData_index"] = myDataIndex_dint;
					myDataIndex_dint = myDataIndex_dint + abplc_umap_operations[it.key()].no_of_addresses;
				}
			}
			else if (type == "REAL") {
				if (operations.contains(it.key())) {
					abplc_umap_operations[it.key()].myData_index = myDataIndex_float;
					operations[it.key()]["myData_index"] = myDataIndex_float;
					myDataIndex_float = myDataIndex_float + abplc_umap_operations[it.key()].no_of_addresses;
				}
			}
			break;
		case ABPLC_DATA_TYPE_INT:
			if (operations.contains(it.key())) {
				abplc_umap_operations[it.key()].myData_index = myDataIndex_int;
				operations[it.key()]["myData_index"] = myDataIndex_int;
				myDataIndex_int = myDataIndex_int + abplc_umap_operations[it.key()].no_of_addresses;
			}
			break;
		case ABPLC_DATA_TYPE_LONGLONG:
			if (operations.contains(it.key())) {
				abplc_umap_operations[it.key()].myData_index = myDataIndex_long;
				operations[it.key()]["myData_index"] = myDataIndex_long;
				myDataIndex_long = myDataIndex_long + abplc_umap_operations[it.key()].no_of_addresses;
			}
			break;
		case 1: //DATA_TYPE_BIT or DATA_TYPE_SINT
			if (type == "BOOL") {
				if (operations.contains(it.key())) {
					abplc_umap_operations[it.key()].myData_index = myDataIndex_bool;
					operations[it.key()]["myData_index"] = myDataIndex_bool;
					myDataIndex_bool = myDataIndex_bool + abplc_umap_operations[it.key()].no_of_addresses;
				}
			}
			else if (type == "SINT") {
				if (operations.contains(it.key())) {
					abplc_umap_operations[it.key()].myData_index = myDataIndex_sint;
					operations[it.key()]["myData_index"] = myDataIndex_sint;
					myDataIndex_sint = myDataIndex_sint + abplc_umap_operations[it.key()].no_of_addresses;
				}
			}
			break;
		case ABPLC_DATA_TYPE_STRING:
			if (operations.contains(it.key())) {
				abplc_umap_operations[it.key()].myData_index = myDataIndex_string;
				operations[it.key()]["myData_index"] = myDataIndex_string;
				myDataIndex_string = myDataIndex_string + abplc_umap_operations[it.key()].no_of_addresses;
			}
			break;
		default:
			break;
		}
	}
}
int abplc_getPLCDataTypefromTagData(int element_size, string type) {

	switch (element_size)
	{
	case 4: //DATA_TYPE_DINT or DATA_TYPE_REAL

		if (type == "DINT") {
			return ABPLC_PLC_DATA_TYPE_DINT;
		}
		else if (type == "REAL") {
			return ABPLC_PLC_DATA_TYPE_REAL;
		}
		break;
	case ABPLC_DATA_TYPE_INT:
		return ABPLC_PLC_DATA_TYPE_INT;
		break;
	case ABPLC_DATA_TYPE_LONGLONG:
		return ABPLC_PLC_DATA_TYPE_LONGLONG;
		break;
	case 1: //ABPLC_DATA_TYPE_BIT or ABPLC_DATA_TYPE_SINT
		if (type == "BOOL") {
			return ABPLC_PLC_DATA_TYPE_BIT;
		}
		else if (type == "SINT") {
			return ABPLC_PLC_DATA_TYPE_BYTE;
		}
		break;
	case ABPLC_DATA_TYPE_STRING:
		return ABPLC_PLC_DATA_TYPE_STRING;
		break;
	default:
		break;
	}
	return 2;
}

int abplc_datamapping_metadata_to_config_umap(const json& data) {
	json j = data;
	abplc_umap_datamapping[j["id"]].id = j["id"];
	abplc_umap_datamapping[j["id"]].operation_key = j["operation_key"];
	abplc_umap_datamapping[j["id"]].index = j["index"];
	abplc_umap_datamapping[j["id"]].byte_offset = j["byte_offset"];
	abplc_umap_datamapping[j["id"]].bit_offset = j["bit_offset"];
	abplc_umap_datamapping[j["id"]].tag_key = j["tag_key"];
	abplc_umap_datamapping[j["id"]].TagDataType = getDataTypeForKey(j["tag_key"]);
	int operation_tag_length = data_length_from_data_type(abplc_umap_datamapping[j["id"]].TagDataType);
	abplc_umap_datamapping[j["id"]].offset = abplc_calculate_operation_mapping_memory_offset(j["index"], j["byte_offset"], j["bit_offset"], operation_tag_length);
	return 0;
}

int abplc_umap_operation_data_mapping_config_add(const json& data)
{
	LogsUpdate(source::ABPLC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding operation data mapping" });

	json j = data;
	j["sync"] = 0;
	abplc_umap_operation_datamapping_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int abplc_umap_operation_data_mapping_config_delete(const json& data)
{
	LogsUpdate(source::ABPLC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete operation data mapping" });
	json j = data;
	abplc_umap_operation_datamapping_config_metadata.erase(j["id"].get<string>());
	return 0;
}
json abplc_umap_operation_data_mapping_config_get(const json& data)
{
	LogsUpdate(source::ABPLC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting operation data mapping" });
	json j = data;
	json config(json::value_t::object);
	config = abplc_umap_operation_datamapping_config_metadata[j["id"].get<string>()];
	return config;
}
json abplc_umap_operation_data_mapping_config_get_all()
{
	LogsUpdate(source::ABPLC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all operation data mapping" });
	json configs(json::value_t::array);
	for (const auto& key_operationDataMapping : abplc_umap_operation_datamapping_config_metadata) {
		configs.push_back(key_operationDataMapping.second);
	}
	//if (abplc_umap_operation_datamapping_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int abplc_umap_operation_data_mapping_config_delete_all()
{
	LogsUpdate(source::ABPLC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all operation data mapping" });
	abplc_umap_operation_datamapping_config_metadata.clear();
	return 0;
}
int abplc_umap_operation_config_add(const json& data)
{
	LogsUpdate(source::ABPLC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding operation" });
	json j = data;
	j["sync"] = 0;
	abplc_umap_operation_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int abplc_umap_operation_config_delete(const json& data)
{
	LogsUpdate(source::ABPLC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete operation" });
	json j = data;
	abplc_umap_operation_config_metadata.erase(j["id"].get<string>());
	vector<string> correspondingOpsDataMappingKeys;
	for (const auto& key_operationDataMapping : abplc_umap_operation_datamapping_config_metadata) {
		if (key_operationDataMapping.second["operation_key"] == j["id"].get<string>()) {
			correspondingOpsDataMappingKeys.push_back(key_operationDataMapping.first);
		}
	}
	if (correspondingOpsDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingOpsDataMappingKeys.size(); i++) {
			json temp;
			temp["id"] = correspondingOpsDataMappingKeys[i];
			abplc_umap_operation_data_mapping_config_delete(temp);
		}
	}
	return 0;
}
json abplc_umap_operation_config_get(const json& data)
{
	LogsUpdate(source::ABPLC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting operation" });
	json j = data;
	json config(json::value_t::object);
	config = abplc_umap_operation_config_metadata[j["id"].get<string>()];
	return config;
}
json abplc_umap_operation_config_get_all()
{
	LogsUpdate(source::ABPLC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all operations" });
	json configs(json::value_t::array);
	for (const auto& key_operation : abplc_umap_operation_config_metadata) {
		configs.push_back(key_operation.second);
	}
	//if (abplc_umap_operation_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int abplc_umap_operation_config_delete_all()
{
	LogsUpdate(source::ABPLC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all operations" });
	int result = 0;
	abplc_umap_operation_config_metadata.clear();
	result |= abplc_umap_operation_data_mapping_config_delete_all();
	return result;
}
int abplc_umap_tag_config_add(const json& data)
{
	LogsUpdate(source::ABPLC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding tag" });
	json j = data;
	j["sync"] = 0;
	abplc_umap_tag_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int abplc_umap_tag_config_delete(const json& data)
{
	LogsUpdate(source::ABPLC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete tag" });
	json j = data;
	abplc_umap_tag_config_metadata.erase(j["id"].get<string>());
	vector<string> correspondingOpsKeys;
	for (const auto& key_operation : abplc_umap_operation_config_metadata) {
		if (key_operation.second["tag_name"] == j["id"].get<string>()) {
			correspondingOpsKeys.push_back(key_operation.first);
		}
	}
	if (correspondingOpsKeys.size() > 0) {
		for (int i = 0; i < correspondingOpsKeys.size(); i++) {
			json temp;
			temp["id"] = correspondingOpsKeys[i];
			abplc_umap_operation_config_delete(temp);
		}
	}
	return 0;
}
json abplc_umap_tag_config_get(const json& data)
{
	LogsUpdate(source::ABPLC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting tag" });
	json j = data;
	json config(json::value_t::object);
	config = abplc_umap_tag_config_metadata[j["id"].get<string>()];
	return config;
}
json abplc_umap_tag_config_get_all() 
{
	LogsUpdate(source::ABPLC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all tags" });
	json configs(json::value_t::array);
	for (const auto& key_tag : abplc_umap_tag_config_metadata) {
		configs.push_back(key_tag.second);
	}
	//if (abplc_umap_tag_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int abplc_umap_tag_config_delete_all()
{
	LogsUpdate(source::ABPLC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all tags" });
	int result = 0;
	abplc_umap_tag_config_metadata.clear();
	result |= abplc_umap_operation_config_delete_all();
	return result;
}
int abplc_umap_server_config_add(const json& data)
{
	LogsUpdate(source::ABPLC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding server" });
	json j = data;
	j["sync"] = 0;
	abplc_umap_server_config_metadata[j["server_name"].get<string>()] = j;
	return 0;
}
int abplc_umap_server_config_delete(const json& data)
{
	LogsUpdate(source::ABPLC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete server" });
	json j = data;
	abplc_umap_server_config_metadata.erase(j["server_name"].get<string>());
	vector<string> correspondingTagsKeys;
	for (const auto& key_tag : abplc_umap_tag_config_metadata) {
		if (key_tag.second["server_name"] == j["server_name"].get<string>()) {
			correspondingTagsKeys.push_back(key_tag.first);
		}
	}
	if (correspondingTagsKeys.size() > 0) {
		for (int i = 0; i < correspondingTagsKeys.size(); i++) {
			json temp;
			temp["id"] = correspondingTagsKeys[i];
			abplc_umap_tag_config_delete(temp);
		}
	}
	return 0;
}
json abplc_umap_server_config_get(const json& data)
{
	LogsUpdate(source::ABPLC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting server" });
	json j = data;
	json config(json::value_t::object);
	config = abplc_umap_server_config_metadata[j["server_name"].get<string>()];
	return config;
}
json abplc_umap_server_config_get_all()
{
	LogsUpdate(source::ABPLC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all servers" });
	json configs(json::value_t::array);
	for (const auto& key_server : abplc_umap_server_config_metadata) {
		configs.push_back(key_server.second);
	}
	//if (abplc_umap_server_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int abplc_umap_server_config_delete_all()
{
	LogsUpdate(source::ABPLC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all servers" });
	int result = 0;
	abplc_umap_server_config_metadata.clear();
	result |= abplc_umap_tag_config_delete_all();
	return result;
}
int abplc_save_all_configs(const json& data) {
	json j = data;
	string path = j["path"].get<string>();

	std::ifstream logFileRead(path);
	if (logFileRead.good()) {
		industrial_comm_config.clear();
		logFileRead >> industrial_comm_config;
		logFileRead.close();
	}

	industrial_comm_config["industrial_communications"]["ABPLC"]["servers"] = abplc_umap_server_config_metadata;
	industrial_comm_config["industrial_communications"]["ABPLC"]["tags"] = abplc_umap_tag_config_metadata;
	industrial_comm_config["industrial_communications"]["ABPLC"]["operations"] = abplc_umap_operation_config_metadata;
	industrial_comm_config["industrial_communications"]["ABPLC"]["operations_data_mapping"] = abplc_umap_operation_datamapping_config_metadata;
	// Write updated log data back to file
	std::ofstream logFile(path);
	if (logFile.is_open()) {
		logFile << industrial_comm_config.dump(4); // Indent with 4 spaces for readability
		logFile.close();
	}
	else {
		LogsUpdate(source::ABPLC, Event::CONFIG_SAVE, result::FAILURE, getFormattedTimestamp(), { "message","save all configs fail - Unable to open log file from parent" });
		std::cerr << "Unable to open log file from parent." << std::endl;
		return -1;
	}
	LogsUpdate(source::ABPLC, Event::CONFIG_SAVE, result::SUCCESS, getFormattedTimestamp(), { "message","save all configs" });

	return 0;
}
int abplc_load_all_configs(const json& data) {
	json j = data;
	string path = j["path"].get<string>();


	std::ifstream logFileRead(path);
	if (logFileRead.good()) {
		industrial_comm_config.clear();
		logFileRead >> industrial_comm_config;
		logFileRead.close();
	}
	else {
		LogsUpdate(source::ABPLC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - Unable to open log file from parent" });
		std::cerr << "Unable to open log file from parent." << std::endl;
		return -1;
	}

	//check existance of all keys
	if (!industrial_comm_config.contains("industrial_communications")) {
		LogsUpdate(source::ABPLC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain industrial_communications key" });
		std::cerr << "file doesn't contain industrial_communications key" << std::endl;
		return -1;
	}
	if (!industrial_comm_config["industrial_communications"].contains("ABPLC")) {
		LogsUpdate(source::ABPLC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain ABPLC key indside the industrial_communications key" });
		std::cerr << "file doesn't contain ABPLC key indside the industrial_communications key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["ABPLC"].contains("servers")) {
		LogsUpdate(source::ABPLC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain ABPLC-servers key" });
		std::cerr << "file doesn't contain ABPLC-servers key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["ABPLC"].contains("tags")) {
		LogsUpdate(source::ABPLC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain ABPLC-tags key" });
		std::cerr << "file doesn't contain ABPLC-tags key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["ABPLC"].contains("operations")) {
		LogsUpdate(source::ABPLC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain ABPLC-operations key" });
		std::cerr << "file doesn't contain ABPLC-operations key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["ABPLC"].contains("operations_data_mapping")) {
		LogsUpdate(source::ABPLC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain ABPLC-operations_data_mapping key" });
		std::cerr << "file doesn't contain ABPLC-operations_data_mapping key" << std::endl;
		return -1;
	}

	//clear the old meta data
	abplc_umap_server_config_metadata.clear();
	abplc_umap_tag_config_metadata.clear();
	abplc_umap_operation_config_metadata.clear();
	abplc_umap_operation_datamapping_config_metadata.clear();
	//load meta data
	abplc_umap_server_config_metadata = industrial_comm_config["industrial_communications"]["ABPLC"]["servers"];
	abplc_umap_tag_config_metadata = industrial_comm_config["industrial_communications"]["ABPLC"]["tags"];
	abplc_umap_operation_config_metadata = industrial_comm_config["industrial_communications"]["ABPLC"]["operations"];
	abplc_umap_operation_datamapping_config_metadata = industrial_comm_config["industrial_communications"]["ABPLC"]["operations_data_mapping"];
	LogsUpdate(source::ABPLC, Event::CONFIG_LOAD, result::SUCCESS, getFormattedTimestamp(), { "message","load all configs" });

	return 0;
}


///////
json abplc_umaps_configs_get_all_metadata()
{
	json configs(json::value_t::object);
	configs["servers"] = abplc_umap_server_config_get_all();
	configs["tags"] = abplc_umap_tag_config_get_all();
	configs["operations"] = abplc_umap_operation_config_get_all();
	configs["operations_data_mapping"] = abplc_umap_operation_data_mapping_config_get_all();
	LogsUpdate(source::ABPLC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all metadata" });

	return configs;
}
json abplc_umaps_configs_get_all()
{
	json configs(json::value_t::object);
	configs = industrial_comm_config["industrial_communications"]["ABPLC"];
	LogsUpdate(source::ABPLC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all data" });

	return configs;
}
string abplc_umap_operation_read_value(const json& data) {
	json j = data;
	string operationKey = j["id"];
	if (!abplc_umap_operations.count(operationKey)) {
		LogsUpdate(source::ABPLC, Event::READ_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		return "";
	}
	typedef union Multi {
		byte byte_val;
		int32_t int32_val;
		long long longlong_val;
		int16_t int16_val;
		int int_val;
		float float_val;
	} multi_t;
	string Value_str[100];
	multi_t Value[100] = { 0 };

	int element_size = stoi(abplc_getValueFromTagPathString(abplc_umap_tags[abplc_umap_operations[operationKey].tag_name].path, "elem_size"));
	string type = abplc_getValueFromTagPathString(abplc_umap_tags[abplc_umap_operations[operationKey].tag_name].path, "type");
	int data_type = abplc_getPLCDataTypefromTagData(element_size, type);

	//read
	S7_SetDIntAt(abplc_sharedData, ABPLC_SHM_INDEX_START_INDEX, abplc_umap_operations[operationKey].myData_index); // index
	S7_SetByteAt(abplc_sharedData, ABPLC_SHM_DATA_TYPE_START_INDEX, data_type); // data type
	S7_SetByteAt(abplc_sharedData, ABPLC_SHM_RW_START_INDEX, READ); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(abplc_sharedData, ABPLC_SHM_NO_OF_VALUES_START_INDEX, abplc_umap_operations[operationKey].no_of_addresses); // no of values
	string singleValue;
	SetEvent(abplc_ackEvent);
	WaitForSingleObject(abplc_endEvent, INFINITE);
	ResetEvent(abplc_endEvent);
	for (int i = 0; i < abplc_umap_operations[operationKey].no_of_addresses; i++)
	{
		switch (data_type)
		{
		case ABPLC_PLC_DATA_TYPE_BIT:
			Value[i].int_val = S7_GetIntAt(abplc_sharedData, ABPLC_SHM_VALUE_START_INDEX + (i * 2));
			singleValue = to_string(Value[i].int_val);
			break;
		case ABPLC_PLC_DATA_TYPE_BYTE:
			Value[i].byte_val = S7_GetByteAt(abplc_sharedData, ABPLC_SHM_VALUE_START_INDEX + i);
			singleValue = to_string(Value[i].byte_val);
			break;
		case ABPLC_PLC_DATA_TYPE_INT:
			Value[i].int16_val = S7_GetIntAt(abplc_sharedData, ABPLC_SHM_VALUE_START_INDEX + (i * 2));
			singleValue = to_string(Value[i].int16_val);
			break;
		case ABPLC_PLC_DATA_TYPE_DINT:
			Value[i].int32_val = S7_GetDIntAt(abplc_sharedData, ABPLC_SHM_VALUE_START_INDEX + (i * 4));
			singleValue = to_string(Value[i].int32_val);
			break;
		case ABPLC_PLC_DATA_TYPE_LONGLONG:
			Value[i].longlong_val = S7_GetLIntAt(abplc_sharedData, ABPLC_SHM_VALUE_START_INDEX + (i * 8));
			singleValue = to_string(Value[i].longlong_val);
			break;
		case ABPLC_PLC_DATA_TYPE_REAL:
			Value[i].float_val = S7_GetRealAt(abplc_sharedData, ABPLC_SHM_VALUE_START_INDEX + (i * 4));
			singleValue = to_string(Value[i].float_val);
			break;
		case ABPLC_PLC_DATA_TYPE_STRING:
		{
			int string_length = S7_GetDIntAt(abplc_sharedData, ABPLC_SHM_VALUE_START_INDEX + (i * 114));
			Value_str[i] = "";
			for (int j = 0; j < string_length; j++) {
				Value_str[i] += S7_GetByteAt(abplc_sharedData, ABPLC_SHM_VALUE_START_INDEX + (i * 114) + 4 + j);
			}
			singleValue = Value_str[i];
		}
		break;
		default:
			break;
		}
	}
	LogsUpdate(source::ABPLC, Event::READ_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Read Operation" });
	return singleValue;
}
int abplc_umap_operation_write_value(const json& data) {
	json j = data;
	string operationKey = j["id"];
	if (!abplc_umap_operations.count(operationKey)) {
		LogsUpdate(source::ABPLC, Event::WRITE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		return -1;
	}
	typedef union Multi {
		byte byte_val;
		int32_t int32_val;
		long long longlong_val;
		int16_t int16_val;
		int int_val;
		float float_val;
	} multi_t;
	string Value_str[100];
	multi_t Value[100] = { 0 };

	int element_size = stoi(abplc_getValueFromTagPathString(abplc_umap_tags[abplc_umap_operations[operationKey].tag_name].path, "elem_size"));
	string type = abplc_getValueFromTagPathString(abplc_umap_tags[abplc_umap_operations[operationKey].tag_name].path, "type");
	int data_type = abplc_getPLCDataTypefromTagData(element_size, type);


	S7_SetDIntAt(abplc_sharedData, ABPLC_SHM_INDEX_START_INDEX, abplc_umap_operations[operationKey].myData_index); // index
	S7_SetByteAt(abplc_sharedData, ABPLC_SHM_DATA_TYPE_START_INDEX, data_type); // data type
	S7_SetByteAt(abplc_sharedData, ABPLC_SHM_RW_START_INDEX, WRITE); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(abplc_sharedData, ABPLC_SHM_NO_OF_VALUES_START_INDEX, abplc_umap_operations[operationKey].no_of_addresses); // no of values

	for (int i = 0; i < abplc_umap_operations[operationKey].no_of_addresses; i++)
	{
		switch (data_type)
		{
		case ABPLC_PLC_DATA_TYPE_BYTE:
		{
			Value[i].byte_val = j["value"];
			S7_SetByteAt(abplc_sharedData, ABPLC_SHM_VALUE_START_INDEX + i, Value[i].byte_val);
		}
		break;
		case ABPLC_PLC_DATA_TYPE_INT:
		{
			Value[i].int16_val = j["value"];
			S7_SetIntAt(abplc_sharedData, ABPLC_SHM_VALUE_START_INDEX + (i * 2), Value[i].int16_val);
		}
		break;
		case ABPLC_PLC_DATA_TYPE_BIT:
		{
			Value[i].int_val = j["value"];
			S7_SetIntAt(abplc_sharedData, ABPLC_SHM_VALUE_START_INDEX + (i * 2), Value[i].int_val);
		}
		break;
		case ABPLC_PLC_DATA_TYPE_DINT:
		{
			Value[i].int32_val = j["value"];
			S7_SetDIntAt(abplc_sharedData, ABPLC_SHM_VALUE_START_INDEX + (i * 4), Value[i].int32_val);
		}
		break;
		case ABPLC_PLC_DATA_TYPE_LONGLONG:
		{
			Value[i].longlong_val = j["value"];
			S7_SetLIntAt(abplc_sharedData, ABPLC_SHM_VALUE_START_INDEX + (i * 8), Value[i].longlong_val);
		}
		break;
		case ABPLC_PLC_DATA_TYPE_STRING:
		{
			string tempS = j["value"].get<std::string>();
			Value_str[i] = tempS;

			int string_length = (Value_str[i]).length();
			S7_SetDIntAt(abplc_sharedData, ABPLC_SHM_VALUE_START_INDEX + (i * 114), string_length);

			// Set the DATA array (starting from offset 2)
			for (int j = 0; j < string_length; j++) {
				S7_SetByteAt(abplc_sharedData, ABPLC_SHM_VALUE_START_INDEX + (i * 114) + 4 + j, (Value_str[i])[j]);
			}
		}
		break;
		case ABPLC_PLC_DATA_TYPE_REAL:
		{
			Value[i].float_val = j["value"];
			S7_SetRealAt(abplc_sharedData, ABPLC_SHM_VALUE_START_INDEX + (i * 4), Value[i].float_val);
		}
		break;
		default:
			break;
		}
	}
	SetEvent(abplc_ackEvent);
	WaitForSingleObject(abplc_endEvent, 5000);
	ResetEvent(abplc_endEvent);
	LogsUpdate(source::ABPLC, Event::WRITE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Write Operation" });

	return 0;

}
json abplc_diagnostics_get_all()
{
	json configs(json::value_t::array);
	configs = abplc_getDiagTillEnd();
	return configs;
}
int abplc_metadata_maps_to_child() {

	if (abplc_umap_tag_config_metadata.size() == 0 || abplc_umap_server_config_metadata.size() == 0 || abplc_umap_operation_config_metadata.size() == 0) {
		LogsUpdate(source::ABPLC, Event::SHM_STORE, result::FAILURE, getFormattedTimestamp(), { "message","metadata maps to child fail - metadata size is empty" });
		return -1;
	}
	json myJsonTags, myJsonOperations;
	vector<string> tagKeys, serverKeys, operationKeys, OperationDataMappingKeys;
	for (const auto& key_tag : abplc_umap_tag_config_metadata) {
		myJsonTags[key_tag.first]["tag"]["full_tag_name"]["enable"] = key_tag.second["full_tag_name_enable"];
		myJsonTags[key_tag.first]["tag"]["full_tag_name"]["tag_name"] = key_tag.second["full_tag_name"];
		myJsonTags[key_tag.first]["tag"]["location"] = key_tag.second["tag_location"];
		myJsonTags[key_tag.first]["tag"]["slot"] = to_string(key_tag.second["tag_slot"]);
		myJsonTags[key_tag.first]["tag"]["type"] = key_tag.second["tag_type"];
		myJsonTags[key_tag.first]["tag"]["array_name"] = key_tag.second["tag_array_name"];
		myJsonTags[key_tag.first]["tag"]["array_index"] = to_string(key_tag.second["tag_array_index"]);
		myJsonTags[key_tag.first]["type"] = key_tag.second["data_type"];
		myJsonTags[key_tag.first]["element_size"] = to_string(key_tag.second["element_size"]);
		myJsonTags[key_tag.first]["element_count"] = to_string(key_tag.second["element_count"]);
		myJsonTags[key_tag.first]["creating_timout_ms"] = key_tag.second["creating_timout_ms"];
		myJsonTags[key_tag.first]["mandatory"] = key_tag.second["mandatory"];
		myJsonTags[key_tag.first]["auto_reconnect"] = key_tag.second["auto_reconnect"];
		tagKeys.push_back(key_tag.first);
		for (const auto& key_server : abplc_umap_server_config_metadata) {
			if (key_server.first == key_tag.second["server_name"]) {
				myJsonTags[key_tag.first]["protocol"] = key_server.second["protocol"];
				myJsonTags[key_tag.first]["ip"] = key_server.second["ip"];
				myJsonTags[key_tag.first]["cpu_path"]["backplane"] = to_string(key_server.second["cpu_backplane"]);
				myJsonTags[key_tag.first]["cpu_path"]["slot"] = to_string(key_server.second["cpu_slot"]);
				myJsonTags[key_tag.first]["cpu_type"] = key_server.second["cpu_type"];
				serverKeys.push_back(key_server.first);
				break;
			}
		}

	}

	for (const auto& key_operation : abplc_umap_operation_config_metadata) {
		myJsonOperations[key_operation.first]["tag_name"] = key_operation.second["tag_name"];
		myJsonOperations[key_operation.first]["operation_type"] = key_operation.second["operation_type"];
		myJsonOperations[key_operation.first]["operation_mode"] = key_operation.second["operation_mode"];
		myJsonOperations[key_operation.first]["on_write_new_value"] = key_operation.second["on_write_new_value"];
		myJsonOperations[key_operation.first]["cyclic_time"] = key_operation.second["cyclic_time"];
		myJsonOperations[key_operation.first]["on_change_bool_index"] = key_operation.second["on_change_bool_index"];
		myJsonOperations[key_operation.first]["timout_ms"] = key_operation.second["timout_ms"];
		operationKeys.push_back(key_operation.first);

	}


	for (json::iterator it = myJsonTags.begin(); it != myJsonTags.end(); ++it) {
		if ((*it)["tag"]["full_tag_name"]["enable"] == true) {
			abplc_umap_tags[it.key()].path = "protocol=" + string((*it)["protocol"])
				+ "&gateway=" + string((*it)["ip"])
				+ "&path=" + string((*it)["cpu_path"]["backplane"]) + "," + string((*it)["cpu_path"]["slot"])
				+ "&cpu=" + string((*it)["cpu_type"])
				+ "&name=" + string((*it)["tag"]["full_tag_name"]["tag_name"])
				+ "&elem_size=" + string((*it)["element_size"])
				+ "&type=" + string((*it)["type"])
				+ "&elem_count=" + string((*it)["element_count"]);
			abplc_umap_tags[it.key()].creating_timout_ms = (*it)["creating_timout_ms"];
			abplc_umap_tags[it.key()].mandatory = (*it)["mandatory"];
			abplc_umap_tags[it.key()].auto_reconnect = (*it)["auto_reconnect"];
		}
		else {
			abplc_umap_tags[it.key()].path = "protocol=" + string((*it)["protocol"])
				+ "&gateway=" + string((*it)["ip"])
				+ "&path=" + string((*it)["cpu_path"]["backplane"]) + "," + string((*it)["cpu_path"]["slot"])
				+ "&cpu=" + string((*it)["cpu_type"])
				+ "&name=" + string((*it)["tag"]["location"]) + ":" + string((*it)["tag"]["slot"]) + ":" + string((*it)["tag"]["type"]) + "." + string((*it)["tag"]["array_name"]) + "[" + string((*it)["tag"]["array_index"]) + "]"
				+ "&elem_size=" + string((*it)["element_size"])
				+ "&type=" + string((*it)["type"])
				+ "&elem_count=" + string((*it)["element_count"]);
			abplc_umap_tags[it.key()].creating_timout_ms = (*it)["creating_timout_ms"];
			abplc_umap_tags[it.key()].mandatory = (*it)["mandatory"];
			abplc_umap_tags[it.key()].auto_reconnect = (*it)["auto_reconnect"];

		}
	}
	for (json::iterator it = myJsonOperations.begin(); it != myJsonOperations.end(); ++it) {

		abplc_umap_operations[it.key()].tag_name = (*it)["tag_name"];
		abplc_umap_operations[it.key()].operation_type = (*it)["operation_type"];
		abplc_umap_operations[it.key()].operation_mode = (*it)["operation_mode"];
		//abplc_umap_operations[it.key()].myData_index = (*it)["myData_index"];
		abplc_umap_operations[it.key()].timout_ms = (*it)["timout_ms"];
		abplc_umap_operations[it.key()].cyclic_time = (*it)["cyclic_time"];
		abplc_umap_operations[it.key()].on_change_bool_index = (*it)["on_change_bool_index"];
		abplc_umap_operations[it.key()].on_write_new_value = (*it)["on_write_new_value"];
		abplc_umap_operations[it.key()].data_size = stoi(abplc_getValueFromTagPathString(abplc_umap_tags[(*it)["tag_name"]].path, "elem_size"));
		abplc_umap_operations[it.key()].no_of_addresses = stoi(abplc_getValueFromTagPathString(abplc_umap_tags[(*it)["tag_name"]].path, "elem_count"));
	}
	abplc_myDataIndexCalaculation(myJsonOperations);
	abplc_setDataToSharedMemory_fromJson(abplc_sharedDataConfig, myJsonTags, myJsonOperations);
	for (const auto& key_operationDataMapping : abplc_umap_operation_datamapping_config_metadata) {
		abplc_datamapping_metadata_to_config_umap(key_operationDataMapping.second);
		OperationDataMappingKeys.push_back(key_operationDataMapping.first);
	}
	if (tagKeys.size()) {
		for (int i = 0; i < tagKeys.size(); i++)
		{
			if (abplc_umap_tag_config_metadata.count(tagKeys[i])) {
				abplc_umap_tag_config_metadata[tagKeys[i]]["sync"] = 1;
			}
		}
	}
	if (serverKeys.size()) {
		for (int i = 0; i < serverKeys.size(); i++)
		{
			if (abplc_umap_server_config_metadata.count(serverKeys[i])) {
				abplc_umap_server_config_metadata[serverKeys[i]]["sync"] = 1;
			}
		}
	}
	if (operationKeys.size()) {
		for (int i = 0; i < operationKeys.size(); i++)
		{
			if (abplc_umap_operation_config_metadata.count(operationKeys[i])) {
				abplc_umap_operation_config_metadata[operationKeys[i]]["sync"] = 1;
			}
		}
	}
	if (OperationDataMappingKeys.size()) {
		for (int i = 0; i < OperationDataMappingKeys.size(); i++)
		{
			if (abplc_umap_operation_datamapping_config_metadata.count(OperationDataMappingKeys[i])) {
				abplc_umap_operation_datamapping_config_metadata[OperationDataMappingKeys[i]]["sync"] = 1;
			}
		}
	}
	LogsUpdate(source::ABPLC, Event::SHM_STORE, result::SUCCESS, getFormattedTimestamp(), { "message","metadata maps to child" });

	return 0;
}

int abplc_read_to_tag(byte abplc_sharedData[], string operation_key) {

	if (!abplc_umap_operations.count(operation_key)) {
		LogsUpdate(source::ABPLC, Event::READ_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		cerr << "opearation key not exist !" << endl;
		return -1;
	}
	vector <string> correspondingDataMappingKeys;
	for (const auto& key_DataMapping : abplc_umap_datamapping) {
		if (key_DataMapping.second.operation_key == operation_key) {
			correspondingDataMappingKeys.push_back(key_DataMapping.first);
		}
	}

	int element_size = stoi(abplc_getValueFromTagPathString(abplc_umap_tags[abplc_umap_operations[operation_key].tag_name].path, "elem_size"));
	string type = abplc_getValueFromTagPathString(abplc_umap_tags[abplc_umap_operations[operation_key].tag_name].path, "type");
	int data_type = abplc_getPLCDataTypefromTagData(element_size, type);
	S7_SetDIntAt(abplc_sharedData, ABPLC_SHM_INDEX_START_INDEX, abplc_umap_operations[operation_key].myData_index); // index
	S7_SetByteAt(abplc_sharedData, ABPLC_SHM_DATA_TYPE_START_INDEX, data_type); // data type
	S7_SetByteAt(abplc_sharedData, ABPLC_SHM_RW_START_INDEX, READ); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(abplc_sharedData, ABPLC_SHM_NO_OF_VALUES_START_INDEX, abplc_umap_operations[operation_key].no_of_addresses); // no of values

	SetEvent(abplc_ackEvent);
	WaitForSingleObject(abplc_endEvent, INFINITE);
	ResetEvent(abplc_endEvent);

	if (correspondingDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingDataMappingKeys.size(); i++) {
			switch (abplc_umap_datamapping[correspondingDataMappingKeys[i]].TagDataType)
			{
			case TagDataType::BYTE_TYPE:
				globalByteTags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetByteAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::SINT_TYPE:
				globalSIntTags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetSIntAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::BOOL_TYPE:
			{
				int byte_sub_offset = static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset);
				int bit_sub_offset = static_cast<int>(round((abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset - byte_sub_offset) * 10));
				globalBoolTags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = (S7_GetIntAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset)) >> bit_sub_offset) & 1;
			}
			break;
			case TagDataType::INT_TYPE:
				globalInt16Tags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetIntAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::INT32_TYPE:
				globalInt32Tags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetDIntAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::INT64_TYPE:
				globalInt64Tags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetLIntAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::FLOAT_TYPE:
				globalFloatTags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetRealAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::WORD_TYPE:
				globalWordTags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetUIntAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;

			case TagDataType::STRING_TYPE:
			{
				string Value_str;
				int string_length = S7_GetDIntAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				Value_str = "";
				for (int j = 0; j < string_length; j++) {
					Value_str += S7_GetByteAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset + 4 + j));
				}
				globalStringTags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = Value_str;
			}
			break;
			default:
				break;
			}
		}
	}
	LogsUpdate(source::ABPLC, Event::READ_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Read Operation" });
	return 0;
}
int abplc_write_to_tag(byte abplc_sharedData[], string operation_key) {

	if (!abplc_umap_operations.count(operation_key)) {
		LogsUpdate(source::ABPLC, Event::WRITE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		cerr << "opearation key not exist !" << endl;
		return -1;
	}

	vector<string> correspondingDataMappingKeys;
	for (const auto& key_operationDataMapping : abplc_umap_operation_datamapping_config_metadata) {
		if (key_operationDataMapping.second["operation_key"] == operation_key) {
			correspondingDataMappingKeys.push_back(key_operationDataMapping.first);
		}
	}

	int element_size = stoi(abplc_getValueFromTagPathString(abplc_umap_tags[abplc_umap_operations[operation_key].tag_name].path, "elem_size"));
	string type = abplc_getValueFromTagPathString(abplc_umap_tags[abplc_umap_operations[operation_key].tag_name].path, "type");
	int data_type = abplc_getPLCDataTypefromTagData(element_size, type);
	S7_SetDIntAt(abplc_sharedData, ABPLC_SHM_INDEX_START_INDEX, abplc_umap_operations[operation_key].myData_index); // index
	S7_SetByteAt(abplc_sharedData, ABPLC_SHM_DATA_TYPE_START_INDEX, data_type); // data type
	S7_SetByteAt(abplc_sharedData, ABPLC_SHM_RW_START_INDEX, WRITE); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(abplc_sharedData, ABPLC_SHM_NO_OF_VALUES_START_INDEX, abplc_umap_operations[operation_key].no_of_addresses); // no of values

	if (correspondingDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingDataMappingKeys.size(); i++) {
			switch (abplc_umap_datamapping[correspondingDataMappingKeys[i]].TagDataType)
			{
			case TagDataType::BYTE_TYPE:
				S7_SetByteAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalByteTags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::SINT_TYPE:
				S7_SetSIntAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalSIntTags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::BOOL_TYPE:
			{
				int byte_sub_offset = static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset);
				int bit_sub_offset = static_cast<int>(round((abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset - byte_sub_offset) * 10));
				S7_SetBitAt(abplc_sharedData, byte_sub_offset, bit_sub_offset, globalBoolTags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
			}
			break;
			case TagDataType::INT_TYPE:
				S7_SetIntAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt16Tags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::WORD_TYPE:
				S7_SetUIntAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalWordTags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::INT32_TYPE:
				S7_SetDIntAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt32Tags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::INT64_TYPE:
				S7_SetLIntAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt64Tags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::FLOAT_TYPE:
				S7_SetRealAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalFloatTags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::STRING_TYPE:
			{
				int string_length = globalStringTags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key].length();
				S7_SetDIntAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset), string_length);
				for (int j = 0; j < string_length; j++) {
					S7_SetByteAt(abplc_sharedData, static_cast<int>(abplc_umap_datamapping[correspondingDataMappingKeys[i]].offset + 4 + j), globalStringTags[abplc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key][j]);
				}
			}
			break;
			default:
				break;
			}
		}
	}
	SetEvent(abplc_ackEvent);
	WaitForSingleObject(abplc_endEvent, INFINITE);
	ResetEvent(abplc_endEvent);
	LogsUpdate(source::ABPLC, Event::WRITE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Write Operation" });
	return 0;
}

int abplc_operation_to_tag(byte abplc_sharedData[], string operation_key) {
	int result = 0;
	if (!abplc_umap_operations.count(operation_key)) {
		return -1;
		cerr << "opearation key not exist !" << endl;
	}
	if (abplc_umap_operations[operation_key].operation_type == READ) {
		result = abplc_read_to_tag(abplc_sharedData, operation_key);
	}
	else {
		result = abplc_write_to_tag(abplc_sharedData, operation_key);
	}

	return 0;
}
int abplc_stop_process()
{
	try
	{
		abplc_processSignal(ABPLC_PROCESS_SIGNAL_STOP);
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return -1;
	}
	return 0;
}
string abplc_get_child_process_status()
{
	string status = "";

	if (abplc_socketOperation.load() == 0) { // if it's in no change state ===> begin
		status = "not begin";
	}
	else { // process is terminated
		try
		{
			switch (abplc_sharedData[ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX]) {
			case ABPLC_PROCESS_CONTROL_START:
				status = "running";
				break;
			case ABPLC_PROCESS_CONTROL_STOP:
				status = "stopped";
				break;
			case ABPLC_PROCESS_CONTROL_TERMINATE:
				status = "terminated";
				break;
			case ABPLC_PROCESS_CONTROL_RECONFIG:
				status = "reconfiguring";
				break;
			default:
				break;
			}
		}
		catch (const std::exception& e)
		{
			LogsUpdate(source::ABPLC, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Getting Child Process Status Fail" });

			std::cerr << "Error: " << e.what() << std::endl;
		}
	}

	LogsUpdate(source::ABPLC, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Child Process Status" });
	return status;
}
int abplc_operation_execute_order(const json& data)
{
	json j = data;
	string operationKey = j["id"];
	if (!abplc_umap_operations.count(operationKey)) {
		LogsUpdate(source::ABPLC, Event::EXECUTE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Sending Operation Execute Order Fail" });
		return -1;
	}
	int result = abplc_SHM_updateOperationsExecuteControl(abplc_sharedData, operationKey, "execute_once");
	if (result <= 0) {
		LogsUpdate(source::ABPLC, Event::EXECUTE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Sending Operation Execute Order Fail" });
		return -2;
	}
	LogsUpdate(source::ABPLC, Event::EXECUTE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Sending Operation Execute Order" });

	return 0;
}
int abplc_tag_connection_order(const json& data)
{
	json j = data;
	string tagKey = j["id"];
	if (!abplc_umap_tags.count(tagKey)) {
		LogsUpdate(source::ABPLC, Event::CONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Connection Order Fail - key not found" });
		return -1;
	}


	int result = abplc_SHM_updateServersStatusControl(abplc_sharedData, tagKey, "connect", false, false);
	if (result <= 0) {
		LogsUpdate(source::ABPLC, Event::CONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Connection Order Fail" });
		return -2;
	}
	LogsUpdate(source::ABPLC, Event::CONNECTION_ORDER, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Connection Order" });
	return 0;
}
int abplc_tag_disconnection_order(const json& data)
{
	json j = data;
	string tagKey = j["id"];
	if (!abplc_umap_tags.count(tagKey)) {
		LogsUpdate(source::ABPLC, Event::DISCONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Disconnection Order Fail - key not found" });
		return -1;
	}


	int result = abplc_SHM_updateServersStatusControl(abplc_sharedData, tagKey, "disconnect", false, false);
	if (result <= 0) {
		LogsUpdate(source::ABPLC, Event::DISCONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Disconnection Order Fail" });
		return -2;
	}
	LogsUpdate(source::ABPLC, Event::DISCONNECTION_ORDER, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Disconnection Order" });
	return 0;
}
int abplc_tag_reconnect_enable_order(const json& data)
{
	json j = data;
	string tagKey = j["id"];
	if (!abplc_umap_tags.count(tagKey)) {
		LogsUpdate(source::ABPLC, Event::RECONNECT_ENABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Enable Order Fail - key not found" });
		return -1;
	}


	int result = abplc_SHM_updateServersStatusControl(abplc_sharedData, tagKey, "", true, true);
	if (result <= 0) {
		LogsUpdate(source::ABPLC, Event::RECONNECT_ENABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Enable Order Fail" });
		return -2;
	}
	LogsUpdate(source::ABPLC, Event::RECONNECT_ENABLE, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Reconnection Enable Order" });
	return 0;
}
int abplc_tag_reconnect_disable_order(const json& data)
{
	json j = data;
	string tagKey = j["id"];
	if (!abplc_umap_tags.count(tagKey)) {
		LogsUpdate(source::ABPLC, Event::RECONNECT_DISABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Disable Order Fail - key not found" });
		return -1;
	}


	int result = abplc_SHM_updateServersStatusControl(abplc_sharedData, tagKey, "", false, true);
	if (result <= 0) {
		LogsUpdate(source::ABPLC, Event::RECONNECT_DISABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Disable Order Fail" });
		return -2;
	}
	LogsUpdate(source::ABPLC, Event::RECONNECT_DISABLE, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Reconnection Disable Order" });
	return 0;
}
json abplc_get_operations_execute_count()
{
	json statuses(json::value_t::object);
	json parsedJson;
	if (S7_GetDIntAt(abplc_sharedData, ABPLC_SHM_DIAG_OP_EXECUTE_COUNT_SIZE) != 0) {
		std::string jsonString(((char*)abplc_sharedData) + ABPLC_SHM_DIAG_OP_EXECUTE_COUNT, S7_GetDIntAt(abplc_sharedData, ABPLC_SHM_DIAG_OP_EXECUTE_COUNT_SIZE));
		try {
			parsedJson = json::parse(jsonString);
			if (parsedJson.contains("statuses")) {
				statuses = parsedJson["statuses"];
			}
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::ABPLC, Event::EXECUTE_COUNT, result::FAILURE, getFormattedTimestamp(), { "message","Execute Operation Count - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	LogsUpdate(source::ABPLC, Event::EXECUTE_COUNT, result::SUCCESS, getFormattedTimestamp(), { "message","Execute Operation Count" });

	return statuses;
}
json abplc_get_tags_connection_status()
{
	json statuses(json::value_t::object);
	json parsedJson;
	if (S7_GetDIntAt(abplc_sharedData, ABPLC_SHM_DIAG_CONN_STATUS_SIZE) != 0) {
		std::string jsonString(((char*)abplc_sharedData) + ABPLC_SHM_DIAG_CONN_STATUS, S7_GetDIntAt(abplc_sharedData, ABPLC_SHM_DIAG_CONN_STATUS_SIZE));
		try {
			parsedJson = json::parse(jsonString);
			if (parsedJson.contains("statuses")) {
				statuses = parsedJson["statuses"];
			}
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::ABPLC, Event::CONNECTION_STATUS, result::FAILURE, getFormattedTimestamp(), { "message","Getting Connections Status - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	LogsUpdate(source::ABPLC, Event::CONNECTION_STATUS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Connections Status" });
	return statuses;
}
json abplc_get_tags_connection_status_full()
{
	json statuses;
	json key_connection = abplc_get_tags_connection_status();
	for (auto& el : key_connection.items())
	{
		json status;
		status["key"] = el.key();
		if (el.value() == "Connected") {
			status["connection"] = 1;
		}
		else {
			status["connection"] = 0;
		}
		status["mandatory"] = INT(abplc_umap_tags[el.key()].mandatory);
		statuses[el.key()] = status;
	}
	return statuses;
}
int abplc_apply_action() {

	int result = 0;
	if (abplc_socketOperation.load() == 0) { // if it's in no change state ===> begin
		result = abplc_metadata_maps_to_child();
		if (result == 0) {
			LogsUpdate(source::ABPLC, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
			abplc_processSignal(ABPLC_PROCESS_SIGNAL_BEGIN);
		}
	}
	else if (abplc_socketOperation.load() == 2) { // process is terminated
		LogsUpdate(source::ABPLC, Event::APPLY_ACTION, result::FAILURE, getFormattedTimestamp(), { "message","Apply Action Fail - Prcess Terminated" });
		result = -1;
	}
	else {
		string child_status = abplc_get_child_process_status();
		if (child_status == "running") {
			result = abplc_metadata_maps_to_child();
			if (result == 0) {
				LogsUpdate(source::ABPLC, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
				abplc_processSignal(ABPLC_PROCESS_SIGNAL_RECONFIG);
			}
		}
		else if (child_status == "stopped") {
			LogsUpdate(source::ABPLC, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
			abplc_processSignal(ABPLC_PROCESS_SIGNAL_START);
		}
		else if (child_status == "terminated") {
			LogsUpdate(source::ABPLC, Event::APPLY_ACTION, result::FAILURE, getFormattedTimestamp(), { "message","Apply Action Fail - Prcess Terminated" });
			result = -1;
		}
	}
	return result;
}

/***************************************** S7 *****************************************/

int s7_umap_operation_data_mapping_config_add(const json& data)
{
	LogsUpdate(source::S7, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding operation data mapping" });

	json j = data;
	j["sync"] = 0;
	s7_umap_operation_datamapping_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int s7_umap_operation_data_mapping_config_delete(const json& data)
{
	LogsUpdate(source::S7, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete operation data mapping" });

	json j = data;
	s7_umap_operation_datamapping_config_metadata.erase(j["id"].get<string>());
	return 0;
}
json s7_umap_operation_data_mapping_config_get(const json& data)
{
	LogsUpdate(source::S7, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting operation data mapping" });

	json j = data;
	json config(json::value_t::object);
	config = s7_umap_operation_datamapping_config_metadata[j["id"].get<string>()];
	return config;
}
json s7_umap_operation_data_mapping_config_get_all()
{
	LogsUpdate(source::S7, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all operation data mapping" });

	json configs(json::value_t::array);
	for (const auto& key_operationDataMapping : s7_umap_operation_datamapping_config_metadata) {
		configs.push_back(key_operationDataMapping.second);
	}
	//if (s7_umap_operation_datamapping_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int s7_umap_operation_data_mapping_config_delete_all()
{
	LogsUpdate(source::S7, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all operation data mapping" });

	s7_umap_operation_datamapping_config_metadata.clear();
	return 0;
}

int s7_umap_operation_config_add(const json& data)
{
	LogsUpdate(source::S7, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding operation" });

	json j = data;
	j["sync"] = 0;
	s7_umap_operation_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int s7_umap_operation_config_delete(const json& data)
{
	LogsUpdate(source::S7, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete operation" });

	json j = data;
	s7_umap_operation_config_metadata.erase(j["id"].get<string>());
	vector<string> correspondingOpsDataMappingKeys;
	for (const auto& key_operationDataMapping : s7_umap_operation_datamapping_config_metadata) {
		if (key_operationDataMapping.second["operation_key"] == j["id"].get<string>()) {
			correspondingOpsDataMappingKeys.push_back(key_operationDataMapping.first);
		}
	}
	if (correspondingOpsDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingOpsDataMappingKeys.size(); i++) {
			json temp;
			temp["id"] = correspondingOpsDataMappingKeys[i];
			s7_umap_operation_data_mapping_config_delete(temp);
		}
	}
	return 0;
}
json s7_umap_operation_config_get(const json& data)
{
	LogsUpdate(source::S7, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting operation" });

	json j = data;
	json config(json::value_t::object);
	config = s7_umap_operation_config_metadata[j["id"].get<string>()];
	return config;
}
json s7_umap_operation_config_get_all()
{
	LogsUpdate(source::S7, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all operations" });

	json configs(json::value_t::array);
	for (const auto& key_operation : s7_umap_operation_config_metadata) {
		configs.push_back(key_operation.second);
	}
	//if (s7_umap_operation_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int s7_umap_operation_config_delete_all()
{
	LogsUpdate(source::S7, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all operations" });

	int result = 0;
	s7_umap_operation_config_metadata.clear();
	result |= s7_umap_operation_data_mapping_config_delete_all();
	return result;
}

int s7_umap_server_config_add(const json& data)
{
	LogsUpdate(source::S7, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding server" });

	json j = data;
	j["sync"] = 0;
	s7_umap_server_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int s7_umap_server_config_delete(const json& data)
{
	LogsUpdate(source::S7, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete server" });

	json j = data;
	s7_umap_server_config_metadata.erase(j["id"].get<string>());
	vector<string> correspondingOperationsKeys;
	for (const auto& key_operation : s7_umap_operation_config_metadata) {
		if (key_operation.second["server_key"] == j["id"].get<string>()) {
			correspondingOperationsKeys.push_back(key_operation.first);
		}
	}
	if (correspondingOperationsKeys.size() > 0) {
		for (int i = 0; i < correspondingOperationsKeys.size(); i++) {
			json temp;
			temp["id"] = correspondingOperationsKeys[i];
			s7_umap_operation_config_delete(temp);
		}
	}
	return 0;
}
json s7_umap_server_config_get(const json& data)
{
	LogsUpdate(source::S7, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting server" });
	json j = data;
	json config(json::value_t::object);
	config = s7_umap_server_config_metadata[j["id"].get<string>()];
	return config;
}
json s7_umap_server_config_get_all()
{
	LogsUpdate(source::S7, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all servers" });
	json configs(json::value_t::array);
	for (const auto& key_server : s7_umap_server_config_metadata) {
		configs.push_back(key_server.second);
	}
	//if (s7_umap_server_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int s7_umap_server_config_delete_all()
{
	LogsUpdate(source::S7, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all servers" });

	int result = 0;
	s7_umap_server_config_metadata.clear();
	result |= s7_umap_operation_config_delete_all();
	return result;
}
json s7_umaps_configs_get_all_metadata()
{
	json configs(json::value_t::object);
	configs["servers"] = s7_umap_server_config_get_all();
	configs["operations"] = s7_umap_operation_config_get_all();
	configs["operations_data_mapping"] = s7_umap_operation_data_mapping_config_get_all();
	
	LogsUpdate(source::S7, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all metadata" });

	return configs;
}
json s7_umaps_configs_get_all()
{
	json configs(json::value_t::object);
	configs = industrial_comm_config["industrial_communications"]["S7"];
	LogsUpdate(source::S7, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all data" });
	return configs;
}

json s7_getDiagTillEnd() {
	int result = 0;
	json jsonData;
	json fullJsonData;
	while (true) {
		result = s7_diagQueuep->pop(jsonData);
		// Step 4: Parse the JSON string back to JSON object
		if (result != 0) {
			break;
		}

		// Append new log entry
		fullJsonData.push_back(jsonData);
	}
	LogsUpdate(source::S7, Event::DIAGNOSTICS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Diagnostics" });
	return fullJsonData;

}

float s7_calculate_operation_mapping_memory_offset(int index, int byte_offset, int bit_offset, int operation_tag_length) {
	int sub_offset = 0;
	sub_offset = S7_SHM_VALUE_START_INDEX + (index * operation_tag_length) + byte_offset;
	return sub_offset + bit_offset / 10.0f;
}
int s7_init_sharedMemory_Events() {
	LogsUpdate(source::S7, Event::SHM_INITIALIZATION, result::Start, getFormattedTimestamp(), { "message","Init Shared Memory and Events" });

	// Create a memory-mapped file
	s7_hMapFile = CreateFileMapping(
		INVALID_HANDLE_VALUE,   // Use paging file
		NULL,                   // Default security
		PAGE_READWRITE,         // Read/write access
		0,                      // Maximum object size (high-order DWORD)
		S7_SHM_SIZE,               // Maximum object size (low-order DWORD)
		S7_SHM_NAME);              // Name of mapping object

	if (s7_hMapFile == NULL) {
		LogsUpdate(source::S7, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create file mapping object" });
		std::cerr << "Could not create file mapping object (" << GetLastError() << ")" << std::endl;
		return 1;
	}


	// Map the file to the address space
	s7_sharedData = (byte*)MapViewOfFile(
		s7_hMapFile,               // Handle to map object
		FILE_MAP_ALL_ACCESS,    // Read/write permission
		0,
		0,
		S7_SHM_SIZE);

	if (s7_sharedData == NULL) {
		LogsUpdate(source::S7, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not map view of file" });
		std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
		CloseHandle(s7_hMapFile);
		return 1;
	}

	//////////////////////////////////////////////// Shared Memory for Config ////////////////////////////////////////////////
	// Create a memory-mapped file
	s7_hMapFileConfig = CreateFileMapping(
		INVALID_HANDLE_VALUE,   // Use paging file
		NULL,                   // Default security
		PAGE_READWRITE,         // Read/write access
		0,                      // Maximum object size (high-order DWORD)
		S7_SHM_SIZE_CONFIG,               // Maximum object size (low-order DWORD)
		S7_SHM_NAME_CONFIG);              // Name of mapping object

	if (s7_hMapFileConfig == NULL) {
		LogsUpdate(source::S7, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create file mapping object" });
		std::cerr << "Could not create file mapping object (" << GetLastError() << ")" << std::endl;
		return 1;
	}

	s7_sharedDataConfig = (byte*)MapViewOfFile(
		s7_hMapFileConfig,               // Handle to map object
		FILE_MAP_ALL_ACCESS,    // Read/write permission
		0,
		0,
		S7_SHM_SIZE_CONFIG);

	if (s7_sharedDataConfig == NULL) {
		LogsUpdate(source::S7, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not map view of file" });
		std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
		CloseHandle(s7_hMapFileConfig);
		CloseHandle(s7_hMapFile);
		return 1;
	}
	//////////////////////////////////////////////// Shared Memory for Diagnostics ////////////////////////////////////////////////
	s7_diagQueuep = new s7_SharedMemoryQueue(S7_SHM_NAME_DIAG, 1);

	//////////////////////////////////////////////// Events ////////////////////////////////////////////////
	// Create event objects for synchronization
	s7_startEvent = CreateEvent(NULL, TRUE, FALSE, S7_EVENT_START);
	if (s7_startEvent == NULL) {
		LogsUpdate(source::S7, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - START" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		UnmapViewOfFile(s7_sharedData);
		CloseHandle(s7_hMapFile);
		UnmapViewOfFile(s7_sharedDataConfig);
		CloseHandle(s7_hMapFileConfig);
		delete s7_diagQueuep;
		return 1;
	}
	s7_endEvent = CreateEvent(NULL, TRUE, FALSE, S7_EVENT_END);
	if (s7_endEvent == NULL) {
		LogsUpdate(source::S7, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - END" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		CloseHandle(s7_startEvent);
		UnmapViewOfFile(s7_sharedData);
		CloseHandle(s7_hMapFile);
		UnmapViewOfFile(s7_sharedDataConfig);
		CloseHandle(s7_hMapFileConfig);
		delete s7_diagQueuep;
		return 1;
	}
	s7_ackEvent = CreateEvent(NULL, TRUE, FALSE, S7_EVENT_ACK);
	if (s7_ackEvent == NULL) {
		LogsUpdate(source::S7, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - ACK" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		CloseHandle(s7_startEvent);
		CloseHandle(s7_endEvent);
		UnmapViewOfFile(s7_sharedData);
		CloseHandle(s7_hMapFile);
		UnmapViewOfFile(s7_sharedDataConfig);
		CloseHandle(s7_hMapFileConfig);
		delete s7_diagQueuep;
		return 1;
	}
	Sleep(100);
	LogsUpdate(source::S7, Event::SHM_INITIALIZATION, result::SUCCESS, getFormattedTimestamp(), { "message","Init Shared Memory and Events" });

}
int s7_load_all_configs(const json& data) {
	json j = data;
	string path = j["path"].get<string>();


	std::ifstream logFileRead(path);
	if (logFileRead.good()) {
		industrial_comm_config.clear();
		logFileRead >> industrial_comm_config;
		logFileRead.close();
	}
	else {
		LogsUpdate(source::S7, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - Unable to open log file from parent" });
		std::cerr << "Unable to open log file from parent." << std::endl;
		return -1;
	}

	//check existance of all keys
	if (!industrial_comm_config.contains("industrial_communications")) {
		LogsUpdate(source::S7, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain industrial_communications key" });
		std::cerr << "file doesn't contain industrial_communications key" << std::endl;
		return -1;
	}
	if (!industrial_comm_config["industrial_communications"].contains("S7")) {
		LogsUpdate(source::S7, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain S7 key indside the industrial_communications key" });
		std::cerr << "file doesn't contain S7 key indside the industrial_communications key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["S7"].contains("servers")) {
		LogsUpdate(source::S7, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain S7-servers key" });
		std::cerr << "file doesn't contain S7-servers key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["S7"].contains("operations")) {
		LogsUpdate(source::ABPLC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain S7-operations key" });
		std::cerr << "file doesn't contain S7-operations key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["S7"].contains("operations_data_mapping")) {
		LogsUpdate(source::ABPLC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain S7-operations_data_mapping key" });
		std::cerr << "file doesn't contain S7-operations_data_mapping key" << std::endl;
		return -1;
	}

	//clear the old meta data
	s7_umap_server_config_metadata.clear();
	s7_umap_operation_config_metadata.clear();
	s7_umap_operation_datamapping_config_metadata.clear();
	//load meta data
	s7_umap_server_config_metadata = industrial_comm_config["industrial_communications"]["S7"]["servers"];
	s7_umap_operation_config_metadata = industrial_comm_config["industrial_communications"]["S7"]["operations"];
	s7_umap_operation_datamapping_config_metadata = industrial_comm_config["industrial_communications"]["S7"]["operations_data_mapping"];
	LogsUpdate(source::S7, Event::CONFIG_LOAD, result::SUCCESS, getFormattedTimestamp(), { "message","load all configs" });
	return 0;
}
int s7_save_all_configs(const json& data) {
	json j = data;
	string path = j["path"].get<string>();

	std::ifstream logFileRead(path);
	if (logFileRead.good()) {
		industrial_comm_config.clear();
		logFileRead >> industrial_comm_config;
		logFileRead.close();
	}

	industrial_comm_config["industrial_communications"]["S7"]["servers"] = s7_umap_server_config_metadata;
	industrial_comm_config["industrial_communications"]["S7"]["operations"] = s7_umap_operation_config_metadata;
	industrial_comm_config["industrial_communications"]["S7"]["operations_data_mapping"] = s7_umap_operation_datamapping_config_metadata;
	// Write updated log data back to file
	std::ofstream logFile(path);
	if (logFile.is_open()) {
		logFile << industrial_comm_config.dump(4); // Indent with 4 spaces for readability
		logFile.close();
	}
	else {
		LogsUpdate(source::S7, Event::CONFIG_SAVE, result::FAILURE, getFormattedTimestamp(), { "message","save all configs fail - Unable to open log file from parent" });
		std::cerr << "Unable to open log file from parent." << std::endl;
		return -1;
	}
	LogsUpdate(source::S7, Event::CONFIG_SAVE, result::SUCCESS, getFormattedTimestamp(), { "message","save all configs" });
	return 0;
}

string s7_get_child_process_status()
{
	string status = "";

	if (s7_socketOperation.load() == 0) { // if it's in no change state ===> begin
		status = "not begin";
	}
	else { // process is terminated
		try
		{
			switch (s7_sharedData[S7_SHM_DIAG_S7_PROCESS_CONTROL_INDEX]) {
			case S7_PROCESS_CONTROL_START:
				status = "running";
				break;
			case S7_PROCESS_CONTROL_STOP:
				status = "stopped";
				break;
			case S7_PROCESS_CONTROL_TERMINATE:
				status = "terminated";
				break;
			case S7_PROCESS_CONTROL_RECONFIG:
				status = "reconfiguring";
				break;
			default:
				break;
			}
		}
		catch (const std::exception& e)
		{
			LogsUpdate(source::S7, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Getting Child Process Status Fail" });
			std::cerr << "Error: " << e.what() << std::endl;
		}
	}
	LogsUpdate(source::S7, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Child Process Status" });

	return status;
}
int s7_datamapping_metadata_to_config_umap(const json& data) {
	json j = data;
	s7_umap_datamapping[j["id"]].id = j["id"];
	s7_umap_datamapping[j["id"]].operation_key = j["operation_key"];
	s7_umap_datamapping[j["id"]].index = j["index"];
	s7_umap_datamapping[j["id"]].byte_offset = j["byte_offset"];
	s7_umap_datamapping[j["id"]].bit_offset = j["bit_offset"];
	s7_umap_datamapping[j["id"]].tag_key = j["tag_key"];
	s7_umap_datamapping[j["id"]].TagDataType = getDataTypeForKey(j["tag_key"]);
	int operation_tag_length = data_length_from_data_type(s7_umap_datamapping[j["id"]].TagDataType);
	s7_umap_datamapping[j["id"]].offset = s7_calculate_operation_mapping_memory_offset(j["index"], j["byte_offset"], j["bit_offset"], operation_tag_length);
	return 0;
}
void s7_myDataIndexCalaculation(json& operations) {
	int myDataIndex_bool_byte = 0;
	int myDataIndex_int = 0;
	int myDataIndex_dint = 0;
	int myDataIndex_uint = 0;
	int myDataIndex_float = 0;
	json tempOperations = operations; // Ensure deep copy

	for (json::iterator it = tempOperations.begin(); it != tempOperations.end(); ++it) {
		if (it->contains("data_size")) {
			int data_size = (*it)["data_size"];

			switch (data_size) {
			case S7_PLC_DATA_TYPE_BOOLEAN:
			case S7_PLC_DATA_TYPE_BYTE:
				if (operations.contains(it.key())) {
					operations[it.key()]["s7_myData_index"] = myDataIndex_bool_byte;
					myDataIndex_bool_byte = myDataIndex_bool_byte + (*it)["no_of_addresses"];

				}
				break;
			case S7_PLC_DATA_TYPE_INT:
				if (operations.contains(it.key())) {
					operations[it.key()]["s7_myData_index"] = myDataIndex_int;
					myDataIndex_int = myDataIndex_int + (*it)["no_of_addresses"];
				}
				break;
			case S7_PLC_DATA_TYPE_DINT:
				if (operations.contains(it.key())) {
					operations[it.key()]["s7_myData_index"] = myDataIndex_dint;
					myDataIndex_dint = myDataIndex_dint + (*it)["no_of_addresses"];
				}
				break;
			case S7_PLC_DATA_TYPE_UINT:
				if (operations.contains(it.key())) {
					operations[it.key()]["s7_myData_index"] = myDataIndex_uint;
					myDataIndex_uint = myDataIndex_uint + (*it)["no_of_addresses"];
				}
				break;
			case S7_PLC_DATA_TYPE_REAL:
				if (operations.contains(it.key())) {
					operations[it.key()]["s7_myData_index"] = myDataIndex_float;
					myDataIndex_float = myDataIndex_float + (*it)["no_of_addresses"];
				}
				break;
			default:
				break;
			}
		}
	}
}
void s7_setDataToSharedMemory_fromJson(byte* sharedDataConfig, json& myJsonServers, json& myJsonOperations) {
	json fullConfig;
	fullConfig["servers"] = myJsonServers;
	fullConfig["operations"] = myJsonOperations;

	std::string jsonString = fullConfig.dump(); // Convert to string
	cout << jsonString << endl;
	if (jsonString.size() > S7_SHM_SIZE_CONFIG) {
		LogsUpdate(source::S7, Event::SHM_STORE, result::FAILURE, getFormattedTimestamp(), { "message","JSON file too large for shared memory" });
		std::cerr << "JSON file too large for shared memory" << std::endl;
		return;
	}
	memcpy(sharedDataConfig, jsonString.c_str(), jsonString.size() + 1); // +1 for null terminator
	LogsUpdate(source::S7, Event::SHM_STORE, result::SUCCESS, getFormattedTimestamp(), { "message","Setting Data To Shared Memory from Json" });

}
int s7_metadata_maps_to_child() {
	if (s7_umap_server_config_metadata.size() == 0 || s7_umap_operation_config_metadata.size() == 0) {
		LogsUpdate(source::S7, Event::SHM_STORE, result::FAILURE, getFormattedTimestamp(), { "message","metadata maps to child fail - metadata size is empty" });
		return -1;
	}
	json serversJson, operationsJson;
	vector<string> serverKeys, operationKeys, OperationDataMappingKeys;
	for (const auto& key_server : s7_umap_server_config_metadata) {
		serversJson[key_server.first]["id"] = key_server.second["id"];
		serversJson[key_server.first]["server_name"] = key_server.second["server_name"];
		serversJson[key_server.first]["ip"] = key_server.second["ip"];
		serversJson[key_server.first]["rack"] = key_server.second["rack"];
		serversJson[key_server.first]["slot"] = key_server.second["slot"];
		serversJson[key_server.first]["mandatory"] = key_server.second["mandatory"];
		serversJson[key_server.first]["auto_reconnect"] = key_server.second["auto_reconnect"];
		serverKeys.push_back(key_server.first);
	}

	for (const auto& key_operation : s7_umap_operation_config_metadata) {
		operationsJson[key_operation.first]["id"] = key_operation.second["id"];
		operationsJson[key_operation.first]["server_key"] = key_operation.second["server_key"];
		operationsJson[key_operation.first]["db_number"] = key_operation.second["db_number"];
		operationsJson[key_operation.first]["start_address"] = key_operation.second["start_address"];
		operationsJson[key_operation.first]["data_size"] = key_operation.second["data_size"];
		operationsJson[key_operation.first]["no_of_addresses"] = key_operation.second["no_of_addresses"];
		operationsJson[key_operation.first]["s7_server_area_type"] = key_operation.second["s7_server_area_type"];
		operationsJson[key_operation.first]["operation_type"] = key_operation.second["operation_type"];
		operationsJson[key_operation.first]["operation_mode"] = key_operation.second["operation_mode"];
		operationsJson[key_operation.first]["on_write_new_value"] = key_operation.second["on_write_new_value"];
		operationsJson[key_operation.first]["cyclic_time"] = key_operation.second["cyclic_time"];
		operationsJson[key_operation.first]["on_change_bool_index"] = key_operation.second["on_change_bool_index"];
		operationKeys.push_back(key_operation.first);

	}


	s7_serverNames = new std::string[serversJson.size()];
	s7_serverIps = new std::string[serversJson.size()];
	int index = 0;
	// Initialize server configurations
	for (json::iterator it = serversJson.begin(); it != serversJson.end(); ++it) {
		s7_serverNames[index] = (*it)["server_name"];
		s7_serverIps[index] = (*it)["ip"];
		s7_umapServerConfig[it.key()].server_name = s7_serverNames[index].c_str();
		s7_umapServerConfig[it.key()].ip = s7_serverIps[index].c_str();
		s7_umapServerConfig[it.key()].rack = (*it)["rack"];
		s7_umapServerConfig[it.key()].slot = (*it)["slot"];
		s7_umapServerConfig[it.key()].mandatory = (*it)["mandatory"];
		s7_umapServerConfig[it.key()].auto_reconnect = (*it)["auto_reconnect"];
		index++;
	}

	s7_myDataIndexCalaculation(operationsJson);
	// Initialize server operations from JSON data
	for (json::iterator it = operationsJson.begin(); it != operationsJson.end(); ++it) {
		s7_umapServerOperation[it.key()].server_key = (*it)["server_key"];
		s7_umapServerOperation[it.key()].db_number = (*it)["db_number"];
		s7_umapServerOperation[it.key()].start_address = (*it)["start_address"];
		s7_umapServerOperation[it.key()].data_size = (*it)["data_size"];
		s7_umapServerOperation[it.key()].no_of_addresses = (*it)["no_of_addresses"];
		s7_umapServerOperation[it.key()].operation_type = (*it)["operation_type"];
		s7_umapServerOperation[it.key()].s7_myData_index = (*it)["s7_myData_index"];
		s7_umapServerOperation[it.key()].s7_server_area_type = (*it)["s7_server_area_type"];
		s7_umapServerOperation[it.key()].on_write_new_value = (*it)["on_write_new_value"];
		s7_umapServerOperation[it.key()].operation_mode = (*it)["operation_mode"];
		s7_umapServerOperation[it.key()].cyclic_time = (*it)["cyclic_time"];
		s7_umapServerOperation[it.key()].on_change_bool_index = (*it)["on_change_bool_index"];
	}
	s7_myDataIndexCalaculation(operationsJson);
	s7_setDataToSharedMemory_fromJson(s7_sharedDataConfig, serversJson, operationsJson);
	for (const auto& key_operationDataMapping : s7_umap_operation_datamapping_config_metadata) {
		s7_datamapping_metadata_to_config_umap(key_operationDataMapping.second);
		OperationDataMappingKeys.push_back(key_operationDataMapping.first);
	}
	if (serverKeys.size()) {
		for (int i = 0; i < serverKeys.size(); i++)
		{
			if (s7_umap_server_config_metadata.count(serverKeys[i])) {
				s7_umap_server_config_metadata[serverKeys[i]]["sync"] = 1;
			}
		}
	}
	if (operationKeys.size()) {
		for (int i = 0; i < operationKeys.size(); i++)
		{
			if (s7_umap_operation_config_metadata.count(operationKeys[i])) {
				s7_umap_operation_config_metadata[operationKeys[i]]["sync"] = 1;
			}
		}
	}
	if (OperationDataMappingKeys.size()) {
		for (int i = 0; i < OperationDataMappingKeys.size(); i++)
		{
			if (s7_umap_operation_datamapping_config_metadata.count(OperationDataMappingKeys[i])) {
				s7_umap_operation_datamapping_config_metadata[OperationDataMappingKeys[i]]["sync"] = 1;
			}
		}
	}
	LogsUpdate(source::S7, Event::SHM_STORE, result::SUCCESS, getFormattedTimestamp(), { "message","metadata maps to child" });
	return 0;
}
void s7_processSignal(int signal) {

	switch (signal)
	{
	case 0:
		//do nothing
		LogsUpdate(source::S7, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Do Nothing" });
		s7_socketOperation.store(0);
		break;
	case 1:
		// begin
		LogsUpdate(source::S7, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Begin" });
		s7_socketOperation.store(1);
		break;
	case 2:
		//terminate
		s7_sharedData[S7_SHM_DIAG_S7_PROCESS_CONTROL_INDEX] = S7_PROCESS_CONTROL_STOP;
		Sleep(3000);
		s7_socketOperation.store(2);
		LogsUpdate(source::S7, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Terminate" });
		s7_sharedData[S7_SHM_DIAG_S7_PROCESS_CONTROL_INDEX] = S7_PROCESS_CONTROL_TERMINATE;
		break;
	case 3:
		// start
		if (s7_sharedData[S7_SHM_DIAG_S7_PROCESS_CONTROL_INDEX] == S7_PROCESS_CONTROL_STOP) {
			LogsUpdate(source::S7, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Start" });
			s7_sharedData[S7_SHM_DIAG_S7_PROCESS_CONTROL_INDEX] = S7_PROCESS_CONTROL_START;
		}
		break;
	case 4:
		// stop
		LogsUpdate(source::S7, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Stop" });
		s7_sharedData[S7_SHM_DIAG_S7_PROCESS_CONTROL_INDEX] = S7_PROCESS_CONTROL_STOP;
		break;
	case 5:
		//reconfig
		LogsUpdate(source::S7, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Reconfig" });
		s7_sharedData[S7_SHM_DIAG_S7_PROCESS_CONTROL_INDEX] = S7_PROCESS_CONTROL_RECONFIG;
		break;
	default:
		LogsUpdate(source::S7, Event::SIGNAL_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Unknown signal received" });
		std::cerr << "Unknown signal received (S7): " << signal << std::endl;
		break;
	}
}
int s7_runChildProcess() {

	// Get the parent process's starting directory
	wchar_t parentDirectory[MAX_PATH];
	GetCurrentDirectory(MAX_PATH, parentDirectory);

	// Start the child process
	STARTUPINFO si1 = { sizeof(si1) };
	PROCESS_INFORMATION pi1;
	ZeroMemory(&si1, sizeof(si1));
	si1.cb = sizeof(si1);

	bool startIndex = false;
	bool terminateIndex = false;
	DWORD exitCode;
	while (true) {

		switch (s7_socketOperation.load())
		{
		case 1:
		{
			std::string cmdLine1s = "IPC_Child_S7_final.exe" + (string)" ";  // Pass parameters to the child process
			std::wstring cmdLine1ws(cmdLine1s.begin(), cmdLine1s.end());
			cmdLine1ws.append(S7_SHM_NAME_CONFIG); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(L"1"); // add shared memory operations name and events names config name with id to the arguments of the child
			cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(S7_SHM_NAME_DIAG); // add shared memory diagnostics name to the arguments of the child and default size is 100 KB


			if (!CreateProcess(
				NULL,   // Name of the child process executable
				(LPWSTR)cmdLine1ws.c_str(),           // Command line
				NULL,           // Process handle not inheritable
				NULL,           // Thread handle not inheritable
				FALSE,          // Set handle inheritance to FALSE
				0,              // No creation flags
				NULL,           // Use parent's environment block
				parentDirectory,// Use parent's starting directory
				&si1,            // Pointer to STARTUPINFO structure
				&pi1)) {         // Pointer to PROCESS_INFORMATION structure
				LogsUpdate(source::S7, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Create Process failed" });
				std::cerr << "CreateProcess failed (" << GetLastError() << ")" << std::endl;
				UnmapViewOfFile(s7_sharedData);
				CloseHandle(s7_hMapFile);
				return 1;
			}
			LogsUpdate(source::S7, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Running Child Process" });
			//Sleep(100);// Wait for a brief period to allow the child process to initialize

			//s7_sharedData[S7_SHM_SIZE - 1] = 1;   // to stop the cyclic operation and the communication update the value to 0

			//thread t1(my_handler, s7_sharedData, S7_SHM_SIZE - 1);


			/************************************** S7_final (Begin) ************************************************/

				// Set the system timer resolution to 1 millisecond
				//timeBeginPeriod(1);
			WaitForSingleObject(s7_startEvent, 5000);
			ResetEvent(s7_startEvent);

			s7_sharedData[S7_SHM_DIAG_S7_PROCESS_CONTROL_INDEX] = S7_PROCESS_CONTROL_START;
			startIndex = true;
			while (s7_sharedData[S7_SHM_DIAG_S7_PROCESS_CONTROL_INDEX] != S7_PROCESS_CONTROL_TERMINATE) {
				switch (s7_sharedData[S7_SHM_DIAG_S7_PROCESS_CONTROL_INDEX])
				{
				case S7_PROCESS_CONTROL_START:
				case S7_PROCESS_CONTROL_STOP:
					GetExitCodeProcess(pi1.hProcess, &exitCode);
					if (exitCode != STILL_ACTIVE) {
						LogsUpdate(source::S7, Event::CHILD_PROCESS, result::Terminated, getFormattedTimestamp(), { "message","Child process exited" });
						std::cout << "Child process exited with code: " << exitCode << "\n";
						s7_processSignal(2);
						break;
					}
					Sleep(1000); // Poll every second
					break;
				case S7_PROCESS_CONTROL_RECONFIG:
					ResetEvent(s7_startEvent);
					ResetEvent(s7_endEvent);
					ResetEvent(s7_ackEvent);
					WaitForSingleObject(pi1.hProcess, INFINITE);

					//CloseHandle(pi1.hProcess);
					//CloseHandle(pi1.hThread);
					ZeroMemory(&pi1, sizeof(PROCESS_INFORMATION));

					cmdLine1s = "IPC_Child_S7_final.exe" + (string)" ";  // Pass parameters to the child process
					cmdLine1ws.assign(cmdLine1s.begin(), cmdLine1s.end());
					cmdLine1ws.append(S7_SHM_NAME_CONFIG); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(L"1"); // add shared memory operations name and events names config name with id to the arguments of the child
					cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(S7_SHM_NAME_DIAG); // add shared memory diagnostics name to the arguments of the child and default size is 100 KB

					s7_sharedData[S7_SHM_DIAG_S7_PROCESS_CONTROL_INDEX] = S7_PROCESS_CONTROL_START;

					if (!CreateProcess(
						NULL,   // Name of the child process executable
						(LPWSTR)cmdLine1ws.c_str(),           // Command line
						NULL,           // Process handle not inheritable
						NULL,           // Thread handle not inheritable
						FALSE,          // Set handle inheritance to FALSE
						0,              // No creation flags
						NULL,           // Use parent's environment block
						parentDirectory,// Use parent's starting directory
						&si1,            // Pointer to STARTUPINFO structure
						&pi1)) {         // Pointer to PROCESS_INFORMATION structure
						LogsUpdate(source::S7, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Create Process failed" });
						std::cerr << "CreateProcess failed (" << GetLastError() << ")" << std::endl;
						UnmapViewOfFile(s7_sharedData);
						CloseHandle(s7_hMapFile);
						UnmapViewOfFile(s7_sharedDataConfig);
						CloseHandle(s7_hMapFileConfig);
						delete s7_diagQueuep;
						return 1;
					}
					LogsUpdate(source::S7, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Running Child Process" });
					WaitForSingleObject(s7_startEvent, 5000);
					ResetEvent(s7_startEvent);
					break;

				default:
					std::cerr << "Unsupported Process control flag " << s7_sharedData[S7_SHM_DIAG_S7_PROCESS_CONTROL_INDEX] << std::endl;
					break;
				}

			}
			// Restore the original system timer resolution
			//timeEndPeriod(1);
			SetEvent(s7_ackEvent);
			ResetEvent(s7_startEvent);
			ResetEvent(s7_endEvent);
			ResetEvent(s7_ackEvent);
			WaitForSingleObject(pi1.hProcess, INFINITE);
			//setDiagToJsonFileTillEnd();
			//t1.detach();

			// Clean up
			delete s7_diagQueuep;
			CloseHandle(s7_startEvent);
			CloseHandle(s7_endEvent);
			CloseHandle(s7_ackEvent);
			UnmapViewOfFile(s7_sharedData);
			UnmapViewOfFile(s7_sharedDataConfig);
			CloseHandle(s7_hMapFile);
			CloseHandle(s7_hMapFileConfig);
			CloseHandle(pi1.hProcess);
			CloseHandle(pi1.hThread);

			// Clean up allocated memory
			delete[] s7_serverNames;
			delete[] s7_serverIps;

			terminateIndex = true;
			LogsUpdate(source::S7, Event::CHILD_PROCESS, result::Terminated, getFormattedTimestamp(), { "message","Child process exited" });


		}
		break;
		default:
			break;
		}
		if (terminateIndex) {
			break;
		}
	}

	return 0;
}

int s7_read_to_tag(byte s7_sharedData[], string operation_key) {
	if (!s7_umapServerOperation.count(operation_key)) {
		LogsUpdate(source::S7, Event::READ_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		cerr << "opearation key not exist !" << endl;
		return -1;
	}
	vector <string> correspondingDataMappingKeys;
	for (const auto& key_DataMapping : s7_umap_datamapping) {
		if (key_DataMapping.second.operation_key == operation_key) {
			correspondingDataMappingKeys.push_back(key_DataMapping.first);
		}
	}

	S7_SetDIntAt(s7_sharedData, S7_SHM_INDEX_START_INDEX, s7_umapServerOperation[operation_key].s7_myData_index); // index
	S7_SetByteAt(s7_sharedData, S7_SHM_DATA_TYPE_START_INDEX, s7_umapServerOperation[operation_key].data_size); // data type
	S7_SetByteAt(s7_sharedData, S7_SHM_RW_START_INDEX, READ); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(s7_sharedData, S7_SHM_NO_OF_VALUES_START_INDEX, s7_umapServerOperation[operation_key].no_of_addresses); // no of values

	SetEvent(s7_ackEvent);
	WaitForSingleObject(s7_endEvent, INFINITE);
	ResetEvent(s7_endEvent);

	if (correspondingDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingDataMappingKeys.size(); i++) {
			switch (s7_umap_datamapping[correspondingDataMappingKeys[i]].TagDataType)
			{
			case TagDataType::BYTE_TYPE:
				globalByteTags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetByteAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::SINT_TYPE:
				globalSIntTags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetSIntAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::BOOL_TYPE:
			{
				int byte_sub_offset = static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset);
				int bit_sub_offset = static_cast<int>(round((s7_umap_datamapping[correspondingDataMappingKeys[i]].offset - byte_sub_offset) * 10));
				globalBoolTags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = (S7_GetIntAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset)) >> bit_sub_offset) & 1;
			}
			break;
			case TagDataType::INT_TYPE:
				globalInt16Tags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetIntAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::INT32_TYPE:
				globalInt32Tags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetDIntAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::INT64_TYPE:
				globalInt64Tags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetLIntAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::FLOAT_TYPE:
				globalFloatTags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetRealAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::WORD_TYPE:
				globalWordTags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetUIntAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;

			case TagDataType::STRING_TYPE:
			{
				string Value_str;
				int string_length = S7_GetDIntAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				Value_str = "";
				for (int j = 0; j < string_length; j++) {
					Value_str += S7_GetByteAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset + 4 + j));
				}
				globalStringTags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = Value_str;
			}
			break;
			default:
				break;
			}
		}
	}
	LogsUpdate(source::S7, Event::READ_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Read Operation" });
	return 0;
}
int s7_write_to_tag(byte s7_sharedData[], string operation_key) {

	if (!s7_umapServerOperation.count(operation_key)) {
		LogsUpdate(source::S7, Event::WRITE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		cerr << "opearation key not exist !" << endl;
		return -1;
	}

	vector<string> correspondingDataMappingKeys;
	for (const auto& key_operationDataMapping : s7_umap_operation_datamapping_config_metadata) {
		if (key_operationDataMapping.second["operation_key"] == operation_key) {
			correspondingDataMappingKeys.push_back(key_operationDataMapping.first);
		}
	}

	S7_SetDIntAt(s7_sharedData, S7_SHM_INDEX_START_INDEX, s7_umapServerOperation[operation_key].s7_myData_index); // index
	S7_SetByteAt(s7_sharedData, S7_SHM_DATA_TYPE_START_INDEX, s7_umapServerOperation[operation_key].data_size); // data type
	S7_SetByteAt(s7_sharedData, S7_SHM_RW_START_INDEX, WRITE); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(s7_sharedData, S7_SHM_NO_OF_VALUES_START_INDEX, s7_umapServerOperation[operation_key].no_of_addresses); // no of values

	if (correspondingDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingDataMappingKeys.size(); i++) {
			switch (s7_umap_datamapping[correspondingDataMappingKeys[i]].TagDataType)
			{
			case TagDataType::BYTE_TYPE:
				S7_SetByteAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalByteTags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::SINT_TYPE:
				S7_SetSIntAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalSIntTags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::BOOL_TYPE:
			{
				int byte_sub_offset = static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset);
				int bit_sub_offset = static_cast<int>(round((s7_umap_datamapping[correspondingDataMappingKeys[i]].offset - byte_sub_offset) * 10));
				S7_SetBitAt(s7_sharedData, byte_sub_offset, bit_sub_offset, globalBoolTags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
			}
			break;
			case TagDataType::INT_TYPE:
				S7_SetIntAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt16Tags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::WORD_TYPE:
				S7_SetUIntAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalWordTags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::INT32_TYPE:
				S7_SetDIntAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt32Tags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::INT64_TYPE:
				S7_SetLIntAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt64Tags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::FLOAT_TYPE:
				S7_SetRealAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalFloatTags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::STRING_TYPE:
			{
				int string_length = globalStringTags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key].length();
				S7_SetDIntAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset), string_length);
				for (int j = 0; j < string_length; j++) {
					S7_SetByteAt(s7_sharedData, static_cast<int>(s7_umap_datamapping[correspondingDataMappingKeys[i]].offset + 4 + j), globalStringTags[s7_umap_datamapping[correspondingDataMappingKeys[i]].tag_key][j]);
				}
			}
			break;
			default:
				break;
			}
		}
	}
	SetEvent(s7_ackEvent);
	WaitForSingleObject(s7_endEvent, INFINITE);
	ResetEvent(s7_endEvent);
	LogsUpdate(source::S7, Event::WRITE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Write Operation" });
	return 0;
}
int s7_operation_to_tag(byte s7_sharedData[], string operation_key) {
	int result = 0;
	if (!s7_umapServerOperation.count(operation_key)) {
		return -1;
		cerr << "opearation key not exist !" << endl;
	}
	if (s7_umapServerOperation[operation_key].operation_type == READ) {
		result = s7_read_to_tag(s7_sharedData, operation_key);
	}
	else {
		result = s7_write_to_tag(s7_sharedData, operation_key);
	}

	return 0;
}

int s7_stop_process()
{
	try
	{
		s7_processSignal(S7_PROCESS_SIGNAL_STOP);
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return -1;
	}
	return 0;
}

int s7_apply_action() {
	int result = 0;
	if (s7_socketOperation.load() == 0) { // if it's in no change state ===> begin
		result = s7_metadata_maps_to_child();
		if (result == 0) {
			LogsUpdate(source::S7, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
			s7_processSignal(S7_PROCESS_SIGNAL_BEGIN);
		}
	}
	else if (s7_socketOperation.load() == 2) { // process is terminated
		LogsUpdate(source::S7, Event::APPLY_ACTION, result::FAILURE, getFormattedTimestamp(), { "message","Apply Action Fail - Prcess Terminated" });
		result = -1;
	}
	else {
		string child_status = s7_get_child_process_status();
		if (child_status == "running") {
			result = s7_metadata_maps_to_child();
			if (result == 0) {
				LogsUpdate(source::S7, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
				s7_processSignal(S7_PROCESS_SIGNAL_RECONFIG);
			}
		}
		else if (child_status == "stopped") {
			LogsUpdate(source::S7, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
			s7_processSignal(S7_PROCESS_SIGNAL_START);
		}
		else if (child_status == "terminated") {
			LogsUpdate(source::S7, Event::APPLY_ACTION, result::FAILURE, getFormattedTimestamp(), { "message","Apply Action Fail - Prcess Terminated" });
			result = -1;
		}
	}
	return result;
}

int s7_SHM_updateServersStatusControl(byte s7_sharedData[], string key, string connectionControl, bool autoReconnect, bool autoReconnectChangeState) {
	json serverStatusControlJsonFull;
	if (S7_GetDIntAt(s7_sharedData, S7_SHM_DIAG_CONN_CONTROL_SIZE) == 0) {
		string statusJsonString = R"( {"type": "connectionStatusControl", "statuses": {}} )";
		try {
			LogsUpdate(source::S7, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Connection Status Control" });
			serverStatusControlJsonFull = json::parse(statusJsonString);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::S7, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Connection Status Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	else {
		std::string jsonStringFull(((char*)s7_sharedData) + S7_SHM_DIAG_CONN_CONTROL, S7_GetDIntAt(s7_sharedData, S7_SHM_DIAG_CONN_CONTROL_SIZE));
		try {
			LogsUpdate(source::S7, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Connection Status Control" });
			serverStatusControlJsonFull = json::parse(jsonStringFull);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::S7, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Connection Status Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}

	json statusJson;
	if (!autoReconnectChangeState) {
		statusJson[key]["connect_control"] = connectionControl;
		statusJson[key]["done"] = false;
	}
	else {
		statusJson[key]["auto_reconnect"] = autoReconnect;
	}
	serverStatusControlJsonFull["statuses"].update(statusJson, true);
	int size = storeJsonInSharedMemory(s7_sharedData, S7_SHM_DIAG_CONN_CONTROL, serverStatusControlJsonFull, S7_SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
	if (size) {
		S7_SetDIntAt(s7_sharedData, S7_SHM_DIAG_CONN_CONTROL_SIZE, size);
	}
	return size;
}
int s7_SHM_updateOperationsExecuteControl(byte s7_sharedData[], string key, string executeCommand) {
	json operationStatusControlJsonFull;
	if (S7_GetDIntAt(s7_sharedData, S7_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE) == 0) {
		string statusJsonString = R"( {"type": "execute", "statuses": {}} )";
		try {
			LogsUpdate(source::S7, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Operations Execute Control" });
			operationStatusControlJsonFull = json::parse(statusJsonString);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::S7, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Operations Execute Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	else {
		std::string jsonStringFull(((char*)s7_sharedData) + S7_SHM_DIAG_OP_EXECUTE_CONTROL, S7_GetDIntAt(s7_sharedData, S7_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE));
		try {
			LogsUpdate(source::S7, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Operations Execute Control" });
			operationStatusControlJsonFull = json::parse(jsonStringFull);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::S7, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Operations Execute Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}

	json statusJson;
	statusJson[key]["execute_command"] = executeCommand;
	statusJson[key]["done"] = false;


	operationStatusControlJsonFull["statuses"].update(statusJson, true);
	int size = storeJsonInSharedMemory(s7_sharedData, S7_SHM_DIAG_OP_EXECUTE_CONTROL, operationStatusControlJsonFull, S7_SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE);
	if (size) {
		S7_SetDIntAt(s7_sharedData, S7_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE, size);
	}
	return size;
}

string s7_umap_operation_read_value(const json& data) {
	json j = data;
	string operationKey = j["id"];
	if (!s7_umapServerOperation.count(operationKey)) {
		LogsUpdate(source::S7, Event::READ_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		return "";
	}
	typedef union {
		int32_t int32_val;
		uint16_t uint16_val;
		int16_t int16_val;
		uint8_t uint8_val;
		float float_val;
	} multi_t;

	multi_t Value[100] = { 0 };

	//read
	S7_SetDIntAt(s7_sharedData, S7_SHM_INDEX_START_INDEX, s7_umapServerOperation[operationKey].s7_myData_index); // index
	S7_SetByteAt(s7_sharedData, S7_SHM_DATA_TYPE_START_INDEX, s7_umapServerOperation[operationKey].data_size); // data type
	S7_SetByteAt(s7_sharedData, S7_SHM_RW_START_INDEX, READ); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(s7_sharedData, S7_SHM_NO_OF_VALUES_START_INDEX, s7_umapServerOperation[operationKey].no_of_addresses); // no of values
	string singleValue;
	for (int i = 0; i < s7_umapServerOperation[operationKey].no_of_addresses; i++)
	{
		SetEvent(s7_ackEvent);
		WaitForSingleObject(s7_endEvent, 5000);
		ResetEvent(s7_endEvent);

		switch (s7_umapServerOperation[operationKey].data_size)
		{
		case S7_PLC_DATA_TYPE_BOOLEAN:
		case S7_PLC_DATA_TYPE_BYTE:
			Value[i].uint8_val = S7_GetByteAt(s7_sharedData, S7_SHM_VALUE_START_INDEX + i);
			singleValue = to_string(Value[i].uint8_val);
			break;
		case S7_PLC_DATA_TYPE_INT:
			Value[i].int16_val = S7_GetIntAt(s7_sharedData, S7_SHM_VALUE_START_INDEX + (i * 2));
			singleValue = to_string(Value[i].int16_val);
			break;
		case S7_PLC_DATA_TYPE_DINT:
			Value[i].int32_val = S7_GetDIntAt(s7_sharedData, S7_SHM_VALUE_START_INDEX + (i * 4));
			singleValue = to_string(Value[i].int32_val);
			break;
		case S7_PLC_DATA_TYPE_UINT:
			Value[i].uint16_val = S7_GetUIntAt(s7_sharedData, S7_SHM_VALUE_START_INDEX + (i * 2));
			singleValue = to_string(Value[i].uint16_val);
			break;
		case S7_PLC_DATA_TYPE_REAL:
			Value[i].float_val = S7_GetRealAt(s7_sharedData, S7_SHM_VALUE_START_INDEX + (i * 4));
			singleValue = to_string(Value[i].float_val);
			break;
		default:
			break;
		}
	}

	LogsUpdate(source::S7, Event::READ_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Read Operation" });
	return singleValue;
}
int s7_umap_operation_write_value(const json& data) {
	json j = data;
	string operationKey = j["id"];
	if (!s7_umapServerOperation.count(operationKey)) {
		LogsUpdate(source::S7, Event::WRITE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		return -1;
	}
	typedef union {
		int32_t int32_val;
		uint16_t uint16_val;
		int16_t int16_val;
		uint8_t uint8_val;
		float float_val;
	} multi_t;

	multi_t Value[100] = { 0 };


	S7_SetDIntAt(s7_sharedData, S7_SHM_INDEX_START_INDEX, s7_umapServerOperation[operationKey].s7_myData_index); // index
	S7_SetByteAt(s7_sharedData, S7_SHM_DATA_TYPE_START_INDEX, s7_umapServerOperation[operationKey].data_size); // data type
	S7_SetByteAt(s7_sharedData, S7_SHM_RW_START_INDEX, WRITE); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(s7_sharedData, S7_SHM_NO_OF_VALUES_START_INDEX, s7_umapServerOperation[operationKey].no_of_addresses); // no of values
	for (int i = 0; i < s7_umapServerOperation[operationKey].no_of_addresses; i++)
	{
		switch (s7_umapServerOperation[operationKey].data_size)
		{
		case S7_PLC_DATA_TYPE_BOOLEAN:
		case S7_PLC_DATA_TYPE_BYTE:
			Value[i].uint8_val = j["value"];
			S7_SetByteAt(s7_sharedData, S7_SHM_VALUE_START_INDEX + i, Value[i].uint8_val);
			break;
		case S7_PLC_DATA_TYPE_INT:
			Value[i].int16_val = j["value"];
			S7_SetIntAt(s7_sharedData, S7_SHM_VALUE_START_INDEX + (i * 2), Value[i].int16_val);
			break;
		case S7_PLC_DATA_TYPE_DINT:
			Value[i].int32_val = j["value"];
			S7_SetDIntAt(s7_sharedData, S7_SHM_VALUE_START_INDEX + (i * 4), Value[i].int32_val);
			break;
		case S7_PLC_DATA_TYPE_UINT:
			Value[i].uint16_val = j["value"];
			S7_SetUIntAt(s7_sharedData, S7_SHM_VALUE_START_INDEX + (i * 2), Value[i].uint16_val);
			break;
		case S7_PLC_DATA_TYPE_REAL:
			Value[i].float_val = j["value"];
			S7_SetRealAt(s7_sharedData, S7_SHM_VALUE_START_INDEX + (i * 4), Value[i].float_val);
			break;
		default:
			break;
		}
	}
	SetEvent(s7_ackEvent);
	WaitForSingleObject(s7_endEvent, 5000);
	ResetEvent(s7_endEvent);
	LogsUpdate(source::S7, Event::WRITE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Write Operation" });
	return 0;

}
json s7_diagnostics_get_all()
{
	json configs(json::value_t::array);
	configs = s7_getDiagTillEnd();
	return configs;
}

int s7_operation_execute_order(const json& data)
{
	json j = data;
	string operationKey = j["id"];
	if (!s7_umapServerOperation.count(operationKey)) {
		LogsUpdate(source::S7, Event::EXECUTE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Sending Operation Execute Order Fail" });
		return -1;
	}
	int result = s7_SHM_updateOperationsExecuteControl(s7_sharedData, operationKey, "execute_once");
	if (result <= 0) {
		LogsUpdate(source::S7, Event::EXECUTE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Sending Operation Execute Order Fail" });
		return -2;
	}
	LogsUpdate(source::S7, Event::EXECUTE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Sending Operation Execute Order" });
	return 0;
}
int s7_server_connection_order(const json& data)
{
	json j = data;
	string serverKey = j["id"];
	if (!s7_umapServerConfig.count(serverKey)) {
		LogsUpdate(source::S7, Event::CONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Connection Order Fail - key not found" });
		return -1;
	}


	int result = s7_SHM_updateServersStatusControl(s7_sharedData, serverKey, "connect", false, false);
	if (result <= 0) {
		LogsUpdate(source::S7, Event::CONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Connection Order Fail" });
		return -2;
	}
	LogsUpdate(source::S7, Event::CONNECTION_ORDER, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Connection Order" });
	return 0;
}
int s7_server_disconnection_order(const json& data)
{
	json j = data;
	string serverKey = j["id"];
	if (!s7_umapServerConfig.count(serverKey)) {
		LogsUpdate(source::S7, Event::DISCONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Disconnection Order Fail - key not found" });
		return -1;
	}


	int result = s7_SHM_updateServersStatusControl(s7_sharedData, serverKey, "disconnect", false, false);
	if (result <= 0) {
		LogsUpdate(source::S7, Event::DISCONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Disconnection Order Fail" });
		return -2;
	}
	LogsUpdate(source::S7, Event::DISCONNECTION_ORDER, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Disconnection Order" });
	return 0;
}
int s7_server_reconnect_enable_order(const json& data)
{
	json j = data;
	string serverKey = j["id"];
	if (!s7_umapServerConfig.count(serverKey)) {
		LogsUpdate(source::S7, Event::RECONNECT_ENABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Enable Order Fail - key not found" });
		return -1;
	}


	int result = s7_SHM_updateServersStatusControl(s7_sharedData, serverKey, "", true, true);
	if (result <= 0) {
		LogsUpdate(source::S7, Event::RECONNECT_ENABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Enable Order Fail" });
		return -2;
	}
	LogsUpdate(source::S7, Event::RECONNECT_ENABLE, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Reconnection Enable Order" });
	return 0;
}
int s7_server_reconnect_disable_order(const json& data)
{
	json j = data;
	string serverKey = j["id"];
	if (!s7_umapServerConfig.count(serverKey)) {
		LogsUpdate(source::S7, Event::RECONNECT_DISABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Disable Order Fail - key not found" });
		return -1;
	}


	int result = s7_SHM_updateServersStatusControl(s7_sharedData, serverKey, "", false, true);
	if (result <= 0) {
		LogsUpdate(source::S7, Event::RECONNECT_DISABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Disable Order Fail" });
		return -2;
	}
	LogsUpdate(source::S7, Event::RECONNECT_DISABLE, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Reconnection Disable Order" });
	return 0;
}
json s7_get_operations_execute_count()
{
	json statuses(json::value_t::object);
	json parsedJson;
	if (S7_GetDIntAt(s7_sharedData, S7_SHM_DIAG_OP_EXECUTE_COUNT_SIZE) != 0) {
		std::string jsonString(((char*)s7_sharedData) + S7_SHM_DIAG_OP_EXECUTE_COUNT, S7_GetDIntAt(s7_sharedData, S7_SHM_DIAG_OP_EXECUTE_COUNT_SIZE));
		try {
			parsedJson = json::parse(jsonString);
			if (parsedJson.contains("statuses")) {
				statuses = parsedJson["statuses"];
			}
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::S7, Event::EXECUTE_COUNT, result::FAILURE, getFormattedTimestamp(), { "message","Execute Operation Count - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	LogsUpdate(source::S7, Event::EXECUTE_COUNT, result::SUCCESS, getFormattedTimestamp(), { "message","Execute Operation Count" });
	return statuses;
}
json s7_get_servers_connection_status()
{
	json statuses(json::value_t::object);
	json parsedJson;
	if (S7_GetDIntAt(s7_sharedData, S7_SHM_DIAG_CONN_STATUS_SIZE) != 0) {
		std::string jsonString(((char*)s7_sharedData) + S7_SHM_DIAG_CONN_STATUS, S7_GetDIntAt(s7_sharedData, S7_SHM_DIAG_CONN_STATUS_SIZE));
		try {
			parsedJson = json::parse(jsonString);
			if (parsedJson.contains("statuses")) {
				statuses = parsedJson["statuses"];
			}
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::S7, Event::CONNECTION_STATUS, result::FAILURE, getFormattedTimestamp(), { "message","Getting Connections Status - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	LogsUpdate(source::S7, Event::CONNECTION_STATUS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Connections Status" });
	return statuses;
}
json s7_get_servers_connection_status_full()
{
	json statuses;
	json key_connection = s7_get_servers_connection_status();
	for (auto& el : key_connection.items())
	{
		json status;
		status["key"] = el.key();
		if (el.value() == "Connected") {
			status["connection"] = 1;
		}
		else {
			status["connection"] = 0;
		}
		status["mandatory"] = INT(s7_umapServerConfig[el.key()].mandatory);
		statuses[el.key()] = status;
	}
	return statuses;
}

/***************************************** Modbus TCP Client *****************************************/
float mbtcpc_calculate_operation_mapping_memory_offset(int index, int byte_offset, int bit_offset, int operation_tag_length) {
	int sub_offset = 0;
	sub_offset = MBTCPC_SHM_VALUE_START_INDEX + (index * operation_tag_length) + byte_offset;
	return sub_offset + bit_offset / 10.0f;
}
int mbtcpc_init_sharedMemory_Events() {
	LogsUpdate(source::MBTCPC, Event::SHM_INITIALIZATION, result::Start, getFormattedTimestamp(), { "message","Init Shared Memory and Events" });

	// Create a memory-mapped file
	mbtcpc_hMapFile = CreateFileMapping(
		INVALID_HANDLE_VALUE,   // Use paging file
		NULL,                   // Default security
		PAGE_READWRITE,         // Read/write access
		0,                      // Maximum object size (high-order DWORD)
		MBTCPC_SHM_SIZE,               // Maximum object size (low-order DWORD)
		MBTCPC_SHM_NAME);              // Name of mapping object

	if (mbtcpc_hMapFile == NULL) {
		LogsUpdate(source::MBTCPC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create file mapping object" });
		std::cerr << "Could not create file mapping object (" << GetLastError() << ")" << std::endl;
		return 1;
	}


	// Map the file to the address space
	mbtcpc_sharedData = (byte*)MapViewOfFile(
		mbtcpc_hMapFile,               // Handle to map object
		FILE_MAP_ALL_ACCESS,    // Read/write permission
		0,
		0,
		MBTCPC_SHM_SIZE);

	if (mbtcpc_sharedData == NULL) {
		LogsUpdate(source::MBTCPC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not map view of file" });
		std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
		CloseHandle(mbtcpc_hMapFile);
		return 1;
	}

	//////////////////////////////////////////////// Shared Memory for Config ////////////////////////////////////////////////
	// Create a memory-mapped file
	mbtcpc_hMapFileConfig = CreateFileMapping(
		INVALID_HANDLE_VALUE,   // Use paging file
		NULL,                   // Default security
		PAGE_READWRITE,         // Read/write access
		0,                      // Maximum object size (high-order DWORD)
		MBTCPC_SHM_SIZE_CONFIG,               // Maximum object size (low-order DWORD)
		MBTCPC_SHM_NAME_CONFIG);              // Name of mapping object

	if (mbtcpc_hMapFileConfig == NULL) {
		LogsUpdate(source::MBTCPC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create file mapping object" });
		std::cerr << "Could not create file mapping object (" << GetLastError() << ")" << std::endl;
		return 1;
	}

	mbtcpc_sharedDataConfig = (byte*)MapViewOfFile(
		mbtcpc_hMapFileConfig,               // Handle to map object
		FILE_MAP_ALL_ACCESS,    // Read/write permission
		0,
		0,
		MBTCPC_SHM_SIZE_CONFIG);

	if (mbtcpc_sharedDataConfig == NULL) {
		LogsUpdate(source::MBTCPC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not map view of file" });
		std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
		CloseHandle(mbtcpc_hMapFileConfig);
		CloseHandle(mbtcpc_hMapFile);
		return 1;
	}
	//////////////////////////////////////////////// Shared Memory for Diagnostics ////////////////////////////////////////////////
	mbtcpc_diagQueuep = new mbtcpc_SharedMemoryQueue(MBTCPC_SHM_NAME_DIAG, 1);

	//////////////////////////////////////////////// Events ////////////////////////////////////////////////
	// Create event objects for synchronization
	mbtcpc_startEvent = CreateEvent(NULL, TRUE, FALSE, MBTCPC_EVENT_START);
	if (mbtcpc_startEvent == NULL) {
		LogsUpdate(source::MBTCPC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - START" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		UnmapViewOfFile(mbtcpc_sharedData);
		CloseHandle(mbtcpc_hMapFile);
		UnmapViewOfFile(mbtcpc_sharedDataConfig);
		CloseHandle(mbtcpc_hMapFileConfig);
		delete mbtcpc_diagQueuep;
		return 1;
	}
	mbtcpc_endEvent = CreateEvent(NULL, TRUE, FALSE, MBTCPC_EVENT_END);
	if (mbtcpc_endEvent == NULL) {
		LogsUpdate(source::MBTCPC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - END" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		CloseHandle(mbtcpc_startEvent);
		UnmapViewOfFile(mbtcpc_sharedData);
		CloseHandle(mbtcpc_hMapFile);
		UnmapViewOfFile(mbtcpc_sharedDataConfig);
		CloseHandle(mbtcpc_hMapFileConfig);
		delete mbtcpc_diagQueuep;
		return 1;
	}
	mbtcpc_ackEvent = CreateEvent(NULL, TRUE, FALSE, MBTCPC_EVENT_ACK);
	if (mbtcpc_ackEvent == NULL) {
		LogsUpdate(source::MBTCPC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - ACK" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		CloseHandle(mbtcpc_startEvent);
		CloseHandle(mbtcpc_endEvent);
		UnmapViewOfFile(mbtcpc_sharedData);
		CloseHandle(mbtcpc_hMapFile);
		UnmapViewOfFile(mbtcpc_sharedDataConfig);
		CloseHandle(mbtcpc_hMapFileConfig);
		delete mbtcpc_diagQueuep;
		return 1;
	}
	Sleep(100);
	LogsUpdate(source::MBTCPC, Event::SHM_INITIALIZATION, result::SUCCESS, getFormattedTimestamp(), { "message","Init Shared Memory and Events" });

}
int mbtcpc_load_all_configs(const json& data) {
	json j = data;
	string path = j["path"].get<string>();


	std::ifstream logFileRead(path);
	if (logFileRead.good()) {
		industrial_comm_config.clear();
		logFileRead >> industrial_comm_config;
		logFileRead.close();
	}
	else {
		LogsUpdate(source::MBTCPC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - Unable to open log file from parent" });
		std::cerr << "Unable to open log file from parent." << std::endl;
		return -1;
	}

	//check existance of all keys
	if (!industrial_comm_config.contains("industrial_communications")) {
		LogsUpdate(source::MBTCPC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain industrial_communications key" });
		std::cerr << "file doesn't contain industrial_communications key" << std::endl;
		return -1;
	}
	if (!industrial_comm_config["industrial_communications"].contains("MBTCPC")) {
		LogsUpdate(source::MBTCPC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain MBTCPC key indside the industrial_communications key" });
		std::cerr << "file doesn't contain MBTCPC key indside the industrial_communications key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["MBTCPC"].contains("servers")) {
		LogsUpdate(source::MBTCPC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain MBTCPC-servers key" });
		std::cerr << "file doesn't contain MBTCPC-servers key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["MBTCPC"].contains("operations")) {
		LogsUpdate(source::MBTCPC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain MBTCPC-operations key" });
		std::cerr << "file doesn't contain MBTCPC-operations key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["MBTCPC"].contains("operations_data_mapping")) {
		LogsUpdate(source::MBTCPC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain MBTCPC-operations_data_mapping key" });
		std::cerr << "file doesn't contain MBTCPC-operations_data_mapping key" << std::endl;
		return -1;
	}

	//clear the old meta data
	mbtcpc_umap_server_config_metadata.clear();
	mbtcpc_umap_operation_config_metadata.clear();
	mbtcpc_umap_operation_datamapping_config_metadata.clear();
	//load meta data
	mbtcpc_umap_server_config_metadata = industrial_comm_config["industrial_communications"]["MBTCPC"]["servers"];
	mbtcpc_umap_operation_config_metadata = industrial_comm_config["industrial_communications"]["MBTCPC"]["operations"];
	mbtcpc_umap_operation_datamapping_config_metadata = industrial_comm_config["industrial_communications"]["MBTCPC"]["operations_data_mapping"];
	LogsUpdate(source::MBTCPC, Event::CONFIG_LOAD, result::SUCCESS, getFormattedTimestamp(), { "message","load all configs" });
	return 0;
}
string mbtcpc_get_child_process_status()
{
	string status = "";

	if (mbtcpc_socketOperation.load() == 0) { // if it's in no change state ===> begin
		status = "not begin";
	}
	else { // process is terminated
		try
		{
			switch (mbtcpc_sharedData[MBTCPC_SHM_DIAG_MBTCPC_PROCESS_CONTROL_INDEX]) {
			case MBTCPC_PROCESS_CONTROL_START:
				status = "running";
				break;
			case MBTCPC_PROCESS_CONTROL_STOP:
				status = "stopped";
				break;
			case MBTCPC_PROCESS_CONTROL_TERMINATE:
				status = "terminated";
				break;
			case MBTCPC_PROCESS_CONTROL_RECONFIG:
				status = "reconfiguring";
				break;
			default:
				break;
			}
		}
		catch (const std::exception& e)
		{
			LogsUpdate(source::MBTCPC, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Getting Child Process Status Fail" });
			std::cerr << "Error: " << e.what() << std::endl;
		}
	}

	LogsUpdate(source::MBTCPC, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Child Process Status" });
	return status;
}
int mbtcpc_datamapping_metadata_to_config_umap(const json& data) {
	json j = data;
	mbtcpc_umap_datamapping[j["id"]].id = j["id"];
	mbtcpc_umap_datamapping[j["id"]].operation_key = j["operation_key"];
	mbtcpc_umap_datamapping[j["id"]].index = j["index"];
	mbtcpc_umap_datamapping[j["id"]].byte_offset = j["byte_offset"];
	mbtcpc_umap_datamapping[j["id"]].bit_offset = j["bit_offset"];
	mbtcpc_umap_datamapping[j["id"]].tag_key = j["tag_key"];
	mbtcpc_umap_datamapping[j["id"]].TagDataType = getDataTypeForKey(j["tag_key"]);
	int operation_tag_length = data_length_from_data_type(mbtcpc_umap_datamapping[j["id"]].TagDataType);
	mbtcpc_umap_datamapping[j["id"]].offset = mbtcpc_calculate_operation_mapping_memory_offset(j["index"], j["byte_offset"], j["bit_offset"], operation_tag_length);
	return 0;
}
void mbtcpc_myDataIndexCalaculation(json& operations) {
	int myDataIndex_bit = 0;
	int myDataIndex_register = 0;
	json tempOperations = operations; // Ensure deep copy

	for (json::iterator it = tempOperations.begin(); it != tempOperations.end(); ++it) {
		if (it->contains("data_type")) {
			int data_size = (*it)["data_type"];

			switch (data_size) {
			case MBTCPC_DATA_TYPE_REGISTERS:
			case MBTCPC_DATA_TYPE_INPUT_REGISTERS:
				if (operations.contains(it.key())) {
					operations[it.key()]["myData_index"] = myDataIndex_register;
					myDataIndex_register = myDataIndex_register  + (*it)["no_of_addresses"];
				}
				break;
			case MBTCPC_DATA_TYPE_BITS:
			case MBTCPC_DATA_TYPE_INPUT_BITS:
				if (operations.contains(it.key())) {
					operations[it.key()]["myData_index"] = myDataIndex_bit;
					myDataIndex_bit = myDataIndex_bit + (*it)["no_of_addresses"];

				}
				break;
			default:
				break;
			}
		}
	}
}
void mbtcpc_setDataToSharedMemory_fromJson(byte* sharedDataConfig, json& myJsonServers, json& myJsonOperations) {
	json fullConfig;
	fullConfig["servers"] = myJsonServers;
	fullConfig["operations"] = myJsonOperations;

	std::string jsonString = fullConfig.dump(); // Convert to string
	cout << jsonString << endl;
	if (jsonString.size() > MBTCPC_SHM_SIZE_CONFIG) {
		LogsUpdate(source::MBTCPC, Event::SHM_STORE, result::FAILURE, getFormattedTimestamp(), { "message","JSON file too large for shared memory" });
		std::cerr << "JSON file too large for shared memory" << std::endl;
		return;
	}
	memcpy(sharedDataConfig, jsonString.c_str(), jsonString.size() + 1); // +1 for null terminator
	LogsUpdate(source::MBTCPC, Event::SHM_STORE, result::SUCCESS, getFormattedTimestamp(), { "message","Setting Data To Shared Memory from Json" });

}

int mbtcpc_metadata_maps_to_child() {
	if (mbtcpc_umap_server_config_metadata.size() == 0 || mbtcpc_umap_operation_config_metadata.size() == 0) {
		LogsUpdate(source::MBTCPC, Event::SHM_STORE, result::FAILURE, getFormattedTimestamp(), { "message","metadata maps to child fail - metadata size is empty" });
		return -1;
	}
	json serversJson, operationsJson;
	vector<string> serverKeys, operationKeys, OperationDataMappingKeys;
	for (const auto& key_server : mbtcpc_umap_server_config_metadata) {
		serversJson[key_server.first]["id"] = key_server.second["id"];
		serversJson[key_server.first]["server_name"] = key_server.second["server_name"];
		serversJson[key_server.first]["ip"] = key_server.second["ip"];
		serversJson[key_server.first]["port"] = key_server.second["port"];
		serversJson[key_server.first]["timeout_sec"] = key_server.second["timeout_sec"];
		serversJson[key_server.first]["timeout_usec"] = key_server.second["timeout_usec"];
		serversJson[key_server.first]["mandatory"] = key_server.second["mandatory"];
		serversJson[key_server.first]["auto_reconnect"] = key_server.second["auto_reconnect"];
		serverKeys.push_back(key_server.first);
	}

	for (const auto& key_operation : mbtcpc_umap_operation_config_metadata) {
		operationsJson[key_operation.first]["id"] = key_operation.second["id"];
		operationsJson[key_operation.first]["server_key"] = key_operation.second["server_key"];
		operationsJson[key_operation.first]["start_address"] = key_operation.second["start_address"];
		operationsJson[key_operation.first]["data_type"] = key_operation.second["data_type"];
		operationsJson[key_operation.first]["no_of_addresses"] = key_operation.second["no_of_addresses"];
		operationsJson[key_operation.first]["operation_type"] = key_operation.second["operation_type"];
		operationsJson[key_operation.first]["operation_mode"] = key_operation.second["operation_mode"];
		operationsJson[key_operation.first]["on_write_new_value"] = key_operation.second["on_write_new_value"];
		operationsJson[key_operation.first]["cyclic_time"] = key_operation.second["cyclic_time"];
		operationsJson[key_operation.first]["on_change_bool_index"] = key_operation.second["on_change_bool_index"];
		operationKeys.push_back(key_operation.first);

	}


	mbtcpc_serverNames = new std::string[serversJson.size()];
	mbtcpc_serverIps = new std::string[serversJson.size()];
	int index = 0;
	// Initialize server configurations
	for (json::iterator it = serversJson.begin(); it != serversJson.end(); ++it) {
		mbtcpc_serverNames[index] = (*it)["server_name"];
		mbtcpc_serverIps[index] = (*it)["ip"];
		mbtcpc_umapServerConfig[it.key()].server_name = mbtcpc_serverNames[index].c_str();
		mbtcpc_umapServerConfig[it.key()].ip = mbtcpc_serverIps[index].c_str();
		mbtcpc_umapServerConfig[it.key()].port = (*it)["port"];
		mbtcpc_umapServerConfig[it.key()].timeout_sec = (*it)["timeout_sec"];
		mbtcpc_umapServerConfig[it.key()].timeout_usec = (*it)["timeout_usec"];
		mbtcpc_umapServerConfig[it.key()].mandatory = (*it)["mandatory"];
		mbtcpc_umapServerConfig[it.key()].auto_reconnect = (*it)["auto_reconnect"];
		index++;
	}

	mbtcpc_myDataIndexCalaculation(operationsJson);
	// Initialize server operations from JSON data
	for (json::iterator it = operationsJson.begin(); it != operationsJson.end(); ++it) {
		mbtcpc_umapServerOperation[it.key()].server_key = (*it)["server_key"];
		mbtcpc_umapServerOperation[it.key()].start_address = (*it)["start_address"];
		mbtcpc_umapServerOperation[it.key()].data_type = (*it)["data_type"];
		mbtcpc_umapServerOperation[it.key()].no_of_addresses = (*it)["no_of_addresses"];
		mbtcpc_umapServerOperation[it.key()].operation_type = (*it)["operation_type"];
		mbtcpc_umapServerOperation[it.key()].myData_index = (*it)["myData_index"];
		mbtcpc_umapServerOperation[it.key()].on_write_new_value = (*it)["on_write_new_value"];
		mbtcpc_umapServerOperation[it.key()].operation_mode = (*it)["operation_mode"];
		mbtcpc_umapServerOperation[it.key()].cyclic_time = (*it)["cyclic_time"];
		mbtcpc_umapServerOperation[it.key()].on_change_bool_index = (*it)["on_change_bool_index"];
	}
	mbtcpc_myDataIndexCalaculation(operationsJson);
	mbtcpc_setDataToSharedMemory_fromJson(mbtcpc_sharedDataConfig, serversJson, operationsJson);
	for (const auto& key_operationDataMapping : mbtcpc_umap_operation_datamapping_config_metadata) {
		mbtcpc_datamapping_metadata_to_config_umap(key_operationDataMapping.second);
		OperationDataMappingKeys.push_back(key_operationDataMapping.first);
	}
	if (serverKeys.size()) {
		for (int i = 0; i < serverKeys.size(); i++)
		{
			if (mbtcpc_umap_server_config_metadata.count(serverKeys[i])) {
				mbtcpc_umap_server_config_metadata[serverKeys[i]]["sync"] = 1;
			}
		}
	}
	if (operationKeys.size()) {
		for (int i = 0; i < operationKeys.size(); i++)
		{
			if (mbtcpc_umap_operation_config_metadata.count(operationKeys[i])) {
				mbtcpc_umap_operation_config_metadata[operationKeys[i]]["sync"] = 1;
			}
		}
	}
	if (OperationDataMappingKeys.size()) {
		for (int i = 0; i < OperationDataMappingKeys.size(); i++)
		{
			if (mbtcpc_umap_operation_datamapping_config_metadata.count(OperationDataMappingKeys[i])) {
				mbtcpc_umap_operation_datamapping_config_metadata[OperationDataMappingKeys[i]]["sync"] = 1;
			}
		}
	}
	LogsUpdate(source::MBTCPC, Event::SHM_STORE, result::SUCCESS, getFormattedTimestamp(), { "message","metadata maps to child" });
	return 0;
}
void mbtcpc_processSignal(int signal) {

	switch (signal)
	{
	case 0:
		//do nothing
		LogsUpdate(source::MBTCPC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Do Nothing" });
		mbtcpc_socketOperation.store(0);
		break;
	case 1:
		// begin
		LogsUpdate(source::MBTCPC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Begin" });
		mbtcpc_socketOperation.store(1);
		break;
	case 2:
		//terminate
		mbtcpc_sharedData[MBTCPC_SHM_DIAG_MBTCPC_PROCESS_CONTROL_INDEX] = MBTCPC_PROCESS_CONTROL_STOP;
		Sleep(3000);
		mbtcpc_socketOperation.store(2);
		LogsUpdate(source::MBTCPC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Terminate" });
		mbtcpc_sharedData[MBTCPC_SHM_DIAG_MBTCPC_PROCESS_CONTROL_INDEX] = MBTCPC_PROCESS_CONTROL_TERMINATE;
		break;
	case 3:
		// start
		if (mbtcpc_sharedData[MBTCPC_SHM_DIAG_MBTCPC_PROCESS_CONTROL_INDEX] == MBTCPC_PROCESS_CONTROL_STOP) {
			LogsUpdate(source::MBTCPC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Start" });
			mbtcpc_sharedData[MBTCPC_SHM_DIAG_MBTCPC_PROCESS_CONTROL_INDEX] = MBTCPC_PROCESS_CONTROL_START;
		}
		break;
	case 4:
		// stop
		LogsUpdate(source::MBTCPC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Stop" });
		mbtcpc_sharedData[MBTCPC_SHM_DIAG_MBTCPC_PROCESS_CONTROL_INDEX] = MBTCPC_PROCESS_CONTROL_STOP;
		break;
	case 5:
		//reconfig
		LogsUpdate(source::MBTCPC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Reconfig" });
		mbtcpc_sharedData[MBTCPC_SHM_DIAG_MBTCPC_PROCESS_CONTROL_INDEX] = MBTCPC_PROCESS_CONTROL_RECONFIG;
		break;
	default:
		LogsUpdate(source::MBTCPC, Event::SIGNAL_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Unknown signal received" });
		std::cerr << "Unknown signal received (MBTCPC): " << signal << std::endl;
		break;
	}
}

int mbtcpc_runChildProcess() {

	// Get the parent process's starting directory
	wchar_t parentDirectory[MAX_PATH];
	GetCurrentDirectory(MAX_PATH, parentDirectory);

	// Start the child process
	STARTUPINFO si1 = { sizeof(si1) };
	PROCESS_INFORMATION pi1;
	ZeroMemory(&si1, sizeof(si1));
	si1.cb = sizeof(si1);

	bool startIndex = false;
	bool terminateIndex = false;
	DWORD exitCode;
	while (true) {

		switch (mbtcpc_socketOperation.load())
		{
		case 1:
		{
			std::string cmdLine1s = "IPC_Child_Modbus_Client.exe" + (string)" ";  // Pass parameters to the child process
			std::wstring cmdLine1ws(cmdLine1s.begin(), cmdLine1s.end());
			cmdLine1ws.append(MBTCPC_SHM_NAME_CONFIG); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(L"1"); // add shared memory operations name and events names config name with id to the arguments of the child
			cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(MBTCPC_SHM_NAME_DIAG); // add shared memory diagnostics name to the arguments of the child and default size is 100 KB


			if (!CreateProcess(
				NULL,   // Name of the child process executable
				(LPWSTR)cmdLine1ws.c_str(),           // Command line
				NULL,           // Process handle not inheritable
				NULL,           // Thread handle not inheritable
				FALSE,          // Set handle inheritance to FALSE
				0,              // No creation flags
				NULL,           // Use parent's environment block
				parentDirectory,// Use parent's starting directory
				&si1,            // Pointer to STARTUPINFO structure
				&pi1)) {         // Pointer to PROCESS_INFORMATION structure
				LogsUpdate(source::MBTCPC, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Create Process failed" });
				std::cerr << "CreateProcess failed (" << GetLastError() << ")" << std::endl;
				UnmapViewOfFile(mbtcpc_sharedData);
				CloseHandle(mbtcpc_hMapFile);
				return 1;
			}
			LogsUpdate(source::MBTCPC, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Running Child Process" });
			//Sleep(100);// Wait for a brief period to allow the child process to initialize

			//mbtcpc_sharedData[MBTCPC_SHM_SIZE - 1] = 1;   // to stop the cyclic operation and the communication update the value to 0

			//thread t1(my_handler, mbtcpc_sharedData, MBTCPC_SHM_SIZE - 1);


			/************************************** MBTCPC_final (Begin) ************************************************/

				// Set the system timer resolution to 1 millisecond
				//timeBeginPeriod(1);
			WaitForSingleObject(mbtcpc_startEvent, 5000);
			ResetEvent(mbtcpc_startEvent);

			mbtcpc_sharedData[MBTCPC_SHM_DIAG_MBTCPC_PROCESS_CONTROL_INDEX] = MBTCPC_PROCESS_CONTROL_START;
			startIndex = true;
			while (mbtcpc_sharedData[MBTCPC_SHM_DIAG_MBTCPC_PROCESS_CONTROL_INDEX] != MBTCPC_PROCESS_CONTROL_TERMINATE) {
				switch (mbtcpc_sharedData[MBTCPC_SHM_DIAG_MBTCPC_PROCESS_CONTROL_INDEX])
				{
				case MBTCPC_PROCESS_CONTROL_START:
				case MBTCPC_PROCESS_CONTROL_STOP:
					GetExitCodeProcess(pi1.hProcess, &exitCode);
					if (exitCode != STILL_ACTIVE) {
						LogsUpdate(source::MBTCPC, Event::CHILD_PROCESS, result::Terminated, getFormattedTimestamp(), { "message","Child process exited" });
						std::cout << "Child process exited with code: " << exitCode << "\n";
						mbtcpc_processSignal(2);
						break;
					}
					Sleep(1000); // Poll every second
					break;
				case MBTCPC_PROCESS_CONTROL_RECONFIG:
					ResetEvent(mbtcpc_startEvent);
					ResetEvent(mbtcpc_endEvent);
					ResetEvent(mbtcpc_ackEvent);
					WaitForSingleObject(pi1.hProcess, INFINITE);

					//CloseHandle(pi1.hProcess);
					//CloseHandle(pi1.hThread);
					ZeroMemory(&pi1, sizeof(PROCESS_INFORMATION));

					cmdLine1s = "IPC_Child_Modbus_Client.exe" + (string)" ";  // Pass parameters to the child process
					cmdLine1ws.assign(cmdLine1s.begin(), cmdLine1s.end());
					cmdLine1ws.append(MBTCPC_SHM_NAME_CONFIG); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(L"1"); // add shared memory operations name and events names config name with id to the arguments of the child
					cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(MBTCPC_SHM_NAME_DIAG); // add shared memory diagnostics name to the arguments of the child and default size is 100 KB

					mbtcpc_sharedData[MBTCPC_SHM_DIAG_MBTCPC_PROCESS_CONTROL_INDEX] = MBTCPC_PROCESS_CONTROL_START;

					if (!CreateProcess(
						NULL,   // Name of the child process executable
						(LPWSTR)cmdLine1ws.c_str(),           // Command line
						NULL,           // Process handle not inheritable
						NULL,           // Thread handle not inheritable
						FALSE,          // Set handle inheritance to FALSE
						0,              // No creation flags
						NULL,           // Use parent's environment block
						parentDirectory,// Use parent's starting directory
						&si1,            // Pointer to STARTUPINFO structure
						&pi1)) {         // Pointer to PROCESS_INFORMATION structure
						LogsUpdate(source::MBTCPC, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Create Process failed" });
						std::cerr << "CreateProcess failed (" << GetLastError() << ")" << std::endl;
						UnmapViewOfFile(mbtcpc_sharedData);
						CloseHandle(mbtcpc_hMapFile);
						UnmapViewOfFile(mbtcpc_sharedDataConfig);
						CloseHandle(mbtcpc_hMapFileConfig);
						delete mbtcpc_diagQueuep;
						return 1;
					}
					LogsUpdate(source::MBTCPC, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Running Child Process" });
					WaitForSingleObject(mbtcpc_startEvent, 5000);
					ResetEvent(mbtcpc_startEvent);
					break;

				default:
					std::cerr << "Unsupported Process control flag " << mbtcpc_sharedData[MBTCPC_SHM_DIAG_MBTCPC_PROCESS_CONTROL_INDEX] << std::endl;
					break;
				}

			}
			// Restore the original system timer resolution
			//timeEndPeriod(1);
			SetEvent(mbtcpc_ackEvent);
			ResetEvent(mbtcpc_startEvent);
			ResetEvent(mbtcpc_endEvent);
			ResetEvent(mbtcpc_ackEvent);
			WaitForSingleObject(pi1.hProcess, INFINITE);
			//setDiagToJsonFileTillEnd();
			//t1.detach();

			// Clean up
			delete mbtcpc_diagQueuep;
			CloseHandle(mbtcpc_startEvent);
			CloseHandle(mbtcpc_endEvent);
			CloseHandle(mbtcpc_ackEvent);
			UnmapViewOfFile(mbtcpc_sharedData);
			UnmapViewOfFile(mbtcpc_sharedDataConfig);
			CloseHandle(mbtcpc_hMapFile);
			CloseHandle(mbtcpc_hMapFileConfig);
			CloseHandle(pi1.hProcess);
			CloseHandle(pi1.hThread);

			// Clean up allocated memory
			delete[] mbtcpc_serverNames;
			delete[] mbtcpc_serverIps;

			terminateIndex = true;
			LogsUpdate(source::MBTCPC, Event::CHILD_PROCESS, result::Terminated, getFormattedTimestamp(), { "message","Child process exited" });


		}
		break;
		default:
			break;
		}
		if (terminateIndex) {
			break;
		}
	}

	return 0;
}

int mbtcpc_read_to_tag(byte mbtcpc_sharedData[], string operation_key) {
	if (!mbtcpc_umapServerOperation.count(operation_key)) {
		LogsUpdate(source::MBTCPC, Event::READ_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		cerr << "opearation key not exist !" << endl;
		return -1;
	}
	vector <string> correspondingDataMappingKeys;
	for (const auto& key_DataMapping : mbtcpc_umap_datamapping) {
		if (key_DataMapping.second.operation_key == operation_key) {
			correspondingDataMappingKeys.push_back(key_DataMapping.first);
		}
	}
	S7_SetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_INDEX_START_INDEX, mbtcpc_umapServerOperation[operation_key].myData_index); // index
	S7_SetByteAt(mbtcpc_sharedData, MBTCPC_SHM_DATA_TYPE_START_INDEX, mbtcpc_umapServerOperation[operation_key].data_type); // data type
	S7_SetByteAt(mbtcpc_sharedData, MBTCPC_SHM_RW_START_INDEX, READ); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_NO_OF_VALUES_START_INDEX, mbtcpc_umapServerOperation[operation_key].no_of_addresses); // no of values

	SetEvent(mbtcpc_ackEvent);
	WaitForSingleObject(mbtcpc_endEvent, INFINITE);
	ResetEvent(mbtcpc_endEvent);

	if (correspondingDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingDataMappingKeys.size(); i++) {
			switch (mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].TagDataType)
			{
			case TagDataType::BYTE_TYPE:
				globalByteTags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetByteAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::SINT_TYPE:
				globalSIntTags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetSIntAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::BOOL_TYPE:
			{
				int byte_sub_offset = static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset);
				int bit_sub_offset = static_cast<int>(round((mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset - byte_sub_offset) * 10));
				globalBoolTags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = (S7_GetIntAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset)) >> bit_sub_offset) & 1;
			}
			break;
			case TagDataType::INT_TYPE:
				globalInt16Tags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetIntAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::INT32_TYPE:
				globalInt32Tags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetDIntAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::INT64_TYPE:
				globalInt64Tags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetLIntAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::FLOAT_TYPE:
				globalFloatTags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetRealAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::WORD_TYPE:
				globalWordTags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetUIntAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;

			case TagDataType::STRING_TYPE:
			{
				string Value_str;
				int string_length = S7_GetDIntAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				Value_str = "";
				for (int j = 0; j < string_length; j++) {
					Value_str += S7_GetByteAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset + 4 + j));
				}
				globalStringTags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = Value_str;
			}
			break;
			default:
				break;
			}
		}
	}
	LogsUpdate(source::MBTCPC, Event::READ_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Read Operation" });
	return 0;
}
int mbtcpc_write_to_tag(byte mbtcpc_sharedData[], string operation_key) {

	if (!mbtcpc_umapServerOperation.count(operation_key)) {
		LogsUpdate(source::MBTCPC, Event::WRITE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		cerr << "opearation key not exist !" << endl;
		return -1;
	}

	vector<string> correspondingDataMappingKeys;
	for (const auto& key_operationDataMapping : mbtcpc_umap_operation_datamapping_config_metadata) {
		if (key_operationDataMapping.second["operation_key"] == operation_key) {
			correspondingDataMappingKeys.push_back(key_operationDataMapping.first);
		}
	}

	S7_SetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_INDEX_START_INDEX, mbtcpc_umapServerOperation[operation_key].myData_index); // index
	S7_SetByteAt(mbtcpc_sharedData, MBTCPC_SHM_DATA_TYPE_START_INDEX, mbtcpc_umapServerOperation[operation_key].data_type); // data type
	S7_SetByteAt(mbtcpc_sharedData, MBTCPC_SHM_RW_START_INDEX, WRITE); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_NO_OF_VALUES_START_INDEX, mbtcpc_umapServerOperation[operation_key].no_of_addresses); // no of values

	if (correspondingDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingDataMappingKeys.size(); i++) {
			switch (mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].TagDataType)
			{
			case TagDataType::BYTE_TYPE:
				S7_SetByteAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalByteTags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::SINT_TYPE:
				S7_SetSIntAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalSIntTags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::BOOL_TYPE:
			{
				int byte_sub_offset = static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset);
				int bit_sub_offset = static_cast<int>(round((mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset - byte_sub_offset) * 10));
				S7_SetBitAt(mbtcpc_sharedData, byte_sub_offset, bit_sub_offset, globalBoolTags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
			}
			break;
			case TagDataType::INT_TYPE:
				S7_SetIntAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt16Tags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::WORD_TYPE:
				S7_SetUIntAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalWordTags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::INT32_TYPE:
				S7_SetDIntAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt32Tags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::INT64_TYPE:
				S7_SetLIntAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt64Tags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::FLOAT_TYPE:
				S7_SetRealAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalFloatTags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::STRING_TYPE:
			{
				int string_length = globalStringTags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key].length();
				S7_SetDIntAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset), string_length);
				for (int j = 0; j < string_length; j++) {
					S7_SetByteAt(mbtcpc_sharedData, static_cast<int>(mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset + 4 + j), globalStringTags[mbtcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key][j]);
				}
			}
			break;
			default:
				break;
			}
		}
	}
	SetEvent(mbtcpc_ackEvent);
	WaitForSingleObject(mbtcpc_endEvent, INFINITE);
	ResetEvent(mbtcpc_endEvent);
	LogsUpdate(source::MBTCPC, Event::WRITE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Write Operation" });
	return 0;
}
int mbtcpc_operation_to_tag(byte mbtcpc_sharedData[], string operation_key) {
	int result = 0;
	if (!mbtcpc_umapServerOperation.count(operation_key)) {
		return -1;
		cerr << "opearation key not exist !" << endl;
	}
	if (mbtcpc_umapServerOperation[operation_key].operation_type == READ) {
		result = mbtcpc_read_to_tag(mbtcpc_sharedData, operation_key);
	}
	else {
		result = mbtcpc_write_to_tag(mbtcpc_sharedData, operation_key);
	}

	return 0;
}

int mbtcpc_apply_action() {
	int result = 0;
	if (mbtcpc_socketOperation.load() == 0) { // if it's in no change state ===> begin
		result = mbtcpc_metadata_maps_to_child();
		if (result == 0) {
			LogsUpdate(source::MBTCPC, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
			mbtcpc_processSignal(MBTCPC_PROCESS_SIGNAL_BEGIN);
		}
	}
	else if (mbtcpc_socketOperation.load() == 2) { // process is terminated
		LogsUpdate(source::MBTCPC, Event::APPLY_ACTION, result::FAILURE, getFormattedTimestamp(), { "message","Apply Action Fail - Prcess Terminated" });
		result = -1;
	}
	else {
		string child_status = mbtcpc_get_child_process_status();
		if (child_status == "running") {
			result = mbtcpc_metadata_maps_to_child();
			if (result == 0) {
				LogsUpdate(source::MBTCPC, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
				mbtcpc_processSignal(MBTCPC_PROCESS_SIGNAL_RECONFIG);
			}
		}
		else if (child_status == "stopped") {
			LogsUpdate(source::MBTCPC, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
			mbtcpc_processSignal(MBTCPC_PROCESS_SIGNAL_START);
		}
		else if (child_status == "terminated") {
			LogsUpdate(source::MBTCPC, Event::APPLY_ACTION, result::FAILURE, getFormattedTimestamp(), { "message","Apply Action Fail - Prcess Terminated" });
			result = -1;
		}
	}
	return result;
}

int mbtcpc_umap_operation_data_mapping_config_add(const json& data)
{
	LogsUpdate(source::MBTCPC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding operation data mapping" });

	json j = data;
	j["sync"] = 0;
	mbtcpc_umap_operation_datamapping_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int mbtcpc_umap_operation_data_mapping_config_delete(const json& data)
{
	LogsUpdate(source::MBTCPC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete operation data mapping" });

	json j = data;
	mbtcpc_umap_operation_datamapping_config_metadata.erase(j["id"].get<string>());
	return 0;
}
json mbtcpc_umap_operation_data_mapping_config_get(const json& data)
{
	LogsUpdate(source::MBTCPC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting operation data mapping" });

	json j = data;
	json config(json::value_t::object);
	config = mbtcpc_umap_operation_datamapping_config_metadata[j["id"].get<string>()];
	return config;
}
json mbtcpc_umap_operation_data_mapping_config_get_all()
{
	LogsUpdate(source::MBTCPC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all operation data mapping" });

	json configs(json::value_t::array);
	for (const auto& key_operationDataMapping : mbtcpc_umap_operation_datamapping_config_metadata) {
		configs.push_back(key_operationDataMapping.second);
	}
	//if (mbtcpc_umap_operation_datamapping_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int mbtcpc_umap_operation_data_mapping_config_delete_all()
{
	LogsUpdate(source::MBTCPC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all operation data mapping" });
	mbtcpc_umap_operation_datamapping_config_metadata.clear();
	return 0;
}

int mbtcpc_umap_operation_config_add(const json& data)
{
	LogsUpdate(source::MBTCPC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding operation" });

	json j = data;
	j["sync"] = 0;
	mbtcpc_umap_operation_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int mbtcpc_umap_operation_config_delete(const json& data)
{
	LogsUpdate(source::MBTCPC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete operation" });

	json j = data;
	mbtcpc_umap_operation_config_metadata.erase(j["id"].get<string>());
	vector<string> correspondingOpsDataMappingKeys;
	for (const auto& key_operationDataMapping : mbtcpc_umap_operation_datamapping_config_metadata) {
		if (key_operationDataMapping.second["operation_key"] == j["id"].get<string>()) {
			correspondingOpsDataMappingKeys.push_back(key_operationDataMapping.first);
		}
	}
	if (correspondingOpsDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingOpsDataMappingKeys.size(); i++) {
			json temp;
			temp["id"] = correspondingOpsDataMappingKeys[i];
			mbtcpc_umap_operation_data_mapping_config_delete(temp);
		}
	}
	return 0;
}
json mbtcpc_umap_operation_config_get(const json& data)
{
	LogsUpdate(source::MBTCPC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting operation" });

	json j = data;
	json config(json::value_t::object);
	config = mbtcpc_umap_operation_config_metadata[j["id"].get<string>()];
	return config;
}
json mbtcpc_umap_operation_config_get_all()
{
	LogsUpdate(source::MBTCPC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all operations" });

	json configs(json::value_t::array);
	for (const auto& key_operation : mbtcpc_umap_operation_config_metadata) {
		configs.push_back(key_operation.second);
	}
	//if (mbtcpc_umap_operation_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int mbtcpc_umap_operation_config_delete_all()
{
	LogsUpdate(source::MBTCPC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all operations" });

	int result = 0;
	mbtcpc_umap_operation_config_metadata.clear();
	result |= mbtcpc_umap_operation_data_mapping_config_delete_all();
	return result;
}

int mbtcpc_umap_server_config_add(const json& data)
{
	LogsUpdate(source::MBTCPC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding server" });

	json j = data;
	j["sync"] = 0;
	mbtcpc_umap_server_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int mbtcpc_umap_server_config_delete(const json& data)
{
	LogsUpdate(source::MBTCPC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete server" });

	json j = data;
	mbtcpc_umap_server_config_metadata.erase(j["id"].get<string>());
	vector<string> correspondingOperationsKeys;
	for (const auto& key_operation : mbtcpc_umap_operation_config_metadata) {
		if (key_operation.second["server_key"] == j["id"].get<string>()) {
			correspondingOperationsKeys.push_back(key_operation.first);
		}
	}
	if (correspondingOperationsKeys.size() > 0) {
		for (int i = 0; i < correspondingOperationsKeys.size(); i++) {
			json temp;
			temp["id"] = correspondingOperationsKeys[i];
			mbtcpc_umap_operation_config_delete(temp);
		}
	}
	return 0;
}
json mbtcpc_umap_server_config_get(const json& data)
{
	LogsUpdate(source::MBTCPC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting server" });
	json j = data;
	json config(json::value_t::object);
	config = mbtcpc_umap_server_config_metadata[j["id"].get<string>()];
	return config;
}
json mbtcpc_umap_server_config_get_all()
{
	LogsUpdate(source::MBTCPC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all servers" });
	json configs(json::value_t::array);
	for (const auto& key_server : mbtcpc_umap_server_config_metadata) {
		configs.push_back(key_server.second);
	}
	//if (mbtcpc_umap_server_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int mbtcpc_umap_server_config_delete_all()
{
	LogsUpdate(source::MBTCPC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all servers" });

	int result = 0;
	mbtcpc_umap_server_config_metadata.clear();
	result |= mbtcpc_umap_operation_config_delete_all();
	return result;
}
json mbtcpc_umaps_configs_get_all_metadata()
{
	json configs(json::value_t::object);
	configs["servers"] = mbtcpc_umap_server_config_get_all();
	configs["operations"] = mbtcpc_umap_operation_config_get_all();
	configs["operations_data_mapping"] = mbtcpc_umap_operation_data_mapping_config_get_all();
	LogsUpdate(source::MBTCPC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all metadata" });
	
	return configs;
}
json mbtcpc_umaps_configs_get_all()
{
	json configs(json::value_t::object);
	configs = industrial_comm_config["industrial_communications"]["MBTCPC"];
	LogsUpdate(source::MBTCPC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all data" });
	return configs;
}

json mbtcpc_getDiagTillEnd() {
	int result = 0;
	json jsonData;
	json fullJsonData;
	while (true) {
		result = mbtcpc_diagQueuep->pop(jsonData);
		// Step 4: Parse the JSON string back to JSON object
		if (result != 0) {
			break;
		}

		// Append new log entry
		fullJsonData.push_back(jsonData);
	}
	LogsUpdate(source::MBTCPC, Event::DIAGNOSTICS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Diagnostics" });
	return fullJsonData;

}

int mbtcpc_save_all_configs(const json& data) {
	json j = data;
	string path = j["path"].get<string>();

	std::ifstream logFileRead(path);
	if (logFileRead.good()) {
		industrial_comm_config.clear();
		logFileRead >> industrial_comm_config;
		logFileRead.close();
	}

	industrial_comm_config["industrial_communications"]["MBTCPC"]["servers"] = mbtcpc_umap_server_config_metadata;
	industrial_comm_config["industrial_communications"]["MBTCPC"]["operations"] = mbtcpc_umap_operation_config_metadata;
	industrial_comm_config["industrial_communications"]["MBTCPC"]["operations_data_mapping"] = mbtcpc_umap_operation_datamapping_config_metadata;
	// Write updated log data back to file
	std::ofstream logFile(path);
	if (logFile.is_open()) {
		logFile << industrial_comm_config.dump(4); // Indent with 4 spaces for readability
		logFile.close();
	}
	else {
		LogsUpdate(source::MBTCPC, Event::CONFIG_SAVE, result::FAILURE, getFormattedTimestamp(), { "message","save all configs fail - Unable to open log file from parent" });
		std::cerr << "Unable to open log file from parent." << std::endl;
		return -1;
	}
	LogsUpdate(source::MBTCPC, Event::CONFIG_SAVE, result::SUCCESS, getFormattedTimestamp(), { "message","save all configs" });
	return 0;
}

int mbtcpc_stop_process()
{
	try
	{
		mbtcpc_processSignal(MBTCPC_PROCESS_SIGNAL_STOP);
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return -1;
	}
	return 0;
}

int mbtcpc_SHM_updateServersStatusControl(byte mbtcpc_sharedData[], string key, string connectionControl, bool autoReconnect, bool autoReconnectChangeState) {
	json serverStatusControlJsonFull;
	if (S7_GetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_DIAG_CONN_CONTROL_SIZE) == 0) {
		string statusJsonString = R"( {"type": "connectionStatusControl", "statuses": {}} )";
		try {
			LogsUpdate(source::MBTCPC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Connection Status Control" });
			serverStatusControlJsonFull = json::parse(statusJsonString);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::MBTCPC, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Connection Status Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	else {
		std::string jsonStringFull(((char*)mbtcpc_sharedData) + MBTCPC_SHM_DIAG_CONN_CONTROL, S7_GetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_DIAG_CONN_CONTROL_SIZE));
		try {
			LogsUpdate(source::MBTCPC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Connection Status Control" });
			serverStatusControlJsonFull = json::parse(jsonStringFull);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::MBTCPC, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Connection Status Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}

	json statusJson;
	if (!autoReconnectChangeState) {
		statusJson[key]["connect_control"] = connectionControl;
		statusJson[key]["done"] = false;
	}
	else {
		statusJson[key]["auto_reconnect"] = autoReconnect;
	}
	serverStatusControlJsonFull["statuses"].update(statusJson, true);
	int size = storeJsonInSharedMemory(mbtcpc_sharedData, MBTCPC_SHM_DIAG_CONN_CONTROL, serverStatusControlJsonFull, MBTCPC_SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
	if (size) {
		S7_SetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_DIAG_CONN_CONTROL_SIZE, size);
	}
	return size;
}
int mbtcpc_SHM_updateOperationsExecuteControl(byte mbtcpc_sharedData[], string key, string executeCommand) {
	json operationStatusControlJsonFull;
	if (S7_GetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE) == 0) {
		string statusJsonString = R"( {"type": "execute", "statuses": {}} )";
		try {
			LogsUpdate(source::MBTCPC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Operations Execute Control" });
			operationStatusControlJsonFull = json::parse(statusJsonString);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::MBTCPC, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Operations Execute Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	else {
		std::string jsonStringFull(((char*)mbtcpc_sharedData) + MBTCPC_SHM_DIAG_OP_EXECUTE_CONTROL, S7_GetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE));
		try {
			LogsUpdate(source::MBTCPC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Operations Execute Control" });
			operationStatusControlJsonFull = json::parse(jsonStringFull);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::MBTCPC, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Operations Execute Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}

	json statusJson;
	statusJson[key]["execute_command"] = executeCommand;
	statusJson[key]["done"] = false;


	operationStatusControlJsonFull["statuses"].update(statusJson, true);
	int size = storeJsonInSharedMemory(mbtcpc_sharedData, MBTCPC_SHM_DIAG_OP_EXECUTE_CONTROL, operationStatusControlJsonFull, MBTCPC_SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE);
	if (size) {
		S7_SetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE, size);
	}
	return size;
}

string mbtcpc_umap_operation_read_value(const json& data) {
	json j = data;
	string operationKey = j["id"];
	if (!mbtcpc_umapServerOperation.count(operationKey)) {
		LogsUpdate(source::MBTCPC, Event::READ_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		return "";
	}
	typedef union {
		uint16_t uint16_val;
		uint8_t uint8_val;
	} multi_t;

	multi_t Value[100] = { 0 };

	//read
	S7_SetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_INDEX_START_INDEX, mbtcpc_umapServerOperation[operationKey].myData_index); // index
	S7_SetByteAt(mbtcpc_sharedData, MBTCPC_SHM_DATA_TYPE_START_INDEX, mbtcpc_umapServerOperation[operationKey].data_type); // data type
	S7_SetByteAt(mbtcpc_sharedData, MBTCPC_SHM_RW_START_INDEX, READ); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_NO_OF_VALUES_START_INDEX, mbtcpc_umapServerOperation[operationKey].no_of_addresses); // no of values
	string singleValue;
	for (int i = 0; i < mbtcpc_umapServerOperation[operationKey].no_of_addresses; i++)
	{
		SetEvent(mbtcpc_ackEvent);
		WaitForSingleObject(mbtcpc_endEvent, INFINITE);
		ResetEvent(mbtcpc_endEvent);

		switch (mbtcpc_umapServerOperation[operationKey].data_type)
		{
		case MBTCPC_DATA_TYPE_BITS:
		case MBTCPC_DATA_TYPE_INPUT_BITS:
			Value[i].uint8_val = S7_GetByteAt(mbtcpc_sharedData, MBTCPC_SHM_VALUE_START_INDEX + i);
			singleValue = to_string(Value[i].uint8_val);
			break;
		case MBTCPC_DATA_TYPE_REGISTERS:
		case MBTCPC_DATA_TYPE_INPUT_REGISTERS:
			Value[i].uint16_val = S7_GetUIntAt(mbtcpc_sharedData, MBTCPC_SHM_VALUE_START_INDEX + (i * 2));
			singleValue = to_string(Value[i].uint16_val);
			break;
		default:
			break;
		}
	}

	LogsUpdate(source::MBTCPC, Event::READ_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Read Operation" });
	return singleValue;
}
int mbtcpc_umap_operation_write_value(const json& data) {
	json j = data;
	string operationKey = j["id"];
	if (!mbtcpc_umapServerOperation.count(operationKey)) {
		LogsUpdate(source::MBTCPC, Event::WRITE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		return -1;
	}
	typedef union {
		uint16_t uint16_val;
		uint8_t uint8_val;
	} multi_t;

	multi_t Value[100] = { 0 };


	S7_SetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_INDEX_START_INDEX, mbtcpc_umapServerOperation[operationKey].myData_index); // index
	S7_SetByteAt(mbtcpc_sharedData, MBTCPC_SHM_DATA_TYPE_START_INDEX, mbtcpc_umapServerOperation[operationKey].data_type); // data type
	S7_SetByteAt(mbtcpc_sharedData, MBTCPC_SHM_RW_START_INDEX, WRITE); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_NO_OF_VALUES_START_INDEX, mbtcpc_umapServerOperation[operationKey].no_of_addresses); // no of values
	for (int i = 0; i < mbtcpc_umapServerOperation[operationKey].no_of_addresses; i++)
	{
		switch (mbtcpc_umapServerOperation[operationKey].data_type)
		{
		case MBTCPC_DATA_TYPE_BITS:
			Value[i].uint8_val = j["value"];
			S7_SetByteAt(mbtcpc_sharedData, MBTCPC_SHM_VALUE_START_INDEX + i, Value[i].uint8_val);
			break;
		case MBTCPC_DATA_TYPE_REGISTERS:
			Value[i].uint16_val = j["value"];
			S7_SetUIntAt(mbtcpc_sharedData, MBTCPC_SHM_VALUE_START_INDEX + (i * 2), Value[i].uint16_val);
			break;
		default:
			break;
		}
	}
	SetEvent(mbtcpc_ackEvent);
	WaitForSingleObject(mbtcpc_endEvent, 5000);
	ResetEvent(mbtcpc_endEvent);
	LogsUpdate(source::MBTCPC, Event::WRITE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Write Operation" });
	return 0;

}
json mbtcpc_diagnostics_get_all()
{
	json configs(json::value_t::array);
	configs = mbtcpc_getDiagTillEnd();
	return configs;
}

int mbtcpc_operation_execute_order(const json& data)
{
	json j = data;
	string operationKey = j["id"];
	if (!mbtcpc_umapServerOperation.count(operationKey)) {
		LogsUpdate(source::MBTCPC, Event::EXECUTE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Sending Operation Execute Order Fail" });
		return -1;
	}
	int result = mbtcpc_SHM_updateOperationsExecuteControl(mbtcpc_sharedData, operationKey, "execute_once");
	if (result <= 0) {
		LogsUpdate(source::MBTCPC, Event::EXECUTE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Sending Operation Execute Order Fail" });
		return -2;
	}
	LogsUpdate(source::MBTCPC, Event::EXECUTE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Sending Operation Execute Order" });
	return 0;
}
int mbtcpc_server_connection_order(const json& data)
{
	json j = data;
	string serverKey = j["id"];
	if (!mbtcpc_umapServerConfig.count(serverKey)) {
		LogsUpdate(source::MBTCPC, Event::CONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Connection Order Fail - key not found" });
		return -1;
	}


	int result = mbtcpc_SHM_updateServersStatusControl(mbtcpc_sharedData, serverKey, "connect", false, false);
	if (result <= 0) {
		LogsUpdate(source::MBTCPC, Event::CONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Connection Order Fail" });
		return -2;
	}
	LogsUpdate(source::MBTCPC, Event::CONNECTION_ORDER, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Connection Order" });
	return 0;
}
int mbtcpc_server_disconnection_order(const json& data)
{
	json j = data;
	string serverKey = j["id"];
	if (!mbtcpc_umapServerConfig.count(serverKey)) {
		LogsUpdate(source::MBTCPC, Event::DISCONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Disconnection Order Fail - key not found" });
		return -1;
	}


	int result = mbtcpc_SHM_updateServersStatusControl(mbtcpc_sharedData, serverKey, "disconnect", false, false);
	if (result <= 0) {
		LogsUpdate(source::MBTCPC, Event::DISCONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Disconnection Order Fail" });
		return -2;
	}
	LogsUpdate(source::MBTCPC, Event::DISCONNECTION_ORDER, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Disconnection Order" });
	return 0;
}
int mbtcpc_server_reconnect_enable_order(const json& data)
{
	json j = data;
	string serverKey = j["id"];
	if (!mbtcpc_umapServerConfig.count(serverKey)) {
		LogsUpdate(source::MBTCPC, Event::RECONNECT_ENABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Enable Order Fail - key not found" });
		return -1;
	}


	int result = mbtcpc_SHM_updateServersStatusControl(mbtcpc_sharedData, serverKey, "", true, true);
	if (result <= 0) {
		LogsUpdate(source::MBTCPC, Event::RECONNECT_ENABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Enable Order Fail" });
		return -2;
	}
	LogsUpdate(source::MBTCPC, Event::RECONNECT_ENABLE, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Reconnection Enable Order" });
	return 0;
}
int mbtcpc_server_reconnect_disable_order(const json& data)
{
	json j = data;
	string serverKey = j["id"];
	if (!mbtcpc_umapServerConfig.count(serverKey)) {
		LogsUpdate(source::MBTCPC, Event::RECONNECT_DISABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Disable Order Fail - key not found" });
		return -1;
	}


	int result = mbtcpc_SHM_updateServersStatusControl(mbtcpc_sharedData, serverKey, "", false, true);
	if (result <= 0) {
		LogsUpdate(source::MBTCPC, Event::RECONNECT_DISABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Disable Order Fail" });
		return -2;
	}
	LogsUpdate(source::MBTCPC, Event::RECONNECT_DISABLE, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Reconnection Disable Order" });
	return 0;
}
json mbtcpc_get_operations_execute_count()
{
	json statuses(json::value_t::object);
	json parsedJson;
	if (S7_GetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_DIAG_OP_EXECUTE_COUNT_SIZE) != 0) {
		std::string jsonString(((char*)mbtcpc_sharedData) + MBTCPC_SHM_DIAG_OP_EXECUTE_COUNT, S7_GetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_DIAG_OP_EXECUTE_COUNT_SIZE));
		try {
			parsedJson = json::parse(jsonString);
			if (parsedJson.contains("statuses")) {
				statuses = parsedJson["statuses"];
			}
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::MBTCPC, Event::EXECUTE_COUNT, result::FAILURE, getFormattedTimestamp(), { "message","Execute Operation Count - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	LogsUpdate(source::MBTCPC, Event::EXECUTE_COUNT, result::SUCCESS, getFormattedTimestamp(), { "message","Execute Operation Count" });
	return statuses;
}
json mbtcpc_get_servers_connection_status()
{
	json statuses(json::value_t::object);
	json parsedJson;
	if (S7_GetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_DIAG_CONN_STATUS_SIZE) != 0) {
		std::string jsonString(((char*)mbtcpc_sharedData) + MBTCPC_SHM_DIAG_CONN_STATUS, S7_GetDIntAt(mbtcpc_sharedData, MBTCPC_SHM_DIAG_CONN_STATUS_SIZE));
		try {
			parsedJson = json::parse(jsonString);
			if (parsedJson.contains("statuses")) {
				statuses = parsedJson["statuses"];
			}
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::MBTCPC, Event::CONNECTION_STATUS, result::FAILURE, getFormattedTimestamp(), { "message","Getting Connections Status - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	LogsUpdate(source::MBTCPC, Event::CONNECTION_STATUS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Connections Status" });
	return statuses;
}
json mbtcpc_get_servers_connection_status_full()
{
	json statuses;
	json key_connection = mbtcpc_get_servers_connection_status();
	for (auto& el : key_connection.items())
	{
		json status;
		status["key"] = el.key();
		if (el.value() == "Connected") {
			status["connection"] = 1;
		}
		else {
			status["connection"] = 0;
		}
		status["mandatory"] = INT(mbtcpc_umapServerConfig[el.key()].mandatory);
		statuses[el.key()] = status;
	}
	return statuses;
}

/***************************************** OPCUA *****************************************/
float opcua_calculate_operation_mapping_memory_offset(int index, int byte_offset, int bit_offset, int operation_tag_length) {
	int sub_offset = 0;
	sub_offset = OPCUA_SHM_VALUE_START_INDEX + (index * operation_tag_length) + byte_offset;
	return sub_offset + bit_offset / 10.0f;
}
int opcua_init_sharedMemory_Events() {
	LogsUpdate(source::OPCUA, Event::SHM_INITIALIZATION, result::Start, getFormattedTimestamp(), { "message","Init Shared Memory and Events" });

	// Create a memory-mapped file
	opcua_hMapFile = CreateFileMapping(
		INVALID_HANDLE_VALUE,   // Use paging file
		NULL,                   // Default security
		PAGE_READWRITE,         // Read/write access
		0,                      // Maximum object size (high-order DWORD)
		OPCUA_SHM_SIZE,               // Maximum object size (low-order DWORD)
		OPCUA_SHM_NAME);              // Name of mapping object

	if (opcua_hMapFile == NULL) {
		LogsUpdate(source::OPCUA, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create file mapping object" });
		std::cerr << "Could not create file mapping object (" << GetLastError() << ")" << std::endl;
		return 1;
	}


	// Map the file to the address space
	opcua_sharedData = (byte*)MapViewOfFile(
		opcua_hMapFile,               // Handle to map object
		FILE_MAP_ALL_ACCESS,    // Read/write permission
		0,
		0,
		OPCUA_SHM_SIZE);

	if (opcua_sharedData == NULL) {
		LogsUpdate(source::OPCUA, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not map view of file" });
		std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
		CloseHandle(opcua_hMapFile);
		return 1;
	}

	//////////////////////////////////////////////// Shared Memory for Config ////////////////////////////////////////////////
	// Create a memory-mapped file
	opcua_hMapFileConfig = CreateFileMapping(
		INVALID_HANDLE_VALUE,   // Use paging file
		NULL,                   // Default security
		PAGE_READWRITE,         // Read/write access
		0,                      // Maximum object size (high-order DWORD)
		OPCUA_SHM_SIZE_CONFIG,               // Maximum object size (low-order DWORD)
		OPCUA_SHM_NAME_CONFIG);              // Name of mapping object

	if (opcua_hMapFileConfig == NULL) {
		LogsUpdate(source::OPCUA, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create file mapping object" });
		std::cerr << "Could not create file mapping object (" << GetLastError() << ")" << std::endl;
		return 1;
	}

	opcua_sharedDataConfig = (byte*)MapViewOfFile(
		opcua_hMapFileConfig,               // Handle to map object
		FILE_MAP_ALL_ACCESS,    // Read/write permission
		0,
		0,
		OPCUA_SHM_SIZE_CONFIG);

	if (opcua_sharedDataConfig == NULL) {
		LogsUpdate(source::OPCUA, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not map view of file" });
		std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
		CloseHandle(opcua_hMapFileConfig);
		CloseHandle(opcua_hMapFile);
		return 1;
	}
	//////////////////////////////////////////////// Shared Memory for Diagnostics ////////////////////////////////////////////////
	opcua_diagQueuep = new opcua_SharedMemoryQueue(OPCUA_SHM_NAME_DIAG, 1);

	//////////////////////////////////////////////// Events ////////////////////////////////////////////////
	// Create event objects for synchronization
	opcua_startEvent = CreateEvent(NULL, TRUE, FALSE, OPCUA_EVENT_START);
	if (opcua_startEvent == NULL) {
		LogsUpdate(source::OPCUA, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - START" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		UnmapViewOfFile(opcua_sharedData);
		CloseHandle(opcua_hMapFile);
		UnmapViewOfFile(opcua_sharedDataConfig);
		CloseHandle(opcua_hMapFileConfig);
		delete opcua_diagQueuep;
		return 1;
	}
	opcua_endEvent = CreateEvent(NULL, TRUE, FALSE, OPCUA_EVENT_END);
	if (opcua_endEvent == NULL) {
		LogsUpdate(source::OPCUA, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - END" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		CloseHandle(opcua_startEvent);
		UnmapViewOfFile(opcua_sharedData);
		CloseHandle(opcua_hMapFile);
		UnmapViewOfFile(opcua_sharedDataConfig);
		CloseHandle(opcua_hMapFileConfig);
		delete opcua_diagQueuep;
		return 1;
	}
	opcua_ackEvent = CreateEvent(NULL, TRUE, FALSE, OPCUA_EVENT_ACK);
	if (opcua_ackEvent == NULL) {
		LogsUpdate(source::OPCUA, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - ACK" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		CloseHandle(opcua_startEvent);
		CloseHandle(opcua_endEvent);
		UnmapViewOfFile(opcua_sharedData);
		CloseHandle(opcua_hMapFile);
		UnmapViewOfFile(opcua_sharedDataConfig);
		CloseHandle(opcua_hMapFileConfig);
		delete opcua_diagQueuep;
		return 1;
	}
	Sleep(100);
	LogsUpdate(source::OPCUA, Event::SHM_INITIALIZATION, result::SUCCESS, getFormattedTimestamp(), { "message","Init Shared Memory and Events" });

}
int opcua_load_all_configs(const json& data) {
	json j = data;
	string path = j["path"].get<string>();


	std::ifstream logFileRead(path);
	if (logFileRead.good()) {
		industrial_comm_config.clear();
		logFileRead >> industrial_comm_config;
		logFileRead.close();
	}
	else {
		LogsUpdate(source::OPCUA, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - Unable to open log file from parent" });
		std::cerr << "Unable to open log file from parent." << std::endl;
		return -1;
	}

	//check existance of all keys
	if (!industrial_comm_config.contains("industrial_communications")) {
		LogsUpdate(source::OPCUA, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain industrial_communications key" });
		std::cerr << "file doesn't contain industrial_communications key" << std::endl;
		return -1;
	}
	if (!industrial_comm_config["industrial_communications"].contains("OPCUA")) {
		LogsUpdate(source::OPCUA, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain OPCUA key indside the industrial_communications key" });
		std::cerr << "file doesn't contain OPCUA key indside the industrial_communications key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["OPCUA"].contains("servers")) {
		LogsUpdate(source::OPCUA, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain OPCUA-servers key" });
		std::cerr << "file doesn't contain OPCUA-servers key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["OPCUA"].contains("operations")) {
		LogsUpdate(source::OPCUA, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain OPCUA-operations key" });
		std::cerr << "file doesn't contain OPCUA-operations key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["OPCUA"].contains("operations_data_mapping")) {
		LogsUpdate(source::OPCUA, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain OPCUA-operations_data_mapping key" });
		std::cerr << "file doesn't contain OPCUA-operations_data_mapping key" << std::endl;
		return -1;
	}

	//clear the old meta data
	opcua_umap_server_config_metadata.clear();
	opcua_umap_operation_config_metadata.clear();
	opcua_umap_operation_datamapping_config_metadata.clear();
	//load meta data
	opcua_umap_server_config_metadata = industrial_comm_config["industrial_communications"]["OPCUA"]["servers"];
	opcua_umap_operation_config_metadata = industrial_comm_config["industrial_communications"]["OPCUA"]["operations"];
	opcua_umap_operation_datamapping_config_metadata = industrial_comm_config["industrial_communications"]["OPCUA"]["operations_data_mapping"];
	LogsUpdate(source::OPCUA, Event::CONFIG_LOAD, result::SUCCESS, getFormattedTimestamp(), { "message","load all configs" });
	return 0;
}
string opcua_get_child_process_status()
{
	string status = "";

	if (opcua_socketOperation.load() == 0) { // if it's in no change state ===> begin
		status = "not begin";
	}
	else { // process is terminated
		try
		{
			switch (opcua_sharedData[OPCUA_SHM_DIAG_OPCUA_PROCESS_CONTROL_INDEX]) {
			case OPCUA_PROCESS_CONTROL_START:
				status = "running";
				break;
			case OPCUA_PROCESS_CONTROL_STOP:
				status = "stopped";
				break;
			case OPCUA_PROCESS_CONTROL_TERMINATE:
				status = "terminated";
				break;
			case OPCUA_PROCESS_CONTROL_RECONFIG:
				status = "reconfiguring";
				break;
			default:
				break;
			}
		}
		catch (const std::exception& e)
		{
			LogsUpdate(source::OPCUA, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Getting Child Process Status Fail" });
			std::cerr << "Error: " << e.what() << std::endl;
		}
	}


	LogsUpdate(source::OPCUA, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Child Process Status" });
	return status;
}
int opcua_datamapping_metadata_to_config_umap(const json& data) {
	json j = data;
	opcua_umap_datamapping[j["id"]].id = j["id"];
	opcua_umap_datamapping[j["id"]].operation_key = j["operation_key"];
	opcua_umap_datamapping[j["id"]].index = j["index"];
	opcua_umap_datamapping[j["id"]].byte_offset = j["byte_offset"];
	opcua_umap_datamapping[j["id"]].bit_offset = j["bit_offset"];
	opcua_umap_datamapping[j["id"]].tag_key = j["tag_key"];
	opcua_umap_datamapping[j["id"]].TagDataType = getDataTypeForKey(j["tag_key"]);
	int operation_tag_length = data_length_from_data_type(opcua_umap_datamapping[j["id"]].TagDataType);
	opcua_umap_datamapping[j["id"]].offset = opcua_calculate_operation_mapping_memory_offset(j["index"], j["byte_offset"], j["bit_offset"], operation_tag_length);
	return 0;
}

void opcua_myDataIndexCalaculation(json& operations) {
	int myDataIndex_byte = 0;
	int myDataIndex_int = 0;
	int myDataIndex_dint = 0;
	int myDataIndex_longlong = 0;
	int myDataIndex_float = 0;
	int myDataIndex_bool = 0;
	int myDataIndex_string = 0;
	json tempOperations = operations; // Ensure deep copy

	for (json::iterator it = tempOperations.begin(); it != tempOperations.end(); ++it) {
		if (it->contains("data_type")) {
			int data_size = (*it)["data_type"];
			if ((*it)["node_id"]["typeString"]["enable"]) {
				opcua_umapServerOperation[it.key()].node_id.no_of_addresses = 1;
			}
			else {
				opcua_umapServerOperation[it.key()].node_id.no_of_addresses = (*it)["node_id"]["no_of_addresses"];
			}
			switch (data_size) {
			case OPCUA_PLC_DATA_TYPE_BIT:
				if (operations.contains(it.key())) {
					operations[it.key()]["myData_index"] = myDataIndex_bool;
					myDataIndex_bool = myDataIndex_bool + opcua_umapServerOperation[it.key()].node_id.no_of_addresses;
				}
				break;
			case OPCUA_PLC_DATA_TYPE_BYTE:
				if (operations.contains(it.key())) {
					operations[it.key()]["myData_index"] = myDataIndex_byte;
					myDataIndex_byte = myDataIndex_byte + opcua_umapServerOperation[it.key()].node_id.no_of_addresses;
				}
				break;
			case OPCUA_PLC_DATA_TYPE_INT:
				if (operations.contains(it.key())) {
					operations[it.key()]["myData_index"] = myDataIndex_int;
					myDataIndex_int = myDataIndex_int + opcua_umapServerOperation[it.key()].node_id.no_of_addresses;
				}
				break;
			case OPCUA_PLC_DATA_TYPE_DINT:
				if (operations.contains(it.key())) {
					operations[it.key()]["myData_index"] = myDataIndex_dint;
					myDataIndex_dint = myDataIndex_dint + opcua_umapServerOperation[it.key()].node_id.no_of_addresses;
				}
				break;
			case OPCUA_PLC_DATA_TYPE_STRING:
				if (operations.contains(it.key())) {
					operations[it.key()]["myData_index"] = myDataIndex_string;
					myDataIndex_string = myDataIndex_string + opcua_umapServerOperation[it.key()].node_id.no_of_addresses;
				}
				break;
			case OPCUA_PLC_DATA_TYPE_REAL:
				if (operations.contains(it.key())) {
					operations[it.key()]["myData_index"] = myDataIndex_float;
					myDataIndex_float = myDataIndex_float + opcua_umapServerOperation[it.key()].node_id.no_of_addresses;
				}
				break;
			case OPCUA_PLC_DATA_TYPE_LONGLONG:
				if (operations.contains(it.key())) {
					operations[it.key()]["myData_index"] = myDataIndex_longlong;
					myDataIndex_longlong = myDataIndex_longlong + opcua_umapServerOperation[it.key()].node_id.no_of_addresses;
				}
				break;
			default:
				break;
			}
		}
	}
}
void opcua_setDataToSharedMemory_fromJson(byte* sharedDataConfig, json& myJsonServers, json& myJsonOperations) {
	json fullConfig;
	fullConfig["servers"] = myJsonServers;
	fullConfig["operations"] = myJsonOperations;

	std::string jsonString = fullConfig.dump(); // Convert to string
	cout << jsonString << endl;
	if (jsonString.size() > OPCUA_SHM_SIZE_CONFIG) {
		LogsUpdate(source::OPCUA, Event::SHM_STORE, result::FAILURE, getFormattedTimestamp(), { "message","JSON file too large for shared memory" });
		std::cerr << "JSON file too large for shared memory" << std::endl;
		return;
	}
	memcpy(sharedDataConfig, jsonString.c_str(), jsonString.size() + 1); // +1 for null terminator
	LogsUpdate(source::OPCUA, Event::SHM_STORE, result::SUCCESS, getFormattedTimestamp(), { "message","Setting Data To Shared Memory from Json" });

}
int opcua_metadata_maps_to_child() {
	if (opcua_umap_server_config_metadata.size() == 0 || opcua_umap_operation_config_metadata.size() == 0) {
		LogsUpdate(source::OPCUA, Event::SHM_STORE, result::FAILURE, getFormattedTimestamp(), { "message","metadata maps to child fail - metadata size is empty" });
		return -1;
	}
	json serversJson, operationsJson;
	vector<string> serverKeys, operationKeys, OperationDataMappingKeys;
	for (const auto& key_server : opcua_umap_server_config_metadata) {
		serversJson[key_server.first]["id"] = key_server.second["id"];
		serversJson[key_server.first]["server_name"] = key_server.second["server_name"];
		serversJson[key_server.first]["transport_protocol"] = key_server.second["transport_protocol"];
		serversJson[key_server.first]["ip"] = key_server.second["ip"];
		serversJson[key_server.first]["port"] = key_server.second["port"];
		serversJson[key_server.first]["security"]["enable"] = key_server.second["security_enable"];
		serversJson[key_server.first]["security"]["policy"] = key_server.second["security_policy"];
		serversJson[key_server.first]["security"]["signWithEncryption"] = key_server.second["security_signWithEncryption"];
		serversJson[key_server.first]["mandatory"] = key_server.second["mandatory"];
		serversJson[key_server.first]["auto_reconnect"] = key_server.second["auto_reconnect"];
		serverKeys.push_back(key_server.first);
	}
	for (const auto& key_operation : opcua_umap_operation_config_metadata) {
		operationsJson[key_operation.first]["id"] = key_operation.second["id"];
		operationsJson[key_operation.first]["server_key"] = key_operation.second["server_key"];
		operationsJson[key_operation.first]["name_space"]["typeNum"] = key_operation.second["nameSpace_typeNum"];
		operationsJson[key_operation.first]["name_space"]["typeString"]["enable"] = key_operation.second["nameSpace_typeString_enable"];
		operationsJson[key_operation.first]["name_space"]["typeString"]["value"] = key_operation.second["nameSpace_typeString_value"];
		operationsJson[key_operation.first]["node_id"]["typeNum"] = key_operation.second["nodeId_typeNum"];
		operationsJson[key_operation.first]["node_id"]["no_of_addresses"] = key_operation.second["nodeId_noOfAddresses"];
		operationsJson[key_operation.first]["node_id"]["typeString"]["enable"] = key_operation.second["nodeId_typeString_enable"];
		operationsJson[key_operation.first]["node_id"]["typeString"]["value"] = key_operation.second["nodeId_typeString_value"];
		operationsJson[key_operation.first]["data_type"] = key_operation.second["data_type"];
		operationsJson[key_operation.first]["operation_type"] = key_operation.second["operation_type"];
		operationsJson[key_operation.first]["max_no_of_trials"] = key_operation.second["max_no_of_trials"];
		operationsJson[key_operation.first]["operation_mode"] = key_operation.second["operation_mode"];
		operationsJson[key_operation.first]["on_write_new_value"] = key_operation.second["on_write_new_value"];
		operationsJson[key_operation.first]["cyclic_time"] = key_operation.second["cyclic_time"];
		operationsJson[key_operation.first]["on_change_bool_index"] = key_operation.second["on_change_bool_index"];
		operationKeys.push_back(key_operation.first);

	}

	// Initialize server configurations
	for (json::iterator it = serversJson.begin(); it != serversJson.end(); ++it) {
		opcua_umapServerConfig[it.key()].server_name = (*it)["server_name"];
		opcua_umapServerConfig[it.key()].transport_protocol = (*it)["transport_protocol"];
		opcua_umapServerConfig[it.key()].ip = (*it)["ip"];
		opcua_umapServerConfig[it.key()].port = (*it)["port"];
		opcua_umapServerConfig[it.key()].security.enable = (*it)["security"]["enable"];
		opcua_umapServerConfig[it.key()].security.policy = (*it)["security"]["policy"];
		opcua_umapServerConfig[it.key()].security.signWithEncryption = (*it)["security"]["signWithEncryption"];
		opcua_umapServerConfig[it.key()].mandatory = (*it)["mandatory"];
		opcua_umapServerConfig[it.key()].auto_reconnect = (*it)["auto_reconnect"];
	}

	opcua_myDataIndexCalaculation(operationsJson);
	// Initialize server operations from JSON data
	for (json::iterator it = operationsJson.begin(); it != operationsJson.end(); ++it) {
		if ((*it)["node_id"]["typeString"]["enable"]) {
			opcua_umapServerOperation[it.key()].node_id.no_of_addresses = 1;
		}

		opcua_umapServerOperation[it.key()].server_key = (*it)["server_key"];
		opcua_umapServerOperation[it.key()].node_id.typeNum = (*it)["node_id"]["typeNum"];
		opcua_umapServerOperation[it.key()].node_id.no_of_addresses = (*it)["node_id"]["no_of_addresses"];
		opcua_umapServerOperation[it.key()].node_id.typeString.enable = (*it)["node_id"]["typeString"]["enable"];
		opcua_umapServerOperation[it.key()].node_id.typeString.value = (*it)["node_id"]["typeString"]["value"];
		opcua_umapServerOperation[it.key()].name_space.typeNum = (*it)["name_space"]["typeNum"];
		opcua_umapServerOperation[it.key()].name_space.typeString.enable = (*it)["name_space"]["typeString"]["enable"];
		opcua_umapServerOperation[it.key()].name_space.typeString.value = (*it)["name_space"]["typeString"]["value"];
		opcua_umapServerOperation[it.key()].data_type = (*it)["data_type"];
		opcua_umapServerOperation[it.key()].operation_type = (*it)["operation_type"];
		opcua_umapServerOperation[it.key()].myData_index = (*it)["myData_index"];
		opcua_umapServerOperation[it.key()].max_no_of_trials = (*it)["max_no_of_trials"];
		opcua_umapServerOperation[it.key()].on_write_new_value = (*it)["on_write_new_value"];
		opcua_umapServerOperation[it.key()].operation_mode = (*it)["operation_mode"];
		opcua_umapServerOperation[it.key()].cyclic_time = (*it)["cyclic_time"];
		opcua_umapServerOperation[it.key()].on_change_bool_index = (*it)["on_change_bool_index"];
	}
	opcua_myDataIndexCalaculation(operationsJson);
	opcua_setDataToSharedMemory_fromJson(opcua_sharedDataConfig, serversJson, operationsJson);
	for (const auto& key_operationDataMapping : opcua_umap_operation_datamapping_config_metadata) {
		opcua_datamapping_metadata_to_config_umap(key_operationDataMapping.second);
		OperationDataMappingKeys.push_back(key_operationDataMapping.first);
	}
	if (serverKeys.size()) {
		for (int i = 0; i < serverKeys.size(); i++)
		{
			if (opcua_umap_server_config_metadata.count(serverKeys[i])) {
				opcua_umap_server_config_metadata[serverKeys[i]]["sync"] = 1;
			}
		}
	}
	if (operationKeys.size()) {
		for (int i = 0; i < operationKeys.size(); i++)
		{
			if (opcua_umap_operation_config_metadata.count(operationKeys[i])) {
				opcua_umap_operation_config_metadata[operationKeys[i]]["sync"] = 1;
			}
		}
	}
	if (OperationDataMappingKeys.size()) {
		for (int i = 0; i < OperationDataMappingKeys.size(); i++)
		{
			if (opcua_umap_operation_datamapping_config_metadata.count(OperationDataMappingKeys[i])) {
				opcua_umap_operation_datamapping_config_metadata[OperationDataMappingKeys[i]]["sync"] = 1;
			}
		}
	}
	LogsUpdate(source::OPCUA, Event::SHM_STORE, result::SUCCESS, getFormattedTimestamp(), { "message","metadata maps to child" });
	return 0;
}
void opcua_processSignal(int signal) {

	switch (signal)
	{
	case 0:
		//do nothing
		LogsUpdate(source::OPCUA, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Do Nothing" });
		opcua_socketOperation.store(0);
		break;
	case 1:
		// begin
		LogsUpdate(source::OPCUA, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Begin" });
		opcua_socketOperation.store(1);
		break;
	case 2:
		//terminate
		opcua_sharedData[OPCUA_SHM_DIAG_OPCUA_PROCESS_CONTROL_INDEX] = OPCUA_PROCESS_CONTROL_STOP;
		Sleep(3000);
		opcua_socketOperation.store(2);
		LogsUpdate(source::OPCUA, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Terminate" });
		opcua_sharedData[OPCUA_SHM_DIAG_OPCUA_PROCESS_CONTROL_INDEX] = OPCUA_PROCESS_CONTROL_TERMINATE;
		break;
	case 3:
		// start
		if (opcua_sharedData[OPCUA_SHM_DIAG_OPCUA_PROCESS_CONTROL_INDEX] == OPCUA_PROCESS_CONTROL_STOP) {
			LogsUpdate(source::OPCUA, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Start" });
			opcua_sharedData[OPCUA_SHM_DIAG_OPCUA_PROCESS_CONTROL_INDEX] = OPCUA_PROCESS_CONTROL_START;
		}
		break;
	case 4:
		// stop
		LogsUpdate(source::OPCUA, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Stop" });
		opcua_sharedData[OPCUA_SHM_DIAG_OPCUA_PROCESS_CONTROL_INDEX] = OPCUA_PROCESS_CONTROL_STOP;
		break;
	case 5:
		//reconfig
		LogsUpdate(source::OPCUA, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Reconfig" });
		opcua_sharedData[OPCUA_SHM_DIAG_OPCUA_PROCESS_CONTROL_INDEX] = OPCUA_PROCESS_CONTROL_RECONFIG;
		break;
	default:
		LogsUpdate(source::OPCUA, Event::SIGNAL_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Unknown signal received" });
		std::cerr << "Unknown signal received (OPCUA): " << signal << std::endl;
		break;
	}
}
int opcua_runChildProcess() {

	// Get the parent process's starting directory
	wchar_t parentDirectory[MAX_PATH];
	GetCurrentDirectory(MAX_PATH, parentDirectory);

	// Start the child process
	STARTUPINFO si1 = { sizeof(si1) };
	PROCESS_INFORMATION pi1;
	ZeroMemory(&si1, sizeof(si1));
	si1.cb = sizeof(si1);

	bool startIndex = false;
	bool terminateIndex = false;
	DWORD exitCode;
	while (true) {

		switch (opcua_socketOperation.load())
		{
		case 1:
		{
			std::string cmdLine1s = "IPC_Child_OPCUA.exe" + (string)" ";  // Pass parameters to the child process
			std::wstring cmdLine1ws(cmdLine1s.begin(), cmdLine1s.end());
			cmdLine1ws.append(OPCUA_SHM_NAME_CONFIG); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(L"1"); // add shared memory operations name and events names config name with id to the arguments of the child
			cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(OPCUA_SHM_NAME_DIAG); // add shared memory diagnostics name to the arguments of the child and default size is 100 KB


			if (!CreateProcess(
				NULL,   // Name of the child process executable
				(LPWSTR)cmdLine1ws.c_str(),           // Command line
				NULL,           // Process handle not inheritable
				NULL,           // Thread handle not inheritable
				FALSE,          // Set handle inheritance to FALSE
				0,              // No creation flags
				NULL,           // Use parent's environment block
				parentDirectory,// Use parent's starting directory
				&si1,            // Pointer to STARTUPINFO structure
				&pi1)) {         // Pointer to PROCESS_INFORMATION structure
				LogsUpdate(source::OPCUA, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Create Process failed" });
				std::cerr << "CreateProcess failed (" << GetLastError() << ")" << std::endl;
				UnmapViewOfFile(opcua_sharedData);
				CloseHandle(opcua_hMapFile);
				return 1;
			}
			LogsUpdate(source::OPCUA, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Running Child Process" });
			//Sleep(100);// Wait for a brief period to allow the child process to initialize

			//opcua_sharedData[OPCUA_SHM_SIZE - 1] = 1;   // to stop the cyclic operation and the communication update the value to 0

			//thread t1(my_handler, opcua_sharedData, OPCUA_SHM_SIZE - 1);


			/************************************** OPCUA_final (Begin) ************************************************/

				// Set the system timer resolution to 1 millisecond
				//timeBeginPeriod(1);
			WaitForSingleObject(opcua_startEvent, 5000);
			ResetEvent(opcua_startEvent);

			opcua_sharedData[OPCUA_SHM_DIAG_OPCUA_PROCESS_CONTROL_INDEX] = OPCUA_PROCESS_CONTROL_START;
			startIndex = true;
			while (opcua_sharedData[OPCUA_SHM_DIAG_OPCUA_PROCESS_CONTROL_INDEX] != OPCUA_PROCESS_CONTROL_TERMINATE) {
				switch (opcua_sharedData[OPCUA_SHM_DIAG_OPCUA_PROCESS_CONTROL_INDEX])
				{
				case OPCUA_PROCESS_CONTROL_START:
				case OPCUA_PROCESS_CONTROL_STOP:
					GetExitCodeProcess(pi1.hProcess, &exitCode);
					if (exitCode != STILL_ACTIVE) {
						LogsUpdate(source::OPCUA, Event::CHILD_PROCESS, result::Terminated, getFormattedTimestamp(), { "message","Child process exited" });
						std::cout << "Child process exited with code: " << exitCode << "\n";
						opcua_processSignal(2);
						break;
					}
					Sleep(1000); // Poll every second
					break;
				case OPCUA_PROCESS_CONTROL_RECONFIG:
					ResetEvent(opcua_startEvent);
					ResetEvent(opcua_endEvent);
					ResetEvent(opcua_ackEvent);
					WaitForSingleObject(pi1.hProcess, INFINITE);

					//CloseHandle(pi1.hProcess);
					//CloseHandle(pi1.hThread);
					ZeroMemory(&pi1, sizeof(PROCESS_INFORMATION));

					cmdLine1s = "IPC_Child_OPCUA.exe" + (string)" ";  // Pass parameters to the child process
					cmdLine1ws.assign(cmdLine1s.begin(), cmdLine1s.end());
					cmdLine1ws.append(OPCUA_SHM_NAME_CONFIG); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(L"1"); // add shared memory operations name and events names config name with id to the arguments of the child
					cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(OPCUA_SHM_NAME_DIAG); // add shared memory diagnostics name to the arguments of the child and default size is 100 KB

					opcua_sharedData[OPCUA_SHM_DIAG_OPCUA_PROCESS_CONTROL_INDEX] = OPCUA_PROCESS_CONTROL_START;

					if (!CreateProcess(
						NULL,   // Name of the child process executable
						(LPWSTR)cmdLine1ws.c_str(),           // Command line
						NULL,           // Process handle not inheritable
						NULL,           // Thread handle not inheritable
						FALSE,          // Set handle inheritance to FALSE
						0,              // No creation flags
						NULL,           // Use parent's environment block
						parentDirectory,// Use parent's starting directory
						&si1,            // Pointer to STARTUPINFO structure
						&pi1)) {         // Pointer to PROCESS_INFORMATION structure
						LogsUpdate(source::OPCUA, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Create Process failed" });
						std::cerr << "CreateProcess failed (" << GetLastError() << ")" << std::endl;
						UnmapViewOfFile(opcua_sharedData);
						CloseHandle(opcua_hMapFile);
						UnmapViewOfFile(opcua_sharedDataConfig);
						CloseHandle(opcua_hMapFileConfig);
						delete opcua_diagQueuep;
						return 1;
					}
					LogsUpdate(source::OPCUA, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Running Child Process" });
					WaitForSingleObject(opcua_startEvent, 5000);
					ResetEvent(opcua_startEvent);
					break;

				default:
					std::cerr << "Unsupported Process control flag " << opcua_sharedData[OPCUA_SHM_DIAG_OPCUA_PROCESS_CONTROL_INDEX] << std::endl;
					break;
				}

			}
			// Restore the original system timer resolution
			//timeEndPeriod(1);
			SetEvent(opcua_ackEvent);
			ResetEvent(opcua_startEvent);
			ResetEvent(opcua_endEvent);
			ResetEvent(opcua_ackEvent);
			WaitForSingleObject(pi1.hProcess, INFINITE);
			//setDiagToJsonFileTillEnd();
			//t1.detach();

			// Clean up
			delete opcua_diagQueuep;
			CloseHandle(opcua_startEvent);
			CloseHandle(opcua_endEvent);
			CloseHandle(opcua_ackEvent);
			UnmapViewOfFile(opcua_sharedData);
			UnmapViewOfFile(opcua_sharedDataConfig);
			CloseHandle(opcua_hMapFile);
			CloseHandle(opcua_hMapFileConfig);
			CloseHandle(pi1.hProcess);
			CloseHandle(pi1.hThread);

			terminateIndex = true;
			LogsUpdate(source::OPCUA, Event::CHILD_PROCESS, result::Terminated, getFormattedTimestamp(), { "message","Child process exited" });


		}
		break;
		default:
			break;
		}
		if (terminateIndex) {
			break;
		}
	}

	return 0;
}

int opcua_read_to_tag(byte opcua_sharedData[], string operation_key) {
	if (!opcua_umapServerOperation.count(operation_key)) {
		LogsUpdate(source::OPCUA, Event::READ_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		cerr << "opearation key not exist !" << endl;
		return -1;
	}
	vector <string> correspondingDataMappingKeys;
	for (const auto& key_DataMapping : opcua_umap_datamapping) {
		if (key_DataMapping.second.operation_key == operation_key) {
			correspondingDataMappingKeys.push_back(key_DataMapping.first);
		}
	}
	S7_SetDIntAt(opcua_sharedData, OPCUA_SHM_INDEX_START_INDEX, opcua_umapServerOperation[operation_key].myData_index); // index
	S7_SetByteAt(opcua_sharedData, OPCUA_SHM_DATA_TYPE_START_INDEX, opcua_umapServerOperation[operation_key].data_type); // data type
	S7_SetByteAt(opcua_sharedData, OPCUA_SHM_RW_START_INDEX, READ); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(opcua_sharedData, OPCUA_SHM_NO_OF_VALUES_START_INDEX, opcua_umapServerOperation[operation_key].node_id.no_of_addresses); // no of values

	SetEvent(opcua_ackEvent);
	WaitForSingleObject(opcua_endEvent, INFINITE);
	ResetEvent(opcua_endEvent);

	if (correspondingDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingDataMappingKeys.size(); i++) {
			switch (opcua_umap_datamapping[correspondingDataMappingKeys[i]].TagDataType)
			{
			case TagDataType::BYTE_TYPE:
				globalByteTags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetByteAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::SINT_TYPE:
				globalSIntTags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetSIntAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::BOOL_TYPE:
			{
				int byte_sub_offset = static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset);
				int bit_sub_offset = static_cast<int>(round((opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset - byte_sub_offset) * 10));
				globalBoolTags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = (S7_GetIntAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset)) >> bit_sub_offset) & 1;
			}
			break;
			case TagDataType::INT_TYPE:
				globalInt16Tags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetIntAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::INT32_TYPE:
				globalInt32Tags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetDIntAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::INT64_TYPE:
				globalInt64Tags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetLIntAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::FLOAT_TYPE:
				globalFloatTags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetRealAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::WORD_TYPE:
				globalWordTags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetUIntAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;

			case TagDataType::STRING_TYPE:
			{
				string Value_str;
				int string_length = S7_GetDIntAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				Value_str = "";
				for (int j = 0; j < string_length; j++) {
					Value_str += S7_GetByteAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset + 4 + j));
				}
				globalStringTags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = Value_str;
			}
			break;
			default:
				break;
			}
		}
	}
	LogsUpdate(source::OPCUA, Event::READ_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Read Operation" });
	return 0;
}
int opcua_write_to_tag(byte opcua_sharedData[], string operation_key) {

	if (!opcua_umapServerOperation.count(operation_key)) {
		LogsUpdate(source::OPCUA, Event::WRITE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		cerr << "opearation key not exist !" << endl;
		return -1;
	}

	vector<string> correspondingDataMappingKeys;
	for (const auto& key_operationDataMapping : opcua_umap_operation_datamapping_config_metadata) {
		if (key_operationDataMapping.second["operation_key"] == operation_key) {
			correspondingDataMappingKeys.push_back(key_operationDataMapping.first);
		}
	}

	S7_SetDIntAt(opcua_sharedData, OPCUA_SHM_INDEX_START_INDEX, opcua_umapServerOperation[operation_key].myData_index); // index
	S7_SetByteAt(opcua_sharedData, OPCUA_SHM_DATA_TYPE_START_INDEX, opcua_umapServerOperation[operation_key].data_type); // data type
	S7_SetByteAt(opcua_sharedData, OPCUA_SHM_RW_START_INDEX, WRITE); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(opcua_sharedData, OPCUA_SHM_NO_OF_VALUES_START_INDEX, opcua_umapServerOperation[operation_key].node_id.no_of_addresses); // no of values

	if (correspondingDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingDataMappingKeys.size(); i++) {
			switch (opcua_umap_datamapping[correspondingDataMappingKeys[i]].TagDataType)
			{
			case TagDataType::BYTE_TYPE:
				S7_SetByteAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalByteTags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::SINT_TYPE:
				S7_SetSIntAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalSIntTags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::BOOL_TYPE:
			{
				int byte_sub_offset = static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset);
				int bit_sub_offset = static_cast<int>(round((opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset - byte_sub_offset) * 10));
				S7_SetBitAt(opcua_sharedData, byte_sub_offset, bit_sub_offset, globalBoolTags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
			}
			break;
			case TagDataType::INT_TYPE:
				S7_SetIntAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt16Tags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::WORD_TYPE:
				S7_SetUIntAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalWordTags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::INT32_TYPE:
				S7_SetDIntAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt32Tags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::INT64_TYPE:
				S7_SetLIntAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt64Tags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::FLOAT_TYPE:
				S7_SetRealAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalFloatTags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::STRING_TYPE:
			{
				int string_length = globalStringTags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key].length();
				S7_SetDIntAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset), string_length);
				for (int j = 0; j < string_length; j++) {
					S7_SetByteAt(opcua_sharedData, static_cast<int>(opcua_umap_datamapping[correspondingDataMappingKeys[i]].offset + 4 + j), globalStringTags[opcua_umap_datamapping[correspondingDataMappingKeys[i]].tag_key][j]);
				}
			}
			break;
			default:
				break;
			}
		}
	}
	SetEvent(opcua_ackEvent);
	WaitForSingleObject(opcua_endEvent, INFINITE);
	ResetEvent(opcua_endEvent);
	LogsUpdate(source::OPCUA, Event::WRITE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Write Operation" });
	return 0;
}
int opcua_operation_to_tag(byte opcua_sharedData[], string operation_key) {
	int result = 0;
	if (!opcua_umapServerOperation.count(operation_key)) {
		return -1;
		cerr << "opearation key not exist !" << endl;
	}
	if (opcua_umapServerOperation[operation_key].operation_type == READ) {
		result = opcua_read_to_tag(opcua_sharedData, operation_key);
	}
	else {
		result = opcua_write_to_tag(opcua_sharedData, operation_key);
	}

	return 0;
}

int opcua_apply_action() {
	int result = 0;
	if (opcua_socketOperation.load() == 0) { // if it's in no change state ===> begin
		result = opcua_metadata_maps_to_child();
		if (result == 0) {
			LogsUpdate(source::OPCUA, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
			opcua_processSignal(OPCUA_PROCESS_SIGNAL_BEGIN);
		}
	}
	else if (opcua_socketOperation.load() == 2) { // process is terminated
		LogsUpdate(source::OPCUA, Event::APPLY_ACTION, result::FAILURE, getFormattedTimestamp(), { "message","Apply Action Fail - Prcess Terminated" });
		result = -1;
	}
	else {
		string child_status = opcua_get_child_process_status();
		if (child_status == "running") {
			result = opcua_metadata_maps_to_child();
			if (result == 0) {
				LogsUpdate(source::OPCUA, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
				opcua_processSignal(OPCUA_PROCESS_SIGNAL_RECONFIG);
			}
		}
		else if (child_status == "stopped") {
			LogsUpdate(source::OPCUA, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
			opcua_processSignal(OPCUA_PROCESS_SIGNAL_START);
		}
		else if (child_status == "terminated") {
			LogsUpdate(source::OPCUA, Event::APPLY_ACTION, result::FAILURE, getFormattedTimestamp(), { "message","Apply Action Fail - Prcess Terminated" });
			result = -1;
		}
	}
	return result;
}

int opcua_umap_operation_data_mapping_config_add(const json& data)
{
	LogsUpdate(source::OPCUA, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding operation data mapping" });

	json j = data;
	j["sync"] = 0;
	opcua_umap_operation_datamapping_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int opcua_umap_operation_data_mapping_config_delete(const json& data)
{
	LogsUpdate(source::OPCUA, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete operation data mapping" });

	json j = data;
	opcua_umap_operation_datamapping_config_metadata.erase(j["id"].get<string>());
	return 0;
}
json opcua_umap_operation_data_mapping_config_get(const json& data)
{
	LogsUpdate(source::OPCUA, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting operation data mapping" });

	json j = data;
	json config(json::value_t::object);
	config = opcua_umap_operation_datamapping_config_metadata[j["id"].get<string>()];
	return config;
}
json opcua_umap_operation_data_mapping_config_get_all()
{
	LogsUpdate(source::OPCUA, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all operation data mapping" });

	json configs(json::value_t::array);
	for (const auto& key_operationDataMapping : opcua_umap_operation_datamapping_config_metadata) {
		configs.push_back(key_operationDataMapping.second);
	}
	//if (opcua_umap_operation_datamapping_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int opcua_umap_operation_data_mapping_config_delete_all()
{
	LogsUpdate(source::OPCUA, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all operation data mapping" });
	opcua_umap_operation_datamapping_config_metadata.clear();
	return 0;
}

int opcua_umap_operation_config_add(const json& data)
{
	LogsUpdate(source::OPCUA, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding operation" });

	json j = data;
	j["sync"] = 0;
	opcua_umap_operation_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int opcua_umap_operation_config_delete(const json& data)
{
	LogsUpdate(source::OPCUA, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete operation" });

	json j = data;
	opcua_umap_operation_config_metadata.erase(j["id"].get<string>());
	vector<string> correspondingOpsDataMappingKeys;
	for (const auto& key_operationDataMapping : opcua_umap_operation_datamapping_config_metadata) {
		if (key_operationDataMapping.second["operation_key"] == j["id"].get<string>()) {
			correspondingOpsDataMappingKeys.push_back(key_operationDataMapping.first);
		}
	}
	if (correspondingOpsDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingOpsDataMappingKeys.size(); i++) {
			json temp;
			temp["id"] = correspondingOpsDataMappingKeys[i];
			opcua_umap_operation_data_mapping_config_delete(temp);
		}
	}
	return 0;
}
json opcua_umap_operation_config_get(const json& data)
{
	LogsUpdate(source::OPCUA, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting operation" });

	json j = data;
	json config(json::value_t::object);
	config = opcua_umap_operation_config_metadata[j["id"].get<string>()];
	return config;
}
json opcua_umap_operation_config_get_all()
{
	LogsUpdate(source::OPCUA, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all operations" });

	json configs(json::value_t::array);
	for (const auto& key_operation : opcua_umap_operation_config_metadata) {
		configs.push_back(key_operation.second);
	}
	//if (opcua_umap_operation_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int opcua_umap_operation_config_delete_all()
{
	LogsUpdate(source::OPCUA, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all operations" });

	int result = 0;
	opcua_umap_operation_config_metadata.clear();
	result |= opcua_umap_operation_data_mapping_config_delete_all();
	return result;
}

int opcua_umap_server_config_add(const json& data)
{
	LogsUpdate(source::OPCUA, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding server" });

	json j = data;
	j["sync"] = 0;
	opcua_umap_server_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int opcua_umap_server_config_delete(const json& data)
{
	LogsUpdate(source::OPCUA, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete server" });

	json j = data;
	opcua_umap_server_config_metadata.erase(j["id"].get<string>());
	vector<string> correspondingOperationsKeys;
	for (const auto& key_operation : opcua_umap_operation_config_metadata) {
		if (key_operation.second["server_key"] == j["id"].get<string>()) {
			correspondingOperationsKeys.push_back(key_operation.first);
		}
	}
	if (correspondingOperationsKeys.size() > 0) {
		for (int i = 0; i < correspondingOperationsKeys.size(); i++) {
			json temp;
			temp["id"] = correspondingOperationsKeys[i];
			opcua_umap_operation_config_delete(temp);
		}
	}
	return 0;
}
json opcua_umap_server_config_get(const json& data)
{
	LogsUpdate(source::OPCUA, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting server" });
	json j = data;
	json config(json::value_t::object);
	config = opcua_umap_server_config_metadata[j["id"].get<string>()];
	return config;
}
json opcua_umap_server_config_get_all()
{
	LogsUpdate(source::OPCUA, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all servers" });
	json configs(json::value_t::array);
	for (const auto& key_server : opcua_umap_server_config_metadata) {
		configs.push_back(key_server.second);
	}
	//if (opcua_umap_server_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int opcua_umap_server_config_delete_all()
{
	LogsUpdate(source::OPCUA, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all servers" });

	int result = 0;
	opcua_umap_server_config_metadata.clear();
	result |= opcua_umap_operation_config_delete_all();
	return result;
}
json opcua_umaps_configs_get_all_metadata()
{
	json configs(json::value_t::object);
	configs["servers"] = opcua_umap_server_config_get_all();
	configs["operations"] = opcua_umap_operation_config_get_all();
	configs["operations_data_mapping"] = opcua_umap_operation_data_mapping_config_get_all();
	LogsUpdate(source::OPCUA, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all metadata" });

	return configs;
}
json opcua_umaps_configs_get_all()
{
	json configs(json::value_t::object);
	configs = industrial_comm_config["industrial_communications"]["OPCUA"];
	LogsUpdate(source::OPCUA, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all data" });
	return configs;
}

json opcua_getDiagTillEnd() {
	int result = 0;
	json jsonData;
	json fullJsonData;
	while (true) {
		result = opcua_diagQueuep->pop(jsonData);
		// Step 4: Parse the JSON string back to JSON object
		if (result != 0) {
			break;
		}

		// Append new log entry
		fullJsonData.push_back(jsonData);
	}
	LogsUpdate(source::OPCUA, Event::DIAGNOSTICS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Diagnostics" });
	return fullJsonData;

}

int opcua_save_all_configs(const json& data) {
	json j = data;
	string path = j["path"].get<string>();

	std::ifstream logFileRead(path);
	if (logFileRead.good()) {
		industrial_comm_config.clear();
		logFileRead >> industrial_comm_config;
		logFileRead.close();
	}

	industrial_comm_config["industrial_communications"]["OPCUA"]["servers"] = opcua_umap_server_config_metadata;
	industrial_comm_config["industrial_communications"]["OPCUA"]["operations"] = opcua_umap_operation_config_metadata;
	industrial_comm_config["industrial_communications"]["OPCUA"]["operations_data_mapping"] = opcua_umap_operation_datamapping_config_metadata;
	// Write updated log data back to file
	std::ofstream logFile(path);
	if (logFile.is_open()) {
		logFile << industrial_comm_config.dump(4); // Indent with 4 spaces for readability
		logFile.close();
	}
	else {
		LogsUpdate(source::OPCUA, Event::CONFIG_SAVE, result::FAILURE, getFormattedTimestamp(), { "message","save all configs fail - Unable to open log file from parent" });
		std::cerr << "Unable to open log file from parent." << std::endl;
		return -1;
	}
	LogsUpdate(source::OPCUA, Event::CONFIG_SAVE, result::SUCCESS, getFormattedTimestamp(), { "message","save all configs" });
	return 0;
}

int opcua_stop_process()
{
	try
	{
		opcua_processSignal(OPCUA_PROCESS_SIGNAL_STOP);
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return -1;
	}
	return 0;
}

int opcua_SHM_updateServersStatusControl(byte opcua_sharedData[], string key, string connectionControl, bool autoReconnect, bool autoReconnectChangeState) {
	json serverStatusControlJsonFull;
	if (S7_GetDIntAt(opcua_sharedData, OPCUA_SHM_DIAG_CONN_CONTROL_SIZE) == 0) {
		string statusJsonString = R"( {"type": "connectionStatusControl", "statuses": {}} )";
		try {
			LogsUpdate(source::OPCUA, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Connection Status Control" });
			serverStatusControlJsonFull = json::parse(statusJsonString);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::OPCUA, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Connection Status Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	else {
		std::string jsonStringFull(((char*)opcua_sharedData) + OPCUA_SHM_DIAG_CONN_CONTROL, S7_GetDIntAt(opcua_sharedData, OPCUA_SHM_DIAG_CONN_CONTROL_SIZE));
		try {
			LogsUpdate(source::OPCUA, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Connection Status Control" });
			serverStatusControlJsonFull = json::parse(jsonStringFull);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::OPCUA, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Connection Status Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}

	json statusJson;
	if (!autoReconnectChangeState) {
		statusJson[key]["connect_control"] = connectionControl;
		statusJson[key]["done"] = false;
	}
	else {
		statusJson[key]["auto_reconnect"] = autoReconnect;
	}
	serverStatusControlJsonFull["statuses"].update(statusJson, true);
	int size = storeJsonInSharedMemory(opcua_sharedData, OPCUA_SHM_DIAG_CONN_CONTROL, serverStatusControlJsonFull, OPCUA_SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
	if (size) {
		S7_SetDIntAt(opcua_sharedData, OPCUA_SHM_DIAG_CONN_CONTROL_SIZE, size);
	}
	return size;
}
int opcua_SHM_updateOperationsExecuteControl(byte opcua_sharedData[], string key, string executeCommand) {
	json operationStatusControlJsonFull;
	if (S7_GetDIntAt(opcua_sharedData, OPCUA_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE) == 0) {
		string statusJsonString = R"( {"type": "execute", "statuses": {}} )";
		try {
			LogsUpdate(source::OPCUA, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Operations Execute Control" });
			operationStatusControlJsonFull = json::parse(statusJsonString);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::OPCUA, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Operations Execute Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	else {
		std::string jsonStringFull(((char*)opcua_sharedData) + OPCUA_SHM_DIAG_OP_EXECUTE_CONTROL, S7_GetDIntAt(opcua_sharedData, OPCUA_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE));
		try {
			LogsUpdate(source::OPCUA, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Operations Execute Control" });
			operationStatusControlJsonFull = json::parse(jsonStringFull);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::OPCUA, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Operations Execute Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}

	json statusJson;
	statusJson[key]["execute_command"] = executeCommand;
	statusJson[key]["done"] = false;


	operationStatusControlJsonFull["statuses"].update(statusJson, true);
	int size = storeJsonInSharedMemory(opcua_sharedData, OPCUA_SHM_DIAG_OP_EXECUTE_CONTROL, operationStatusControlJsonFull, OPCUA_SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE);
	if (size) {
		S7_SetDIntAt(opcua_sharedData, OPCUA_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE, size);
	}
	return size;
}

string opcua_umap_operation_read_value(const json& data) {
	json j = data;
	string operationKey = j["id"];
	if (!opcua_umapServerOperation.count(operationKey)) {
		LogsUpdate(source::OPCUA, Event::READ_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		return "";
	}
	typedef union Multi {
		byte byte_val;
		int32_t int32_val;
		long long longlong_val;
		int16_t int16_val;
		int int_val;
		float float_val;
	} multi_t;

	multi_t Value[100] = { 0 };
	string Value_str[100];

	//read
	S7_SetDIntAt(opcua_sharedData, OPCUA_SHM_INDEX_START_INDEX, opcua_umapServerOperation[operationKey].myData_index); // index
	S7_SetByteAt(opcua_sharedData, OPCUA_SHM_DATA_TYPE_START_INDEX, opcua_umapServerOperation[operationKey].data_type); // data type
	S7_SetByteAt(opcua_sharedData, OPCUA_SHM_RW_START_INDEX, READ); // 0 ==> read , 1 ==> write

	if (opcua_umapServerOperation[operationKey].node_id.typeString.enable) {
		opcua_umapServerOperation[operationKey].node_id.no_of_addresses = 1;
	}
	S7_SetDIntAt(opcua_sharedData, OPCUA_SHM_NO_OF_VALUES_START_INDEX, opcua_umapServerOperation[operationKey].node_id.no_of_addresses); // no of values
	string singleValue;
	for (int i = 0; i < opcua_umapServerOperation[operationKey].node_id.no_of_addresses; i++)
	{
		SetEvent(opcua_ackEvent);
		WaitForSingleObject(opcua_endEvent, INFINITE);
		ResetEvent(opcua_endEvent);

		switch (opcua_umapServerOperation[operationKey].data_type)
		{
		case OPCUA_PLC_DATA_TYPE_BYTE:
			Value[i].byte_val = S7_GetByteAt(opcua_sharedData, OPCUA_SHM_VALUE_START_INDEX + i);
			singleValue = to_string(Value[i].byte_val);
			break;
		case OPCUA_PLC_DATA_TYPE_INT:
			Value[i].int16_val = S7_GetIntAt(opcua_sharedData, OPCUA_SHM_VALUE_START_INDEX + (i * 2));
			singleValue = to_string(Value[i].int16_val);
			break;
		case OPCUA_PLC_DATA_TYPE_DINT:
			Value[i].int32_val = S7_GetDIntAt(opcua_sharedData, OPCUA_SHM_VALUE_START_INDEX + (i * 4));
			singleValue = to_string(Value[i].int32_val);
			break;
		case OPCUA_PLC_DATA_TYPE_LONGLONG:
			Value[i].longlong_val = S7_GetLIntAt(opcua_sharedData, OPCUA_SHM_VALUE_START_INDEX + (i * 8));
			singleValue = to_string(Value[i].longlong_val);
			break;
		case OPCUA_PLC_DATA_TYPE_REAL:
			Value[i].float_val = S7_GetRealAt(opcua_sharedData, OPCUA_SHM_VALUE_START_INDEX + (i * 4));
			singleValue = to_string(Value[i].float_val);
			break;
		case OPCUA_PLC_DATA_TYPE_BIT:
			Value[i].int_val = S7_GetIntAt(opcua_sharedData, OPCUA_SHM_VALUE_START_INDEX + (i * 2));
			singleValue = to_string(Value[i].int_val);
			break;
		case OPCUA_PLC_DATA_TYPE_STRING:
		{
			int string_length = S7_GetDIntAt(opcua_sharedData, OPCUA_SHM_VALUE_START_INDEX + (i * 114));
			Value_str[i] = "";
			for (int j = 0; j < string_length; j++) {
				Value_str[i] += S7_GetByteAt(opcua_sharedData, OPCUA_SHM_VALUE_START_INDEX + (i * 114) + 4 + j);
			}
			singleValue = Value_str[i];
		}
		break;
		default:
			break;
		}
	}

	LogsUpdate(source::OPCUA, Event::READ_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Read Operation" });
	return singleValue;
}
int opcua_umap_operation_write_value(const json& data) {
	json j = data;
	string operationKey = j["id"];
	if (!opcua_umapServerOperation.count(operationKey)) {
		LogsUpdate(source::OPCUA, Event::WRITE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		return -1;
	}
	typedef union Multi {
		byte byte_val;
		int32_t int32_val;
		long long longlong_val;
		int16_t int16_val;
		int int_val;
		float float_val;
	} multi_t;

	multi_t Value[100] = { 0 };
	string Value_str[100];


	S7_SetDIntAt(opcua_sharedData, OPCUA_SHM_INDEX_START_INDEX, opcua_umapServerOperation[operationKey].myData_index); // index
	S7_SetByteAt(opcua_sharedData, OPCUA_SHM_DATA_TYPE_START_INDEX, opcua_umapServerOperation[operationKey].data_type); // data type
	S7_SetByteAt(opcua_sharedData, OPCUA_SHM_RW_START_INDEX, WRITE); // 0 ==> read , 1 ==> write
	if (opcua_umapServerOperation[operationKey].node_id.typeString.enable) {
		opcua_umapServerOperation[operationKey].node_id.no_of_addresses = 1;
	}
	S7_SetDIntAt(opcua_sharedData, OPCUA_SHM_NO_OF_VALUES_START_INDEX, opcua_umapServerOperation[operationKey].node_id.no_of_addresses); // no of values
	for (int i = 0; i < opcua_umapServerOperation[operationKey].node_id.no_of_addresses; i++)
	{
		switch (opcua_umapServerOperation[operationKey].data_type)
		{
		case OPCUA_PLC_DATA_TYPE_BYTE:
			Value[i].byte_val = j["value"];
			S7_SetByteAt(opcua_sharedData, OPCUA_SHM_VALUE_START_INDEX + i, Value[i].byte_val);
			break;
		case OPCUA_PLC_DATA_TYPE_INT:
			Value[i].int16_val = j["value"];
			S7_SetIntAt(opcua_sharedData, OPCUA_SHM_VALUE_START_INDEX + (i * 2), Value[i].int16_val);
			break;
		case OPCUA_PLC_DATA_TYPE_BIT:
			Value[i].int_val = j["value"];
			S7_SetIntAt(opcua_sharedData, OPCUA_SHM_VALUE_START_INDEX + (i * 2), Value[i].int_val);
			break;
		case OPCUA_PLC_DATA_TYPE_DINT:
			Value[i].int32_val = j["value"];
			S7_SetDIntAt(opcua_sharedData, OPCUA_SHM_VALUE_START_INDEX + (i * 4), Value[i].int32_val);
			break;
		case OPCUA_PLC_DATA_TYPE_LONGLONG:
			Value[i].longlong_val = j["value"];
			S7_SetLIntAt(opcua_sharedData, OPCUA_SHM_VALUE_START_INDEX + (i * 8), Value[i].longlong_val);
			break;
		case OPCUA_PLC_DATA_TYPE_STRING:
		{
			Value_str[i] = j["value"];

			int string_length = (Value_str[i]).length();
			S7_SetDIntAt(opcua_sharedData, OPCUA_SHM_VALUE_START_INDEX + (i * 114), string_length);

			// Set the DATA array (starting from offset 2)
			for (int j = 0; j < string_length; j++) {
				S7_SetByteAt(opcua_sharedData, OPCUA_SHM_VALUE_START_INDEX + (i * 114) + 4 + j, (Value_str[i])[j]);
			}
		}
		break;
		case OPCUA_PLC_DATA_TYPE_REAL:
			Value[i].float_val = j["value"];
			S7_SetRealAt(opcua_sharedData, OPCUA_SHM_VALUE_START_INDEX + (i * 4), Value[i].float_val);
			break;
		default:
			break;
		}
	}
	SetEvent(opcua_ackEvent);
	WaitForSingleObject(opcua_endEvent, INFINITE);
	ResetEvent(opcua_endEvent);
	LogsUpdate(source::OPCUA, Event::WRITE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Write Operation" });
	return 0;

}
json opcua_diagnostics_get_all()
{
	json configs(json::value_t::array);
	configs = opcua_getDiagTillEnd();
	return configs;
}

int opcua_operation_execute_order(const json& data)
{
	json j = data;
	string operationKey = j["id"];
	if (!opcua_umapServerOperation.count(operationKey)) {
		LogsUpdate(source::OPCUA, Event::EXECUTE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Sending Operation Execute Order Fail" });
		return -1;
	}
	int result = opcua_SHM_updateOperationsExecuteControl(opcua_sharedData, operationKey, "execute_once");
	if (result <= 0) {
		LogsUpdate(source::OPCUA, Event::EXECUTE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Sending Operation Execute Order Fail" });
		return -2;
	}
	LogsUpdate(source::OPCUA, Event::EXECUTE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Sending Operation Execute Order" });
	return 0;
}
int opcua_server_connection_order(const json& data)
{
	json j = data;
	string serverKey = j["id"];
	if (!opcua_umapServerConfig.count(serverKey)) {
		LogsUpdate(source::OPCUA, Event::CONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Connection Order Fail - key not found" });
		return -1;
	}


	int result = opcua_SHM_updateServersStatusControl(opcua_sharedData, serverKey, "connect", false, false);
	if (result <= 0) {
		LogsUpdate(source::OPCUA, Event::CONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Connection Order Fail" });
		return -2;
	}
	LogsUpdate(source::OPCUA, Event::CONNECTION_ORDER, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Connection Order" });
	return 0;
}
int opcua_server_disconnection_order(const json& data)
{
	json j = data;
	string serverKey = j["id"];
	if (!opcua_umapServerConfig.count(serverKey)) {
		LogsUpdate(source::OPCUA, Event::DISCONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Disconnection Order Fail - key not found" });
		return -1;
	}


	int result = opcua_SHM_updateServersStatusControl(opcua_sharedData, serverKey, "disconnect", false, false);
	if (result <= 0) {
		LogsUpdate(source::OPCUA, Event::DISCONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Disconnection Order Fail" });
		return -2;
	}
	LogsUpdate(source::OPCUA, Event::DISCONNECTION_ORDER, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Disconnection Order" });
	return 0;
}
int opcua_server_reconnect_enable_order(const json& data)
{
	json j = data;
	string serverKey = j["id"];
	if (!opcua_umapServerConfig.count(serverKey)) {
		LogsUpdate(source::OPCUA, Event::RECONNECT_ENABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Enable Order Fail - key not found" });
		return -1;
	}


	int result = opcua_SHM_updateServersStatusControl(opcua_sharedData, serverKey, "", true, true);
	if (result <= 0) {
		LogsUpdate(source::OPCUA, Event::RECONNECT_ENABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Enable Order Fail" });
		return -2;
	}
	LogsUpdate(source::OPCUA, Event::RECONNECT_ENABLE, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Reconnection Enable Order" });
	return 0;
}
int opcua_server_reconnect_disable_order(const json& data)
{
	json j = data;
	string serverKey = j["id"];
	if (!opcua_umapServerConfig.count(serverKey)) {
		LogsUpdate(source::OPCUA, Event::RECONNECT_DISABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Disable Order Fail - key not found" });
		return -1;
	}


	int result = opcua_SHM_updateServersStatusControl(opcua_sharedData, serverKey, "", false, true);
	if (result <= 0) {
		LogsUpdate(source::OPCUA, Event::RECONNECT_DISABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Disable Order Fail" });
		return -2;
	}
	LogsUpdate(source::OPCUA, Event::RECONNECT_DISABLE, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Reconnection Disable Order" });
	return 0;
}
json opcua_get_operations_execute_count()
{
	json statuses(json::value_t::object);
	json parsedJson;
	if (S7_GetDIntAt(opcua_sharedData, OPCUA_SHM_DIAG_OP_EXECUTE_COUNT_SIZE) != 0) {
		std::string jsonString(((char*)opcua_sharedData) + OPCUA_SHM_DIAG_OP_EXECUTE_COUNT, S7_GetDIntAt(opcua_sharedData, OPCUA_SHM_DIAG_OP_EXECUTE_COUNT_SIZE));
		try {
			parsedJson = json::parse(jsonString);
			if (parsedJson.contains("statuses")) {
				statuses = parsedJson["statuses"];
			}
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::OPCUA, Event::EXECUTE_COUNT, result::FAILURE, getFormattedTimestamp(), { "message","Execute Operation Count - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	LogsUpdate(source::OPCUA, Event::EXECUTE_COUNT, result::SUCCESS, getFormattedTimestamp(), { "message","Execute Operation Count" });
	return statuses;
}
json opcua_get_servers_connection_status()
{
	json statuses(json::value_t::object);
	json parsedJson;
	if (S7_GetDIntAt(opcua_sharedData, OPCUA_SHM_DIAG_CONN_STATUS_SIZE) != 0) {
		std::string jsonString(((char*)opcua_sharedData) + OPCUA_SHM_DIAG_CONN_STATUS, S7_GetDIntAt(opcua_sharedData, OPCUA_SHM_DIAG_CONN_STATUS_SIZE));
		try {
			parsedJson = json::parse(jsonString);
			if (parsedJson.contains("statuses")) {
				statuses = parsedJson["statuses"];
			}
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::OPCUA, Event::CONNECTION_STATUS, result::FAILURE, getFormattedTimestamp(), { "message","Getting Connections Status - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	LogsUpdate(source::OPCUA, Event::CONNECTION_STATUS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Connections Status" });
	return statuses;
}
json opcua_get_servers_connection_status_full()
{
	json statuses;
	json key_connection = opcua_get_servers_connection_status();
	for (auto& el : key_connection.items())
	{
		json status;
		status["key"] = el.key();
		if (el.value() == "Connected") {
			status["connection"] = 1;
		}
		else {
			status["connection"] = 0;
		}
		status["mandatory"] = INT(opcua_umapServerConfig[el.key()].mandatory);
		statuses[el.key()] = status;
	}
	return statuses;
}



/***************************************** TCP Client *****************************************/
float tcpc_calculate_operation_mapping_memory_offset(int index, int byte_offset, int bit_offset, int operation_tag_length) {
	int sub_offset = 0;
	sub_offset = TCPC_SHM_VALUE_START_INDEX + (index * operation_tag_length) + byte_offset;
	return sub_offset + bit_offset / 10.0f;
}
int tcpc_init_sharedMemory_Events() {
	LogsUpdate(source::TCPC, Event::SHM_INITIALIZATION, result::Start, getFormattedTimestamp(), { "message","Init Shared Memory and Events" });

	// Create a memory-mapped file
	tcpc_hMapFile = CreateFileMapping(
		INVALID_HANDLE_VALUE,   // Use paging file
		NULL,                   // Default security
		PAGE_READWRITE,         // Read/write access
		0,                      // Maximum object size (high-order DWORD)
		TCPC_SHM_SIZE,               // Maximum object size (low-order DWORD)
		TCPC_SHM_NAME);              // Name of mapping object

	if (tcpc_hMapFile == NULL) {
		LogsUpdate(source::TCPC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create file mapping object" });
		std::cerr << "Could not create file mapping object (" << GetLastError() << ")" << std::endl;
		return 1;
	}


	// Map the file to the address space
	tcpc_sharedData = (byte*)MapViewOfFile(
		tcpc_hMapFile,               // Handle to map object
		FILE_MAP_ALL_ACCESS,    // Read/write permission
		0,
		0,
		TCPC_SHM_SIZE);

	if (tcpc_sharedData == NULL) {
		LogsUpdate(source::TCPC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not map view of file" });
		std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
		CloseHandle(tcpc_hMapFile);
		return 1;
	}

	//////////////////////////////////////////////// Shared Memory for Config ////////////////////////////////////////////////
	// Create a memory-mapped file
	tcpc_hMapFileConfig = CreateFileMapping(
		INVALID_HANDLE_VALUE,   // Use paging file
		NULL,                   // Default security
		PAGE_READWRITE,         // Read/write access
		0,                      // Maximum object size (high-order DWORD)
		TCPC_SHM_SIZE_CONFIG,               // Maximum object size (low-order DWORD)
		TCPC_SHM_NAME_CONFIG);              // Name of mapping object

	if (tcpc_hMapFileConfig == NULL) {
		LogsUpdate(source::TCPC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create file mapping object" });
		std::cerr << "Could not create file mapping object (" << GetLastError() << ")" << std::endl;
		return 1;
	}

	tcpc_sharedDataConfig = (byte*)MapViewOfFile(
		tcpc_hMapFileConfig,               // Handle to map object
		FILE_MAP_ALL_ACCESS,    // Read/write permission
		0,
		0,
		TCPC_SHM_SIZE_CONFIG);

	if (tcpc_sharedDataConfig == NULL) {
		LogsUpdate(source::TCPC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not map view of file" });
		std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
		CloseHandle(tcpc_hMapFileConfig);
		CloseHandle(tcpc_hMapFile);
		return 1;
	}
	//////////////////////////////////////////////// Shared Memory for Diagnostics ////////////////////////////////////////////////
	tcpc_diagQueuep = new tcpc_SharedMemoryQueue(TCPC_SHM_NAME_DIAG, 1);

	//////////////////////////////////////////////// Events ////////////////////////////////////////////////
	// Create event objects for synchronization
	tcpc_startEvent = CreateEvent(NULL, TRUE, FALSE, TCPC_EVENT_START);
	if (tcpc_startEvent == NULL) {
		LogsUpdate(source::TCPC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - START" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		UnmapViewOfFile(tcpc_sharedData);
		CloseHandle(tcpc_hMapFile);
		UnmapViewOfFile(tcpc_sharedDataConfig);
		CloseHandle(tcpc_hMapFileConfig);
		delete tcpc_diagQueuep;
		return 1;
	}
	tcpc_endEvent = CreateEvent(NULL, TRUE, FALSE, TCPC_EVENT_END);
	if (tcpc_endEvent == NULL) {
		LogsUpdate(source::TCPC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - END" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		CloseHandle(tcpc_startEvent);
		UnmapViewOfFile(tcpc_sharedData);
		CloseHandle(tcpc_hMapFile);
		UnmapViewOfFile(tcpc_sharedDataConfig);
		CloseHandle(tcpc_hMapFileConfig);
		delete tcpc_diagQueuep;
		return 1;
	}
	tcpc_ackEvent = CreateEvent(NULL, TRUE, FALSE, TCPC_EVENT_ACK);
	if (tcpc_ackEvent == NULL) {
		LogsUpdate(source::TCPC, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - ACK" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		CloseHandle(tcpc_startEvent);
		CloseHandle(tcpc_endEvent);
		UnmapViewOfFile(tcpc_sharedData);
		CloseHandle(tcpc_hMapFile);
		UnmapViewOfFile(tcpc_sharedDataConfig);
		CloseHandle(tcpc_hMapFileConfig);
		delete tcpc_diagQueuep;
		return 1;
	}
	Sleep(100);
	LogsUpdate(source::TCPC, Event::SHM_INITIALIZATION, result::SUCCESS, getFormattedTimestamp(), { "message","Init Shared Memory and Events" });

}
int tcpc_load_all_configs(const json& data) {
	json j = data;
	string path = j["path"].get<string>();


	std::ifstream logFileRead(path);
	if (logFileRead.good()) {
		industrial_comm_config.clear();
		logFileRead >> industrial_comm_config;
		logFileRead.close();
	}
	else {
		LogsUpdate(source::TCPC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - Unable to open log file from parent" });
		std::cerr << "Unable to open log file from parent." << std::endl;
		return -1;
	}

	//check existance of all keys
	if (!industrial_comm_config.contains("industrial_communications")) {
		LogsUpdate(source::TCPC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain industrial_communications key" });
		std::cerr << "file doesn't contain industrial_communications key" << std::endl;
		return -1;
	}
	if (!industrial_comm_config["industrial_communications"].contains("TCPC")) {
		LogsUpdate(source::TCPC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain TCPC key indside the industrial_communications key" });
		std::cerr << "file doesn't contain TCPC key indside the industrial_communications key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["TCPC"].contains("servers")) {
		LogsUpdate(source::TCPC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain TCPC-servers key" });
		std::cerr << "file doesn't contain TCPC-servers key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["TCPC"].contains("operations")) {
		LogsUpdate(source::TCPC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain TCPC-operations key" });
		std::cerr << "file doesn't contain TCPC-operations key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["TCPC"].contains("operations_data_mapping")) {
		LogsUpdate(source::TCPC, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain TCPC-operations_data_mapping key" });
		std::cerr << "file doesn't contain TCPC-operations_data_mapping key" << std::endl;
		return -1;
	}

	//clear the old meta data
	tcpc_umap_server_config_metadata.clear();
	tcpc_umap_operation_config_metadata.clear();
	tcpc_umap_operation_datamapping_config_metadata.clear();
	//load meta data
	tcpc_umap_server_config_metadata = industrial_comm_config["industrial_communications"]["TCPC"]["servers"];
	tcpc_umap_operation_config_metadata = industrial_comm_config["industrial_communications"]["TCPC"]["operations"];
	tcpc_umap_operation_datamapping_config_metadata = industrial_comm_config["industrial_communications"]["TCPC"]["operations_data_mapping"];
	LogsUpdate(source::TCPC, Event::CONFIG_LOAD, result::SUCCESS, getFormattedTimestamp(), { "message","load all configs" });
	return 0;
}
string tcpc_get_child_process_status()
{
	string status = "";

	if (tcpc_socketOperation.load() == 0) { // if it's in no change state ===> begin
		status = "not begin";
	}
	else { // process is terminated
		try
		{
			switch (tcpc_sharedData[TCPC_SHM_DIAG_TCPC_PROCESS_CONTROL_INDEX]) {
			case TCPC_PROCESS_CONTROL_START:
				status = "running";
				break;
			case TCPC_PROCESS_CONTROL_STOP:
				status = "stopped";
				break;
			case TCPC_PROCESS_CONTROL_TERMINATE:
				status = "terminated";
				break;
			case TCPC_PROCESS_CONTROL_RECONFIG:
				status = "reconfiguring";
				break;
			default:
				break;
			}
		}
		catch (const std::exception& e)
		{
			LogsUpdate(source::TCPC, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Getting Child Process Status Fail" });
			std::cerr << "Error: " << e.what() << std::endl;
		}
	}


	LogsUpdate(source::TCPC, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Child Process Status" });
	return status;
}
int tcpc_datamapping_metadata_to_config_umap(const json& data) {
	json j = data;
	tcpc_umap_datamapping[j["id"]].id = j["id"];
	tcpc_umap_datamapping[j["id"]].operation_key = j["operation_key"];
	tcpc_umap_datamapping[j["id"]].index = j["index"];
	tcpc_umap_datamapping[j["id"]].byte_offset = j["byte_offset"];
	tcpc_umap_datamapping[j["id"]].bit_offset = j["bit_offset"];
	tcpc_umap_datamapping[j["id"]].tag_key = j["tag_key"];
	tcpc_umap_datamapping[j["id"]].TagDataType = getDataTypeForKey(j["tag_key"]);
	int operation_tag_length = data_length_from_data_type(tcpc_umap_datamapping[j["id"]].TagDataType);
	tcpc_umap_datamapping[j["id"]].offset = tcpc_calculate_operation_mapping_memory_offset(j["index"], j["byte_offset"], j["bit_offset"], operation_tag_length);
	return 0;
}

void tcpc_myDataIndexCalaculation(json& operations) {
	int myDataIndex = 0;
	json tempOperations = operations; // Ensure deep copy

	for (json::iterator it = tempOperations.begin(); it != tempOperations.end(); ++it) {
		if (it->contains("data_size")) {
			int data_size = (*it)["data_size"];
			if (operations.contains(it.key())) {
				operations[it.key()]["myData_index"] = myDataIndex;
				myDataIndex += data_size;
			}
		}
	}
}
void tcpc_setDataToSharedMemory_fromJson(byte* sharedDataConfig, json& myJsonServers, json& myJsonOperations) {
	json fullConfig;
	fullConfig["servers"] = myJsonServers;
	fullConfig["operations"] = myJsonOperations;

	std::string jsonString = fullConfig.dump(); // Convert to string
	cout << jsonString << endl;
	if (jsonString.size() > TCPC_SHM_SIZE_CONFIG) {
		LogsUpdate(source::TCPC, Event::SHM_STORE, result::FAILURE, getFormattedTimestamp(), { "message","JSON file too large for shared memory" });
		std::cerr << "JSON file too large for shared memory" << std::endl;
		return;
	}
	memcpy(sharedDataConfig, jsonString.c_str(), jsonString.size() + 1); // +1 for null terminator
	LogsUpdate(source::TCPC, Event::SHM_STORE, result::SUCCESS, getFormattedTimestamp(), { "message","Setting Data To Shared Memory from Json" });

}
int tcpc_metadata_maps_to_child() {
	if (tcpc_umap_server_config_metadata.size() == 0 || tcpc_umap_operation_config_metadata.size() == 0) {
		LogsUpdate(source::TCPC, Event::SHM_STORE, result::FAILURE, getFormattedTimestamp(), { "message","metadata maps to child fail - metadata size is empty" });
		return -1;
	}
	json serversJson, operationsJson;
	vector<string> serverKeys, operationKeys, OperationDataMappingKeys;
	for (const auto& key_server : tcpc_umap_server_config_metadata) {
		serversJson[key_server.first]["id"] = key_server.second["id"];
		serversJson[key_server.first]["server_name"] = key_server.second["server_name"];
		serversJson[key_server.first]["ip"] = key_server.second["ip"];
		serversJson[key_server.first]["port"] = key_server.second["port"];
		serversJson[key_server.first]["mandatory"] = key_server.second["mandatory"];
		serversJson[key_server.first]["auto_reconnect"] = key_server.second["auto_reconnect"];
		serverKeys.push_back(key_server.first);
	}

	for (const auto& key_operation : tcpc_umap_operation_config_metadata) {
		operationsJson[key_operation.first]["id"] = key_operation.second["id"];
		operationsJson[key_operation.first]["server_key"] = key_operation.second["server_key"];
		operationsJson[key_operation.first]["data_size"] = key_operation.second["data_size"];
		operationsJson[key_operation.first]["no_of_data"] = key_operation.second["no_of_data"];
		operationsJson[key_operation.first]["read_timeout_ms"] = key_operation.second["read_timeout_ms"];
		operationsJson[key_operation.first]["operation_type"] = key_operation.second["operation_type"];
		operationsJson[key_operation.first]["operation_mode"] = key_operation.second["operation_mode"];
		operationsJson[key_operation.first]["on_write_new_value"] = key_operation.second["on_write_new_value"];
		operationsJson[key_operation.first]["cyclic_time"] = key_operation.second["cyclic_time"];
		operationsJson[key_operation.first]["on_change_bool_index"] = key_operation.second["on_change_bool_index"];
		operationKeys.push_back(key_operation.first);

	}


	tcpc_serverNames = new std::string[serversJson.size()];
	tcpc_serverIps = new std::string[serversJson.size()];
	int index = 0;
	// Initialize server configurations
	for (json::iterator it = serversJson.begin(); it != serversJson.end(); ++it) {
		tcpc_serverNames[index] = (*it)["server_name"];
		tcpc_serverIps[index] = (*it)["ip"];
		tcpc_umapServerConfig[it.key()].server_name = tcpc_serverNames[index].c_str();
		tcpc_umapServerConfig[it.key()].ip = tcpc_serverIps[index].c_str();
		tcpc_umapServerConfig[it.key()].port = (*it)["port"];
		tcpc_umapServerConfig[it.key()].mandatory = (*it)["mandatory"];
		tcpc_umapServerConfig[it.key()].auto_reconnect = (*it)["auto_reconnect"];
		index++;
	}

	tcpc_myDataIndexCalaculation(operationsJson);
	// Initialize server operations from JSON data
	for (json::iterator it = operationsJson.begin(); it != operationsJson.end(); ++it) {
		tcpc_umapServerOperation[it.key()].server_key = (*it)["server_key"];
		tcpc_umapServerOperation[it.key()].read_timeout_ms = (*it)["read_timeout_ms"];
		tcpc_umapServerOperation[it.key()].data_size = (*it)["data_size"];
		tcpc_umapServerOperation[it.key()].no_of_data = (*it)["no_of_data"];
		tcpc_umapServerOperation[it.key()].operation_type = (*it)["operation_type"];
		tcpc_umapServerOperation[it.key()].myData_index = (*it)["myData_index"];
		tcpc_umapServerOperation[it.key()].on_write_new_value = (*it)["on_write_new_value"];
		tcpc_umapServerOperation[it.key()].operation_mode = (*it)["operation_mode"];
		tcpc_umapServerOperation[it.key()].cyclic_time = (*it)["cyclic_time"];
		tcpc_umapServerOperation[it.key()].on_change_bool_index = (*it)["on_change_bool_index"];
	}
	tcpc_myDataIndexCalaculation(operationsJson);
	tcpc_setDataToSharedMemory_fromJson(tcpc_sharedDataConfig, serversJson, operationsJson);
	for (const auto& key_operationDataMapping : tcpc_umap_operation_datamapping_config_metadata) {
		tcpc_datamapping_metadata_to_config_umap(key_operationDataMapping.second);
		OperationDataMappingKeys.push_back(key_operationDataMapping.first);
	}
	if (serverKeys.size()) {
		for (int i = 0; i < serverKeys.size(); i++)
		{
			if (tcpc_umap_server_config_metadata.count(serverKeys[i])) {
				tcpc_umap_server_config_metadata[serverKeys[i]]["sync"] = 1;
			}
		}
	}
	if (operationKeys.size()) {
		for (int i = 0; i < operationKeys.size(); i++)
		{
			if (tcpc_umap_operation_config_metadata.count(operationKeys[i])) {
				tcpc_umap_operation_config_metadata[operationKeys[i]]["sync"] = 1;
			}
		}
	}
	if (OperationDataMappingKeys.size()) {
		for (int i = 0; i < OperationDataMappingKeys.size(); i++)
		{
			if (tcpc_umap_operation_datamapping_config_metadata.count(OperationDataMappingKeys[i])) {
				tcpc_umap_operation_datamapping_config_metadata[OperationDataMappingKeys[i]]["sync"] = 1;
			}
		}
	}
	LogsUpdate(source::TCPC, Event::SHM_STORE, result::SUCCESS, getFormattedTimestamp(), { "message","metadata maps to child" });
	return 0;
}
void tcpc_processSignal(int signal) {

	switch (signal)
	{
	case 0:
		//do nothing
		LogsUpdate(source::TCPC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Do Nothing" });
		tcpc_socketOperation.store(0);
		break;
	case 1:
		// begin
		LogsUpdate(source::TCPC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Begin" });
		tcpc_socketOperation.store(1);
		break;
	case 2:
		//terminate
		tcpc_sharedData[TCPC_SHM_DIAG_TCPC_PROCESS_CONTROL_INDEX] = TCPC_PROCESS_CONTROL_STOP;
		Sleep(3000);
		tcpc_socketOperation.store(2);
		LogsUpdate(source::TCPC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Terminate" });
		tcpc_sharedData[TCPC_SHM_DIAG_TCPC_PROCESS_CONTROL_INDEX] = TCPC_PROCESS_CONTROL_TERMINATE;
		break;
	case 3:
		// start
		if (tcpc_sharedData[TCPC_SHM_DIAG_TCPC_PROCESS_CONTROL_INDEX] == TCPC_PROCESS_CONTROL_STOP) {
			LogsUpdate(source::TCPC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Start" });
			tcpc_sharedData[TCPC_SHM_DIAG_TCPC_PROCESS_CONTROL_INDEX] = TCPC_PROCESS_CONTROL_START;
		}
		break;
	case 4:
		// stop
		LogsUpdate(source::TCPC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Stop" });
		tcpc_sharedData[TCPC_SHM_DIAG_TCPC_PROCESS_CONTROL_INDEX] = TCPC_PROCESS_CONTROL_STOP;
		break;
	case 5:
		//reconfig
		LogsUpdate(source::TCPC, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Reconfig" });
		tcpc_sharedData[TCPC_SHM_DIAG_TCPC_PROCESS_CONTROL_INDEX] = TCPC_PROCESS_CONTROL_RECONFIG;
		break;
	default:
		LogsUpdate(source::TCPC, Event::SIGNAL_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Unknown signal received" });
		std::cerr << "Unknown signal received (TCPC): " << signal << std::endl;
		break;
	}
}
int tcpc_runChildProcess() {

	// Get the parent process's starting directory
	wchar_t parentDirectory[MAX_PATH];
	GetCurrentDirectory(MAX_PATH, parentDirectory);

	// Start the child process
	STARTUPINFO si1 = { sizeof(si1) };
	PROCESS_INFORMATION pi1;
	ZeroMemory(&si1, sizeof(si1));
	si1.cb = sizeof(si1);

	bool startIndex = false;
	bool terminateIndex = false;
	DWORD exitCode;
	while (true) {

		switch (tcpc_socketOperation.load())
		{
		case 1:
		{
			std::string cmdLine1s = "IPC_Child_TCP_Client.exe" + (string)" ";  // Pass parameters to the child process
			std::wstring cmdLine1ws(cmdLine1s.begin(), cmdLine1s.end());
			cmdLine1ws.append(TCPC_SHM_NAME_CONFIG); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(L"1"); // add shared memory operations name and events names config name with id to the arguments of the child
			cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(TCPC_SHM_NAME_DIAG); // add shared memory diagnostics name to the arguments of the child and default size is 100 KB


			if (!CreateProcess(
				NULL,   // Name of the child process executable
				(LPWSTR)cmdLine1ws.c_str(),           // Command line
				NULL,           // Process handle not inheritable
				NULL,           // Thread handle not inheritable
				FALSE,          // Set handle inheritance to FALSE
				0,              // No creation flags
				NULL,           // Use parent's environment block
				parentDirectory,// Use parent's starting directory
				&si1,            // Pointer to STARTUPINFO structure
				&pi1)) {         // Pointer to PROCESS_INFORMATION structure
				LogsUpdate(source::TCPC, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Create Process failed" });
				std::cerr << "CreateProcess failed (" << GetLastError() << ")" << std::endl;
				UnmapViewOfFile(tcpc_sharedData);
				CloseHandle(tcpc_hMapFile);
				return 1;
			}
			LogsUpdate(source::TCPC, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Running Child Process" });
			//Sleep(100);// Wait for a brief period to allow the child process to initialize

			//tcpc_sharedData[TCPC_SHM_SIZE - 1] = 1;   // to stop the cyclic operation and the communication update the value to 0

			//thread t1(my_handler, tcpc_sharedData, TCPC_SHM_SIZE - 1);


			/************************************** TCPC_final (Begin) ************************************************/

				// Set the system timer resolution to 1 millisecond
				//timeBeginPeriod(1);
			WaitForSingleObject(tcpc_startEvent, 5000);
			ResetEvent(tcpc_startEvent);

			tcpc_sharedData[TCPC_SHM_DIAG_TCPC_PROCESS_CONTROL_INDEX] = TCPC_PROCESS_CONTROL_START;
			startIndex = true;
			while (tcpc_sharedData[TCPC_SHM_DIAG_TCPC_PROCESS_CONTROL_INDEX] != TCPC_PROCESS_CONTROL_TERMINATE) {
				switch (tcpc_sharedData[TCPC_SHM_DIAG_TCPC_PROCESS_CONTROL_INDEX])
				{
				case TCPC_PROCESS_CONTROL_START:
				case TCPC_PROCESS_CONTROL_STOP:
					GetExitCodeProcess(pi1.hProcess, &exitCode);
					if (exitCode != STILL_ACTIVE) {
						LogsUpdate(source::TCPC, Event::CHILD_PROCESS, result::Terminated, getFormattedTimestamp(), { "message","Child process exited" });
						std::cout << "Child process exited with code: " << exitCode << "\n";
						tcpc_processSignal(2);
						break;
					}
					Sleep(1000); // Poll every second
					break;
				case TCPC_PROCESS_CONTROL_RECONFIG:
					ResetEvent(tcpc_startEvent);
					ResetEvent(tcpc_endEvent);
					ResetEvent(tcpc_ackEvent);
					WaitForSingleObject(pi1.hProcess, INFINITE);

					//CloseHandle(pi1.hProcess);
					//CloseHandle(pi1.hThread);
					ZeroMemory(&pi1, sizeof(PROCESS_INFORMATION));

					cmdLine1s = "IPC_Child_TCP_Client.exe" + (string)" ";  // Pass parameters to the child process
					cmdLine1ws.assign(cmdLine1s.begin(), cmdLine1s.end());
					cmdLine1ws.append(TCPC_SHM_NAME_CONFIG); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(L"1"); // add shared memory operations name and events names config name with id to the arguments of the child
					cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(TCPC_SHM_NAME_DIAG); // add shared memory diagnostics name to the arguments of the child and default size is 100 KB

					tcpc_sharedData[TCPC_SHM_DIAG_TCPC_PROCESS_CONTROL_INDEX] = TCPC_PROCESS_CONTROL_START;

					if (!CreateProcess(
						NULL,   // Name of the child process executable
						(LPWSTR)cmdLine1ws.c_str(),           // Command line
						NULL,           // Process handle not inheritable
						NULL,           // Thread handle not inheritable
						FALSE,          // Set handle inheritance to FALSE
						0,              // No creation flags
						NULL,           // Use parent's environment block
						parentDirectory,// Use parent's starting directory
						&si1,            // Pointer to STARTUPINFO structure
						&pi1)) {         // Pointer to PROCESS_INFORMATION structure
						LogsUpdate(source::TCPC, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Create Process failed" });
						std::cerr << "CreateProcess failed (" << GetLastError() << ")" << std::endl;
						UnmapViewOfFile(tcpc_sharedData);
						CloseHandle(tcpc_hMapFile);
						UnmapViewOfFile(tcpc_sharedDataConfig);
						CloseHandle(tcpc_hMapFileConfig);
						delete tcpc_diagQueuep;
						return 1;
					}
					LogsUpdate(source::TCPC, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Running Child Process" });
					WaitForSingleObject(tcpc_startEvent, 5000);
					ResetEvent(tcpc_startEvent);
					break;

				default:
					std::cerr << "Unsupported Process control flag " << tcpc_sharedData[TCPC_SHM_DIAG_TCPC_PROCESS_CONTROL_INDEX] << std::endl;
					break;
				}

			}
			// Restore the original system timer resolution
			//timeEndPeriod(1);
			SetEvent(tcpc_ackEvent);
			ResetEvent(tcpc_startEvent);
			ResetEvent(tcpc_endEvent);
			ResetEvent(tcpc_ackEvent);
			WaitForSingleObject(pi1.hProcess, INFINITE);
			//setDiagToJsonFileTillEnd();
			//t1.detach();

			// Clean up
			delete tcpc_diagQueuep;
			CloseHandle(tcpc_startEvent);
			CloseHandle(tcpc_endEvent);
			CloseHandle(tcpc_ackEvent);
			UnmapViewOfFile(tcpc_sharedData);
			UnmapViewOfFile(tcpc_sharedDataConfig);
			CloseHandle(tcpc_hMapFile);
			CloseHandle(tcpc_hMapFileConfig);
			CloseHandle(pi1.hProcess);
			CloseHandle(pi1.hThread);
			// Clean up allocated memory
			delete[] tcpc_serverNames;
			delete[] tcpc_serverIps;

			terminateIndex = true;
			LogsUpdate(source::TCPC, Event::CHILD_PROCESS, result::Terminated, getFormattedTimestamp(), { "message","Child process exited" });


		}
		break;
		default:
			break;
		}
		if (terminateIndex) {
			break;
		}
	}

	return 0;
}

int tcpc_read_to_tag(byte tcpc_sharedData[], string operation_key) {
	if (!tcpc_umapServerOperation.count(operation_key)) {
		LogsUpdate(source::TCPC, Event::READ_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		cerr << "opearation key not exist !" << endl;
		return -1;
	}
	vector <string> correspondingDataMappingKeys;
	for (const auto& key_DataMapping : tcpc_umap_datamapping) {
		if (key_DataMapping.second.operation_key == operation_key) {
			correspondingDataMappingKeys.push_back(key_DataMapping.first);
		}
	}
	S7_SetDIntAt(tcpc_sharedData, TCPC_SHM_INDEX_START_INDEX, tcpc_umapServerOperation[operation_key].myData_index); // index
	S7_SetDIntAt(tcpc_sharedData, TCPC_SHM_DATA_SIZE_START_INDEX, tcpc_umapServerOperation[operation_key].data_size); // data type
	S7_SetByteAt(tcpc_sharedData, TCPC_SHM_RW_START_INDEX, READ); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(tcpc_sharedData, TCPC_SHM_NO_OF_VALUES_START_INDEX, tcpc_umapServerOperation[operation_key].no_of_data); // no of values
	memset((tcpc_sharedData + TCPC_SHM_VALUE_START_INDEX), '\0', static_cast<size_t>(tcpc_umapServerOperation[operation_key].data_size) + 1);

	SetEvent(tcpc_ackEvent);
	WaitForSingleObject(tcpc_endEvent, 5000);
	ResetEvent(tcpc_endEvent);

	if (correspondingDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingDataMappingKeys.size(); i++) {
			switch (tcpc_umap_datamapping[correspondingDataMappingKeys[i]].TagDataType)
			{
			case TagDataType::BYTE_TYPE:
				globalByteTags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetByteAt(tcpc_sharedData, static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::SINT_TYPE:
				globalSIntTags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetSIntAt(tcpc_sharedData, static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::BOOL_TYPE:
			{
				int byte_sub_offset = static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset);
				int bit_sub_offset = static_cast<int>(round((tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset - byte_sub_offset) * 10));
				globalBoolTags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = (S7_GetIntAt(tcpc_sharedData, static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset)) >> bit_sub_offset) & 1;
			}
			break;
			case TagDataType::INT_TYPE:
				globalInt16Tags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetIntAt(tcpc_sharedData, static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::INT32_TYPE:
				globalInt32Tags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetDIntAt(tcpc_sharedData, static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::INT64_TYPE:
				globalInt64Tags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetLIntAt(tcpc_sharedData, static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::FLOAT_TYPE:
				globalFloatTags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetRealAt(tcpc_sharedData, static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::WORD_TYPE:
				globalWordTags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetUIntAt(tcpc_sharedData, static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;

			case TagDataType::STRING_TYPE:
			{
				unsigned char  tempChar;
				int dataSize = tcpc_umapServerOperation[operation_key].data_size;
				string Value_str;
				Value_str = "";
				for (int j = 0; j < tcpc_umapServerOperation[operation_key].data_size; j++) {
					tempChar = S7_GetByteAt(tcpc_sharedData, static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset + j));
					if (tempChar == '\0') {
						break;
					}
					Value_str += tempChar;
				}
				globalStringTags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = Value_str;
			}
			break;
			default:
				break;
			}
		}
	}
	LogsUpdate(source::TCPC, Event::READ_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Read Operation" });
	return 0;
}
int tcpc_write_to_tag(byte tcpc_sharedData[], string operation_key) {

	if (!tcpc_umapServerOperation.count(operation_key)) {
		LogsUpdate(source::TCPC, Event::WRITE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		cerr << "opearation key not exist !" << endl;
		return -1;
	}

	vector<string> correspondingDataMappingKeys;
	for (const auto& key_operationDataMapping : tcpc_umap_operation_datamapping_config_metadata) {
		if (key_operationDataMapping.second["operation_key"] == operation_key) {
			correspondingDataMappingKeys.push_back(key_operationDataMapping.first);
		}
	}

	S7_SetDIntAt(tcpc_sharedData, TCPC_SHM_INDEX_START_INDEX, tcpc_umapServerOperation[operation_key].myData_index); // index
	S7_SetDIntAt(tcpc_sharedData, TCPC_SHM_DATA_SIZE_START_INDEX, tcpc_umapServerOperation[operation_key].data_size); // data type
	S7_SetByteAt(tcpc_sharedData, TCPC_SHM_RW_START_INDEX, WRITE); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(tcpc_sharedData, TCPC_SHM_NO_OF_VALUES_START_INDEX, tcpc_umapServerOperation[operation_key].no_of_data); // no of values

	if (correspondingDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingDataMappingKeys.size(); i++) {
			switch (tcpc_umap_datamapping[correspondingDataMappingKeys[i]].TagDataType)
			{
			case TagDataType::BYTE_TYPE:
				S7_SetByteAt(tcpc_sharedData, static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalByteTags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::SINT_TYPE:
				S7_SetSIntAt(tcpc_sharedData, static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalSIntTags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::BOOL_TYPE:
			{
				int byte_sub_offset = static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset);
				int bit_sub_offset = static_cast<int>(round((tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset - byte_sub_offset) * 10));
				S7_SetBitAt(tcpc_sharedData, byte_sub_offset, bit_sub_offset, globalBoolTags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
			}
			break;
			case TagDataType::INT_TYPE:
				S7_SetIntAt(tcpc_sharedData, static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt16Tags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::WORD_TYPE:
				S7_SetUIntAt(tcpc_sharedData, static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalWordTags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::INT32_TYPE:
				S7_SetDIntAt(tcpc_sharedData, static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt32Tags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::INT64_TYPE:
				S7_SetLIntAt(tcpc_sharedData, static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt64Tags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::FLOAT_TYPE:
				S7_SetRealAt(tcpc_sharedData, static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalFloatTags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::STRING_TYPE:
			{
				int string_length = globalStringTags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key].length();
				int dataSize = tcpc_umapServerOperation[operation_key].data_size;
				memset((tcpc_sharedData + static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset)), '\0', static_cast<size_t>(dataSize) + 1);
				memcpy(tcpc_sharedData + static_cast<int>(tcpc_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalStringTags[tcpc_umap_datamapping[correspondingDataMappingKeys[i]].tag_key].data(), string_length);
			}
			break;
			default:
				break;
			}
		}
	}
	SetEvent(tcpc_ackEvent);
	WaitForSingleObject(tcpc_endEvent, INFINITE);
	ResetEvent(tcpc_endEvent);
	LogsUpdate(source::TCPC, Event::WRITE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Write Operation" });
	return 0;
}
int tcpc_operation_to_tag(byte tcpc_sharedData[], string operation_key) {
	int result = 0;
	if (!tcpc_umapServerOperation.count(operation_key)) {
		return -1;
		cerr << "opearation key not exist !" << endl;
	}
	if (tcpc_umapServerOperation[operation_key].operation_type == READ) {
		result = tcpc_read_to_tag(tcpc_sharedData, operation_key);
	}
	else {
		result = tcpc_write_to_tag(tcpc_sharedData, operation_key);
	}

	return 0;
}

int tcpc_apply_action() {
	int result = 0;
	if (tcpc_socketOperation.load() == 0) { // if it's in no change state ===> begin
		result = tcpc_metadata_maps_to_child();
		if (result == 0) {
			LogsUpdate(source::TCPC, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
			tcpc_processSignal(TCPC_PROCESS_SIGNAL_BEGIN);
		}
	}
	else if (tcpc_socketOperation.load() == 2) { // process is terminated
		LogsUpdate(source::TCPC, Event::APPLY_ACTION, result::FAILURE, getFormattedTimestamp(), { "message","Apply Action Fail - Prcess Terminated" });
		result = -1;
	}
	else {
		string child_status = tcpc_get_child_process_status();
		if (child_status == "running") {
			result = tcpc_metadata_maps_to_child();
			if (result == 0) {
				LogsUpdate(source::TCPC, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
				tcpc_processSignal(TCPC_PROCESS_SIGNAL_RECONFIG);
			}
		}
		else if (child_status == "stopped") {
			LogsUpdate(source::TCPC, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
			tcpc_processSignal(TCPC_PROCESS_SIGNAL_START);
		}
		else if (child_status == "terminated") {
			LogsUpdate(source::TCPC, Event::APPLY_ACTION, result::FAILURE, getFormattedTimestamp(), { "message","Apply Action Fail - Prcess Terminated" });
			result = -1;
		}
	}
	return result;
}

int tcpc_umap_operation_data_mapping_config_add(const json& data)
{
	LogsUpdate(source::TCPC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding operation data mapping" });

	json j = data;
	j["sync"] = 0;
	tcpc_umap_operation_datamapping_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int tcpc_umap_operation_data_mapping_config_delete(const json& data)
{
	LogsUpdate(source::TCPC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete operation data mapping" });

	json j = data;
	tcpc_umap_operation_datamapping_config_metadata.erase(j["id"].get<string>());
	return 0;
}
json tcpc_umap_operation_data_mapping_config_get(const json& data)
{
	LogsUpdate(source::TCPC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting operation data mapping" });

	json j = data;
	json config(json::value_t::object);
	config = tcpc_umap_operation_datamapping_config_metadata[j["id"].get<string>()];
	return config;
}
json tcpc_umap_operation_data_mapping_config_get_all()
{
	LogsUpdate(source::TCPC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all operation data mapping" });

	json configs(json::value_t::array);
	for (const auto& key_operationDataMapping : tcpc_umap_operation_datamapping_config_metadata) {
		configs.push_back(key_operationDataMapping.second);
	}
	//if (tcpc_umap_operation_datamapping_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int tcpc_umap_operation_data_mapping_config_delete_all()
{
	LogsUpdate(source::TCPC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all operation data mapping" });
	tcpc_umap_operation_datamapping_config_metadata.clear();
	return 0;
}

int tcpc_umap_operation_config_add(const json& data)
{
	LogsUpdate(source::TCPC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding operation" });

	json j = data;
	j["sync"] = 0;
	tcpc_umap_operation_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int tcpc_umap_operation_config_delete(const json& data)
{
	LogsUpdate(source::TCPC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete operation" });

	json j = data;
	tcpc_umap_operation_config_metadata.erase(j["id"].get<string>());
	vector<string> correspondingOpsDataMappingKeys;
	for (const auto& key_operationDataMapping : tcpc_umap_operation_datamapping_config_metadata) {
		if (key_operationDataMapping.second["operation_key"] == j["id"].get<string>()) {
			correspondingOpsDataMappingKeys.push_back(key_operationDataMapping.first);
		}
	}
	if (correspondingOpsDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingOpsDataMappingKeys.size(); i++) {
			json temp;
			temp["id"] = correspondingOpsDataMappingKeys[i];
			tcpc_umap_operation_data_mapping_config_delete(temp);
		}
	}
	return 0;
}
json tcpc_umap_operation_config_get(const json& data)
{
	LogsUpdate(source::TCPC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting operation" });

	json j = data;
	json config(json::value_t::object);
	config = tcpc_umap_operation_config_metadata[j["id"].get<string>()];
	return config;
}
json tcpc_umap_operation_config_get_all()
{
	LogsUpdate(source::TCPC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all operations" });

	json configs(json::value_t::array);
	for (const auto& key_operation : tcpc_umap_operation_config_metadata) {
		configs.push_back(key_operation.second);
	}
	//if (tcpc_umap_operation_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int tcpc_umap_operation_config_delete_all()
{
	LogsUpdate(source::TCPC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all operations" });

	int result = 0;
	tcpc_umap_operation_config_metadata.clear();
	result |= tcpc_umap_operation_data_mapping_config_delete_all();
	return result;
}

int tcpc_umap_server_config_add(const json& data)
{
	LogsUpdate(source::TCPC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding server" });

	json j = data;
	j["sync"] = 0;
	tcpc_umap_server_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int tcpc_umap_server_config_delete(const json& data)
{
	LogsUpdate(source::TCPC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete server" });

	json j = data;
	tcpc_umap_server_config_metadata.erase(j["id"].get<string>());
	vector<string> correspondingOperationsKeys;
	for (const auto& key_operation : tcpc_umap_operation_config_metadata) {
		if (key_operation.second["server_key"] == j["id"].get<string>()) {
			correspondingOperationsKeys.push_back(key_operation.first);
		}
	}
	if (correspondingOperationsKeys.size() > 0) {
		for (int i = 0; i < correspondingOperationsKeys.size(); i++) {
			json temp;
			temp["id"] = correspondingOperationsKeys[i];
			tcpc_umap_operation_config_delete(temp);
		}
	}
	return 0;
}
json tcpc_umap_server_config_get(const json& data)
{
	LogsUpdate(source::TCPC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting server" });
	json j = data;
	json config(json::value_t::object);
	config = tcpc_umap_server_config_metadata[j["id"].get<string>()];
	return config;
}
json tcpc_umap_server_config_get_all()
{
	LogsUpdate(source::TCPC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all servers" });
	json configs(json::value_t::array);
	for (const auto& key_server : tcpc_umap_server_config_metadata) {
		configs.push_back(key_server.second);
	}
	//if (tcpc_umap_server_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int tcpc_umap_server_config_delete_all()
{
	LogsUpdate(source::TCPC, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all servers" });

	int result = 0;
	tcpc_umap_server_config_metadata.clear();
	result |= tcpc_umap_operation_config_delete_all();
	return result;
}
json tcpc_umaps_configs_get_all_metadata()
{
	json configs(json::value_t::object);
	configs["servers"] = tcpc_umap_server_config_get_all();
	configs["operations"] = tcpc_umap_operation_config_get_all();
	configs["operations_data_mapping"] = tcpc_umap_operation_data_mapping_config_get_all();
	
	LogsUpdate(source::TCPC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all metadata" });
	return configs;
}
json tcpc_umaps_configs_get_all()
{
	json configs(json::value_t::object);
	configs = industrial_comm_config["industrial_communications"]["TCPC"];
	LogsUpdate(source::TCPC, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all data" });
	return configs;
}

json tcpc_getDiagTillEnd() {
	int result = 0;
	json jsonData;
	json fullJsonData;
	while (true) {
		result = tcpc_diagQueuep->pop(jsonData);
		// Step 4: Parse the JSON string back to JSON object
		if (result != 0) {
			break;
		}

		// Append new log entry
		fullJsonData.push_back(jsonData);
	}
	LogsUpdate(source::TCPC, Event::DIAGNOSTICS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Diagnostics" });
	return fullJsonData;

}

int tcpc_save_all_configs(const json& data) {
	json j = data;
	string path = j["path"].get<string>();

	std::ifstream logFileRead(path);
	if (logFileRead.good()) {
		industrial_comm_config.clear();
		logFileRead >> industrial_comm_config;
		logFileRead.close();
	}

	industrial_comm_config["industrial_communications"]["TCPC"]["servers"] = tcpc_umap_server_config_metadata;
	industrial_comm_config["industrial_communications"]["TCPC"]["operations"] = tcpc_umap_operation_config_metadata;
	industrial_comm_config["industrial_communications"]["TCPC"]["operations_data_mapping"] = tcpc_umap_operation_datamapping_config_metadata;
	// Write updated log data back to file
	std::ofstream logFile(path);
	if (logFile.is_open()) {
		logFile << industrial_comm_config.dump(4); // Indent with 4 spaces for readability
		logFile.close();
	}
	else {
		LogsUpdate(source::TCPC, Event::CONFIG_SAVE, result::FAILURE, getFormattedTimestamp(), { "message","save all configs fail - Unable to open log file from parent" });
		std::cerr << "Unable to open log file from parent." << std::endl;
		return -1;
	}
	LogsUpdate(source::TCPC, Event::CONFIG_SAVE, result::SUCCESS, getFormattedTimestamp(), { "message","save all configs" });
	return 0;
}

int tcpc_stop_process()
{
	try
	{
		tcpc_processSignal(TCPC_PROCESS_SIGNAL_STOP);
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return -1;
	}
	return 0;
}

int tcpc_SHM_updateServersStatusControl(byte tcpc_sharedData[], string key, string connectionControl, bool autoReconnect, bool autoReconnectChangeState) {
	json serverStatusControlJsonFull;
	if (S7_GetDIntAt(tcpc_sharedData, TCPC_SHM_DIAG_CONN_CONTROL_SIZE) == 0) {
		string statusJsonString = R"( {"type": "connectionStatusControl", "statuses": {}} )";
		try {
			LogsUpdate(source::TCPC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Connection Status Control" });
			serverStatusControlJsonFull = json::parse(statusJsonString);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::TCPC, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Connection Status Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	else {
		std::string jsonStringFull(((char*)tcpc_sharedData) + TCPC_SHM_DIAG_CONN_CONTROL, S7_GetDIntAt(tcpc_sharedData, TCPC_SHM_DIAG_CONN_CONTROL_SIZE));
		try {
			LogsUpdate(source::TCPC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Connection Status Control" });
			serverStatusControlJsonFull = json::parse(jsonStringFull);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::TCPC, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Connection Status Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}

	json statusJson;
	if (!autoReconnectChangeState) {
		statusJson[key]["connect_control"] = connectionControl;
		statusJson[key]["done"] = false;
	}
	else {
		statusJson[key]["auto_reconnect"] = autoReconnect;
	}
	serverStatusControlJsonFull["statuses"].update(statusJson, true);
	int size = storeJsonInSharedMemory(tcpc_sharedData, TCPC_SHM_DIAG_CONN_CONTROL, serverStatusControlJsonFull, TCPC_SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
	if (size) {
		S7_SetDIntAt(tcpc_sharedData, TCPC_SHM_DIAG_CONN_CONTROL_SIZE, size);
	}
	return size;
}
int tcpc_SHM_updateOperationsExecuteControl(byte tcpc_sharedData[], string key, string executeCommand) {
	json operationStatusControlJsonFull;
	if (S7_GetDIntAt(tcpc_sharedData, TCPC_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE) == 0) {
		string statusJsonString = R"( {"type": "execute", "statuses": {}} )";
		try {
			LogsUpdate(source::TCPC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Operations Execute Control" });
			operationStatusControlJsonFull = json::parse(statusJsonString);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::TCPC, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Operations Execute Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	else {
		std::string jsonStringFull(((char*)tcpc_sharedData) + TCPC_SHM_DIAG_OP_EXECUTE_CONTROL, S7_GetDIntAt(tcpc_sharedData, TCPC_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE));
		try {
			LogsUpdate(source::TCPC, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","Operations Execute Control" });
			operationStatusControlJsonFull = json::parse(jsonStringFull);
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::TCPC, Event::CONFIG_UPDATE, result::FAILURE, getFormattedTimestamp(), { "message","Operations Execute Control Fail - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}

	json statusJson;
	statusJson[key]["execute_command"] = executeCommand;
	statusJson[key]["done"] = false;


	operationStatusControlJsonFull["statuses"].update(statusJson, true);
	int size = storeJsonInSharedMemory(tcpc_sharedData, TCPC_SHM_DIAG_OP_EXECUTE_CONTROL, operationStatusControlJsonFull, TCPC_SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE);
	if (size) {
		S7_SetDIntAt(tcpc_sharedData, TCPC_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE, size);
	}
	return size;
}

string tcpc_umap_operation_read_value(const json& data) {
	json j = data;
	string operationKey = j["id"];
	if (!tcpc_umapServerOperation.count(operationKey)) {
		LogsUpdate(source::TCPC, Event::READ_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		return "";
	}

	string Value[100];

	//read
	S7_SetDIntAt(tcpc_sharedData, TCPC_SHM_INDEX_START_INDEX, tcpc_umapServerOperation[operationKey].myData_index); // index
	S7_SetDIntAt(tcpc_sharedData, TCPC_SHM_DATA_SIZE_START_INDEX, tcpc_umapServerOperation[operationKey].data_size); // data type
	S7_SetByteAt(tcpc_sharedData, TCPC_SHM_RW_START_INDEX, READ); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(tcpc_sharedData, TCPC_SHM_NO_OF_VALUES_START_INDEX, tcpc_umapServerOperation[operationKey].no_of_data); // no of values
	string singleValue;
	memset((tcpc_sharedData + TCPC_SHM_VALUE_START_INDEX), '\0', static_cast<size_t>(tcpc_umapServerOperation[operationKey].data_size) + 1);

	SetEvent(tcpc_ackEvent);
	WaitForSingleObject(tcpc_endEvent, 5000);
	ResetEvent(tcpc_endEvent);
	unsigned char  tempChar;
	int dataSize = tcpc_umapServerOperation[operationKey].data_size;
	for (int i = 0; i < tcpc_umapServerOperation[operationKey].no_of_data; i++)
	{
		Value[i] = "";
		for (int j = 0; j < tcpc_umapServerOperation[operationKey].data_size; j++) {
			tempChar = S7_GetByteAt(tcpc_sharedData, TCPC_SHM_VALUE_START_INDEX + (dataSize * i) + j);
			if (tempChar == '\0') {
				break;
			}
			Value[i] += tempChar;
		}
		singleValue = Value[i];
	}

	LogsUpdate(source::TCPC, Event::READ_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Read Operation" });
	return singleValue;
}
int tcpc_umap_operation_write_value(const json& data) {
	json j = data;
	string operationKey = j["id"];
	if (!tcpc_umapServerOperation.count(operationKey)) {
		LogsUpdate(source::TCPC, Event::WRITE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		return -1;
	}

	string Value[100];

	S7_SetDIntAt(tcpc_sharedData, TCPC_SHM_INDEX_START_INDEX, tcpc_umapServerOperation[operationKey].myData_index); // index
	S7_SetDIntAt(tcpc_sharedData, TCPC_SHM_DATA_SIZE_START_INDEX, tcpc_umapServerOperation[operationKey].data_size); // data type
	S7_SetByteAt(tcpc_sharedData, TCPC_SHM_RW_START_INDEX, WRITE); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(tcpc_sharedData, TCPC_SHM_NO_OF_VALUES_START_INDEX, tcpc_umapServerOperation[operationKey].no_of_data); // no of values
	int dataSize = tcpc_umapServerOperation[operationKey].data_size;

	for (int i = 0; i < tcpc_umapServerOperation[operationKey].no_of_data; i++)
	{
		Value[i] = j["value"];
		memset((tcpc_sharedData + TCPC_SHM_VALUE_START_INDEX), '\0', static_cast<size_t>(dataSize) + 1);
		memcpy(tcpc_sharedData + TCPC_SHM_VALUE_START_INDEX, Value[i].data(), Value[i].length());
	}
	SetEvent(tcpc_ackEvent);
	WaitForSingleObject(tcpc_endEvent, INFINITE);
	ResetEvent(tcpc_endEvent);
	LogsUpdate(source::TCPC, Event::WRITE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Write Operation" });
	return 0;

}
json tcpc_diagnostics_get_all()
{
	json configs(json::value_t::array);
	configs = tcpc_getDiagTillEnd();
	return configs;
}

int tcpc_operation_execute_order(const json& data)
{
	json j = data;
	string operationKey = j["id"];
	if (!tcpc_umapServerOperation.count(operationKey)) {
		LogsUpdate(source::TCPC, Event::EXECUTE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Sending Operation Execute Order Fail" });
		return -1;
	}
	int result = tcpc_SHM_updateOperationsExecuteControl(tcpc_sharedData, operationKey, "execute_once");
	if (result <= 0) {
		LogsUpdate(source::TCPC, Event::EXECUTE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Sending Operation Execute Order Fail" });
		return -2;
	}
	LogsUpdate(source::TCPC, Event::EXECUTE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Sending Operation Execute Order" });
	return 0;
}
int tcpc_server_connection_order(const json& data)
{
	json j = data;
	string serverKey = j["id"];
	if (!tcpc_umapServerConfig.count(serverKey)) {
		LogsUpdate(source::TCPC, Event::CONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Connection Order Fail - key not found" });
		return -1;
	}


	int result = tcpc_SHM_updateServersStatusControl(tcpc_sharedData, serverKey, "connect", false, false);
	if (result <= 0) {
		LogsUpdate(source::TCPC, Event::CONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Connection Order Fail" });
		return -2;
	}
	LogsUpdate(source::TCPC, Event::CONNECTION_ORDER, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Connection Order" });
	return 0;
}
int tcpc_server_disconnection_order(const json& data)
{
	json j = data;
	string serverKey = j["id"];
	if (!tcpc_umapServerConfig.count(serverKey)) {
		LogsUpdate(source::TCPC, Event::DISCONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Disconnection Order Fail - key not found" });
		return -1;
	}


	int result = tcpc_SHM_updateServersStatusControl(tcpc_sharedData, serverKey, "disconnect", false, false);
	if (result <= 0) {
		LogsUpdate(source::TCPC, Event::DISCONNECTION_ORDER, result::FAILURE, getFormattedTimestamp(), { "message","Tag Disconnection Order Fail" });
		return -2;
	}
	LogsUpdate(source::TCPC, Event::DISCONNECTION_ORDER, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Disconnection Order" });
	return 0;
}
int tcpc_server_reconnect_enable_order(const json& data)
{
	json j = data;
	string serverKey = j["id"];
	if (!tcpc_umapServerConfig.count(serverKey)) {
		LogsUpdate(source::TCPC, Event::RECONNECT_ENABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Enable Order Fail - key not found" });
		return -1;
	}


	int result = tcpc_SHM_updateServersStatusControl(tcpc_sharedData, serverKey, "", true, true);
	if (result <= 0) {
		LogsUpdate(source::TCPC, Event::RECONNECT_ENABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Enable Order Fail" });
		return -2;
	}
	LogsUpdate(source::TCPC, Event::RECONNECT_ENABLE, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Reconnection Enable Order" });
	return 0;
}
int tcpc_server_reconnect_disable_order(const json& data)
{
	json j = data;
	string serverKey = j["id"];
	if (!tcpc_umapServerConfig.count(serverKey)) {
		LogsUpdate(source::TCPC, Event::RECONNECT_DISABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Disable Order Fail - key not found" });
		return -1;
	}


	int result = tcpc_SHM_updateServersStatusControl(tcpc_sharedData, serverKey, "", false, true);
	if (result <= 0) {
		LogsUpdate(source::TCPC, Event::RECONNECT_DISABLE, result::FAILURE, getFormattedTimestamp(), { "message","Tag Reconnection Disable Order Fail" });
		return -2;
	}
	LogsUpdate(source::TCPC, Event::RECONNECT_DISABLE, result::SUCCESS, getFormattedTimestamp(), { "message","Tag Reconnection Disable Order" });
	return 0;
}
json tcpc_get_operations_execute_count()
{
	json statuses(json::value_t::object);
	json parsedJson;
	if (S7_GetDIntAt(tcpc_sharedData, TCPC_SHM_DIAG_OP_EXECUTE_COUNT_SIZE) != 0) {
		std::string jsonString(((char*)tcpc_sharedData) + TCPC_SHM_DIAG_OP_EXECUTE_COUNT, S7_GetDIntAt(tcpc_sharedData, TCPC_SHM_DIAG_OP_EXECUTE_COUNT_SIZE));
		try {
			parsedJson = json::parse(jsonString);
			if (parsedJson.contains("statuses")) {
				statuses = parsedJson["statuses"];
			}
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::TCPC, Event::EXECUTE_COUNT, result::FAILURE, getFormattedTimestamp(), { "message","Execute Operation Count - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	LogsUpdate(source::TCPC, Event::EXECUTE_COUNT, result::SUCCESS, getFormattedTimestamp(), { "message","Execute Operation Count" });
	return statuses;
}
json tcpc_get_servers_connection_status()
{
	json statuses(json::value_t::object);
	json parsedJson;
	if (S7_GetDIntAt(tcpc_sharedData, TCPC_SHM_DIAG_CONN_STATUS_SIZE) != 0) {
		std::string jsonString(((char*)tcpc_sharedData) + TCPC_SHM_DIAG_CONN_STATUS, S7_GetDIntAt(tcpc_sharedData, TCPC_SHM_DIAG_CONN_STATUS_SIZE));
		try {
			parsedJson = json::parse(jsonString);
			if (parsedJson.contains("statuses")) {
				statuses = parsedJson["statuses"];
			}
		}
		catch (const json::parse_error& e) {
			LogsUpdate(source::TCPC, Event::CONNECTION_STATUS, result::FAILURE, getFormattedTimestamp(), { "message","Getting Connections Status - JSON parse error" });
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	LogsUpdate(source::TCPC, Event::CONNECTION_STATUS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Connections Status" });
	return statuses;
}
json tcpc_get_servers_connection_status_full()
{
	json statuses;
	json key_connection = tcpc_get_servers_connection_status();
	for (auto& el : key_connection.items())
	{
		json status;
		status["key"] = el.key();
		if (el.value() == "Connected") {
			status["connection"] = 1;
		}
		else {
			status["connection"] = 0;
		}
		status["mandatory"] = INT(tcpc_umapServerConfig[el.key()].mandatory);
		statuses[el.key()] = status;
	}
	return statuses;
}

/***************************************** Modbus TCP Server *****************************************/

int mbtcps_SHM_updateOperationsExecuteCount(byte sharedData[], string key, int executionCount) {
	json operationsExecuteCountJsonFull;
	if (S7_GetDIntAt(sharedData, MBTCPS_SHM_DIAG_OP_EXECUTE_COUNT_SIZE) == 0) {
		string statusJsonString = R"( {"type": "operationsExecuteCount", "statuses": {}} )";
		try {
			operationsExecuteCountJsonFull = json::parse(statusJsonString);
		}
		catch (const json::parse_error& e) {
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	else {
		std::string jsonStringFull(((char*)sharedData) + MBTCPS_SHM_DIAG_OP_EXECUTE_COUNT, S7_GetDIntAt(sharedData, MBTCPS_SHM_DIAG_OP_EXECUTE_COUNT_SIZE));
		try {
			operationsExecuteCountJsonFull = json::parse(jsonStringFull);
		}
		catch (const json::parse_error& e) {
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}

	json statusJson;

	statusJson[key] = executionCount;
	operationsExecuteCountJsonFull["statuses"].update(statusJson, true);
	int size = storeJsonInSharedMemory(sharedData, MBTCPS_SHM_DIAG_OP_EXECUTE_COUNT, operationsExecuteCountJsonFull, MBTCPS_SHM_DIAG_OP_EXECUTE_COUNT_MAX_SIZE);
	if (size) {
		S7_SetDIntAt(sharedData, MBTCPS_SHM_DIAG_OP_EXECUTE_COUNT_SIZE, size);
	}
	return size;
}

float mbtcps_calculate_operation_mapping_memory_offset(int index, int byte_offset, int bit_offset, int operation_tag_length) {
	int sub_offset = 0;
	sub_offset = MBTCPS_SHM_VALUE_START_INDEX + (index * operation_tag_length) + byte_offset;
	return sub_offset + bit_offset / 10.0f;
}
int mbtcps_init_sharedMemory_Events() {
	LogsUpdate(source::MBTCPS, Event::SHM_INITIALIZATION, result::Start, getFormattedTimestamp(), { "message","Init Shared Memory and Events" });

	// Create a memory-mapped file
	mbtcps_hMapFile = CreateFileMapping(
		INVALID_HANDLE_VALUE,   // Use paging file
		NULL,                   // Default security
		PAGE_READWRITE,         // Read/write access
		0,                      // Maximum object size (high-order DWORD)
		MBTCPS_SHM_SIZE,               // Maximum object size (low-order DWORD)
		MBTCPS_SHM_NAME);              // Name of mapping object

	if (mbtcps_hMapFile == NULL) {
		LogsUpdate(source::MBTCPS, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create file mapping object" });
		std::cerr << "Could not create file mapping object (" << GetLastError() << ")" << std::endl;
		return 1;
	}


	// Map the file to the address space
	mbtcps_sharedData = (byte*)MapViewOfFile(
		mbtcps_hMapFile,               // Handle to map object
		FILE_MAP_ALL_ACCESS,    // Read/write permission
		0,
		0,
		MBTCPS_SHM_SIZE);

	if (mbtcps_sharedData == NULL) {
		LogsUpdate(source::MBTCPS, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not map view of file" });
		std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
		CloseHandle(mbtcps_hMapFile);
		return 1;
	}

	//////////////////////////////////////////////// Shared Memory for Config ////////////////////////////////////////////////
	// Create a memory-mapped file
	mbtcps_hMapFileConfig = CreateFileMapping(
		INVALID_HANDLE_VALUE,   // Use paging file
		NULL,                   // Default security
		PAGE_READWRITE,         // Read/write access
		0,                      // Maximum object size (high-order DWORD)
		MBTCPS_SHM_SIZE_CONFIG,               // Maximum object size (low-order DWORD)
		MBTCPS_SHM_NAME_CONFIG);              // Name of mapping object

	if (mbtcps_hMapFileConfig == NULL) {
		LogsUpdate(source::MBTCPS, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create file mapping object" });
		std::cerr << "Could not create file mapping object (" << GetLastError() << ")" << std::endl;
		return 1;
	}

	mbtcps_sharedDataConfig = (byte*)MapViewOfFile(
		mbtcps_hMapFileConfig,               // Handle to map object
		FILE_MAP_ALL_ACCESS,    // Read/write permission
		0,
		0,
		MBTCPS_SHM_SIZE_CONFIG);

	if (mbtcps_sharedDataConfig == NULL) {
		LogsUpdate(source::MBTCPS, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not map view of file" });
		std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
		CloseHandle(mbtcps_hMapFileConfig);
		CloseHandle(mbtcps_hMapFile);
		return 1;
	}
	//////////////////////////////////////////////// Shared Memory for Diagnostics ////////////////////////////////////////////////
	mbtcps_diagQueuep = new mbtcps_SharedMemoryQueue(MBTCPS_SHM_NAME_DIAG, 1);

	//////////////////////////////////////////////// Events ////////////////////////////////////////////////
	// Create event objects for synchronization
	mbtcps_startEvent = CreateEvent(NULL, TRUE, FALSE, MBTCPS_EVENT_START);
	if (mbtcps_startEvent == NULL) {
		LogsUpdate(source::MBTCPS, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - START" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		UnmapViewOfFile(mbtcps_sharedData);
		CloseHandle(mbtcps_hMapFile);
		UnmapViewOfFile(mbtcps_sharedDataConfig);
		CloseHandle(mbtcps_hMapFileConfig);
		delete mbtcps_diagQueuep;
		return 1;
	}
	mbtcps_endEvent = CreateEvent(NULL, TRUE, FALSE, MBTCPS_EVENT_END);
	if (mbtcps_endEvent == NULL) {
		LogsUpdate(source::MBTCPS, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - END" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		CloseHandle(mbtcps_startEvent);
		UnmapViewOfFile(mbtcps_sharedData);
		CloseHandle(mbtcps_hMapFile);
		UnmapViewOfFile(mbtcps_sharedDataConfig);
		CloseHandle(mbtcps_hMapFileConfig);
		delete mbtcps_diagQueuep;
		return 1;
	}
	mbtcps_ackEvent = CreateEvent(NULL, TRUE, FALSE, MBTCPS_EVENT_ACK);
	if (mbtcps_ackEvent == NULL) {
		LogsUpdate(source::MBTCPS, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - ACK" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		CloseHandle(mbtcps_startEvent);
		CloseHandle(mbtcps_endEvent);
		UnmapViewOfFile(mbtcps_sharedData);
		CloseHandle(mbtcps_hMapFile);
		UnmapViewOfFile(mbtcps_sharedDataConfig);
		CloseHandle(mbtcps_hMapFileConfig);
		delete mbtcps_diagQueuep;
		return 1;
	}
	Sleep(100);
	LogsUpdate(source::MBTCPS, Event::SHM_INITIALIZATION, result::SUCCESS, getFormattedTimestamp(), { "message","Init Shared Memory and Events" });

}
int mbtcps_load_all_configs(const json& data) {
	json j = data;
	string path = j["path"].get<string>();


	std::ifstream logFileRead(path);
	if (logFileRead.good()) {
		industrial_comm_config.clear();
		logFileRead >> industrial_comm_config;
		logFileRead.close();
	}
	else {
		LogsUpdate(source::MBTCPS, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - Unable to open log file from parent" });
		std::cerr << "Unable to open log file from parent." << std::endl;
		return -1;
	}

	//check existance of all keys
	if (!industrial_comm_config.contains("industrial_communications")) {
		LogsUpdate(source::MBTCPS, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain industrial_communications key" });
		std::cerr << "file doesn't contain industrial_communications key" << std::endl;
		return -1;
	}
	if (!industrial_comm_config["industrial_communications"].contains("MBTCPS")) {
		LogsUpdate(source::MBTCPS, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain MBTCPS key indside the industrial_communications key" });
		std::cerr << "file doesn't contain MBTCPS key indside the industrial_communications key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["MBTCPS"].contains("servers")) {
		LogsUpdate(source::MBTCPS, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain MBTCPS-servers key" });
		std::cerr << "file doesn't contain MBTCPS-servers key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["MBTCPS"].contains("operations")) {
		LogsUpdate(source::MBTCPS, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain MBTCPS-operations key" });
		std::cerr << "file doesn't contain MBTCPS-operations key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["MBTCPS"].contains("operations_data_mapping")) {
		LogsUpdate(source::MBTCPS, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain MBTCPS-operations_data_mapping key" });
		std::cerr << "file doesn't contain MBTCPS-operations_data_mapping key" << std::endl;
		return -1;
	}

	//clear the old meta data
	mbtcps_umap_server_config_metadata.clear();
	mbtcps_umap_operation_config_metadata.clear();
	mbtcps_umap_operation_datamapping_config_metadata.clear();
	//load meta data
	mbtcps_umap_server_config_metadata = industrial_comm_config["industrial_communications"]["MBTCPS"]["servers"];
	mbtcps_umap_operation_config_metadata = industrial_comm_config["industrial_communications"]["MBTCPS"]["operations"];
	mbtcps_umap_operation_datamapping_config_metadata = industrial_comm_config["industrial_communications"]["MBTCPS"]["operations_data_mapping"];
	LogsUpdate(source::MBTCPS, Event::CONFIG_LOAD, result::SUCCESS, getFormattedTimestamp(), { "message","load all configs" });
	return 0;
}
string mbtcps_get_child_process_status()
{
	string status = "";

	if (mbtcps_socketOperation.load() == 0) { // if it's in no change state ===> begin
		status = "not begin";
	}
	else { // process is terminated
		try
		{
			switch (mbtcps_sharedData[MBTCPS_SHM_DIAG_MBTCPS_PROCESS_CONTROL_INDEX]) {
			case MBTCPS_PROCESS_CONTROL_START:
				status = "running";
				break;
			case MBTCPS_PROCESS_CONTROL_STOP:
				status = "stopped";
				break;
			case MBTCPS_PROCESS_CONTROL_TERMINATE:
				status = "terminated";
				break;
			case MBTCPS_PROCESS_CONTROL_RECONFIG:
				status = "reconfiguring";
				break;
			default:
				break;
			}
		}
		catch (const std::exception& e)
		{
			LogsUpdate(source::MBTCPS, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Getting Child Process Status Fail" });
			std::cerr << "Error: " << e.what() << std::endl;
		}
	}

	LogsUpdate(source::MBTCPS, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Child Process Status" });
	return status;
}
int mbtcps_datamapping_metadata_to_config_umap(const json& data) {
	json j = data;
	mbtcps_umap_datamapping[j["id"]].id = j["id"];
	mbtcps_umap_datamapping[j["id"]].operation_key = j["operation_key"];
	mbtcps_umap_datamapping[j["id"]].index = j["index"];
	mbtcps_umap_datamapping[j["id"]].byte_offset = j["byte_offset"];
	mbtcps_umap_datamapping[j["id"]].bit_offset = j["bit_offset"];
	mbtcps_umap_datamapping[j["id"]].tag_key = j["tag_key"];
	mbtcps_umap_datamapping[j["id"]].TagDataType = getDataTypeForKey(j["tag_key"]);
	int operation_tag_length = data_length_from_data_type(mbtcps_umap_datamapping[j["id"]].TagDataType);
	mbtcps_umap_datamapping[j["id"]].offset = mbtcps_calculate_operation_mapping_memory_offset(j["index"], j["byte_offset"], j["bit_offset"], operation_tag_length);
	return 0;
}
void mbtcps_IndexCalaculation(json& servers, json& operations) {

	json tempOperations = operations; // Ensure deep copy
	int serverIdIndex = 0;
	json tempServers = servers; // Ensure deep copy
	for (json::iterator it = tempServers.begin(); it != tempServers.end(); ++it) {
		servers[it.key()]["id"] = serverIdIndex++;
	}
	tempServers = servers;
	for (json::iterator it = tempOperations.begin(); it != tempOperations.end(); ++it) {
		string serverKey = (*it)["server_key"];
		for (json::iterator it2 = tempServers.begin(); it2 != tempServers.end(); ++it2) {
			if (serverKey == it2.key()) {
				operations[it.key()]["serverId"] = (*it2)["id"];
				break;
			}
		}
	}

}
void mbtcps_setDataToSharedMemory_fromJson(byte* sharedDataConfig, json& myJsonServers) {
	json fullConfig;
	fullConfig["servers"] = myJsonServers;

	std::string jsonString = fullConfig.dump(); // Convert to string
	cout << jsonString << endl;
	if (jsonString.size() > MBTCPS_SHM_SIZE_CONFIG) {
		LogsUpdate(source::MBTCPS, Event::SHM_STORE, result::FAILURE, getFormattedTimestamp(), { "message","JSON file too large for shared memory" });
		std::cerr << "JSON file too large for shared memory" << std::endl;
		return;
	}
	memcpy(sharedDataConfig, jsonString.c_str(), jsonString.size() + 1); // +1 for null terminator
	LogsUpdate(source::MBTCPS, Event::SHM_STORE, result::SUCCESS, getFormattedTimestamp(), { "message","Setting Data To Shared Memory from Json" });

}

int mbtcps_metadata_maps_to_child() {
	if (mbtcps_umap_server_config_metadata.size() == 0 || mbtcps_umap_operation_config_metadata.size() == 0) {
		LogsUpdate(source::MBTCPS, Event::SHM_STORE, result::FAILURE, getFormattedTimestamp(), { "message","metadata maps to child fail - metadata size is empty" });
		return -1;
	}
	json serversJson, operationsJson;
	vector<string> serverKeys, operationKeys, OperationDataMappingKeys;
	for (const auto& key_server : mbtcps_umap_server_config_metadata) {
		serversJson[key_server.first]["key"] = key_server.second["id"];
		serversJson[key_server.first]["server_name"] = key_server.second["server_name"];
		serversJson[key_server.first]["ip"] = key_server.second["ip"];
		serversJson[key_server.first]["port"] = key_server.second["port"];
		serversJson[key_server.first]["indication_timeout_sec"] = key_server.second["indication_timeout_sec"];
		serversJson[key_server.first]["indication_timeout_usec"] = key_server.second["indication_timeout_usec"];
		serversJson[key_server.first]["no_of_connection"] = key_server.second["no_of_connection"];
		serversJson[key_server.first]["mandatory"] = key_server.second["mandatory"];
		serversJson[key_server.first]["start_address_bits"] = key_server.second["start_address_bits"];
		serversJson[key_server.first]["start_address_input_bits"] = key_server.second["start_address_input_bits"];
		serversJson[key_server.first]["start_address_registers"] = key_server.second["start_address_registers"];
		serversJson[key_server.first]["start_address_input_registers"] = key_server.second["start_address_input_registers"];
		serversJson[key_server.first]["no_of_bits"] = key_server.second["no_of_bits"];
		serversJson[key_server.first]["no_of_input_bits"] = key_server.second["no_of_input_bits"];
		serversJson[key_server.first]["no_of_registers"] = key_server.second["no_of_registers"];
		serversJson[key_server.first]["no_of_input_registers"] = key_server.second["no_of_input_registers"];
		serverKeys.push_back(key_server.first);
	}

	for (const auto& key_operation : mbtcps_umap_operation_config_metadata) {
		operationsJson[key_operation.first]["id"] = key_operation.second["id"];
		operationsJson[key_operation.first]["server_key"] = key_operation.second["server_key"];
		operationsJson[key_operation.first]["start_address"] = key_operation.second["start_address"];
		operationsJson[key_operation.first]["data_type"] = key_operation.second["data_type"];
		operationsJson[key_operation.first]["no_of_addresses"] = key_operation.second["no_of_addresses"];
		operationsJson[key_operation.first]["operation_type"] = key_operation.second["operation_type"];
		operationKeys.push_back(key_operation.first);
	}

	mbtcps_serverNames = new std::string[serversJson.size()];
	mbtcps_serverIps = new std::string[serversJson.size()];
	int index = 0;
	mbtcps_IndexCalaculation(serversJson,operationsJson);

	// Initialize server configurations
	for (json::iterator it = serversJson.begin(); it != serversJson.end(); ++it) {
		mbtcps_serverNames[index] = (*it)["server_name"];
		mbtcps_serverIps[index] = (*it)["ip"];
		mbtcps_umapServerConfig[it.key()].server_name = mbtcps_serverNames[index].c_str();
		mbtcps_umapServerConfig[it.key()].ip = mbtcps_serverIps[index].c_str();
		mbtcps_umapServerConfig[it.key()].serverId = (*it)["id"];
		mbtcps_umapServerConfig[it.key()].port = (*it)["port"];
		mbtcps_umapServerConfig[it.key()].indication_timeout_sec = (*it)["indication_timeout_sec"];
		mbtcps_umapServerConfig[it.key()].indication_timeout_usec = (*it)["indication_timeout_usec"];
		mbtcps_umapServerConfig[it.key()].no_of_connection = (*it)["no_of_connection"];
		mbtcps_umapServerConfig[it.key()].start_address_bits = (*it)["start_address_bits"];
		mbtcps_umapServerConfig[it.key()].start_address_input_bits = (*it)["start_address_input_bits"];
		mbtcps_umapServerConfig[it.key()].start_address_registers = (*it)["start_address_registers"];
		mbtcps_umapServerConfig[it.key()].start_address_input_registers = (*it)["start_address_input_registers"];
		mbtcps_umapServerConfig[it.key()].no_of_bits = (*it)["no_of_bits"];
		mbtcps_umapServerConfig[it.key()].no_of_input_bits = (*it)["no_of_input_bits"];
		mbtcps_umapServerConfig[it.key()].no_of_registers = (*it)["no_of_registers"];
		mbtcps_umapServerConfig[it.key()].no_of_input_registers = (*it)["no_of_input_registers"];
		mbtcps_umapServerConfig[it.key()].mandatory = (*it)["mandatory"];
		index++;
	}

	// Initialize server operations from JSON data
	for (json::iterator it = operationsJson.begin(); it != operationsJson.end(); ++it) {
		mbtcps_umapServerOperation[it.key()].server_key = (*it)["server_key"];
		mbtcps_umapServerOperation[it.key()].serverId = (*it)["serverId"];
		mbtcps_umapServerOperation[it.key()].start_address = (*it)["start_address"];
		mbtcps_umapServerOperation[it.key()].data_type = (*it)["data_type"];
		mbtcps_umapServerOperation[it.key()].no_of_addresses = (*it)["no_of_addresses"];
		mbtcps_umapServerOperation[it.key()].operation_type = (*it)["operation_type"];
	}
	mbtcps_setDataToSharedMemory_fromJson(mbtcps_sharedDataConfig, serversJson);
	for (const auto& key_operationDataMapping : mbtcps_umap_operation_datamapping_config_metadata) {
		mbtcps_datamapping_metadata_to_config_umap(key_operationDataMapping.second);
		OperationDataMappingKeys.push_back(key_operationDataMapping.first);
	}
	if (serverKeys.size()) {
		for (int i = 0; i < serverKeys.size(); i++)
		{
			if (mbtcps_umap_server_config_metadata.count(serverKeys[i])) {
				mbtcps_umap_server_config_metadata[serverKeys[i]]["sync"] = 1;
			}
		}
	}
	if (operationKeys.size()) {
		for (int i = 0; i < operationKeys.size(); i++)
		{
			if (mbtcps_umap_operation_config_metadata.count(operationKeys[i])) {
				mbtcps_umap_operation_config_metadata[operationKeys[i]]["sync"] = 1;
			}
		}
	}
	if (OperationDataMappingKeys.size()) {
		for (int i = 0; i < OperationDataMappingKeys.size(); i++)
		{
			if (mbtcps_umap_operation_datamapping_config_metadata.count(OperationDataMappingKeys[i])) {
				mbtcps_umap_operation_datamapping_config_metadata[OperationDataMappingKeys[i]]["sync"] = 1;
			}
		}
	}
	LogsUpdate(source::MBTCPS, Event::SHM_STORE, result::SUCCESS, getFormattedTimestamp(), { "message","metadata maps to child" });
	return 0;
}
void mbtcps_processSignal(int signal) {

	switch (signal)
	{
	case 0:
		//do nothing
		LogsUpdate(source::MBTCPS, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Do Nothing" });
		mbtcps_socketOperation.store(0);
		break;
	case 1:
		// begin
		LogsUpdate(source::MBTCPS, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Begin" });
		mbtcps_socketOperation.store(1);
		break;
	case 2:
		//terminate
		mbtcps_sharedData[MBTCPS_SHM_DIAG_MBTCPS_PROCESS_CONTROL_INDEX] = MBTCPS_PROCESS_CONTROL_STOP;
		Sleep(3000);
		mbtcps_socketOperation.store(2);
		LogsUpdate(source::MBTCPS, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Terminate" });
		mbtcps_sharedData[MBTCPS_SHM_DIAG_MBTCPS_PROCESS_CONTROL_INDEX] = MBTCPS_PROCESS_CONTROL_TERMINATE;
		break;
	case 3:
		// start
		if (mbtcps_sharedData[MBTCPS_SHM_DIAG_MBTCPS_PROCESS_CONTROL_INDEX] == MBTCPS_PROCESS_CONTROL_STOP) {
			LogsUpdate(source::MBTCPS, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Start" });
			mbtcps_sharedData[MBTCPS_SHM_DIAG_MBTCPS_PROCESS_CONTROL_INDEX] = MBTCPS_PROCESS_CONTROL_START;
		}
		break;
	case 4:
		// stop
		LogsUpdate(source::MBTCPS, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Stop" });
		mbtcps_sharedData[MBTCPS_SHM_DIAG_MBTCPS_PROCESS_CONTROL_INDEX] = MBTCPS_PROCESS_CONTROL_STOP;
		break;
	case 5:
		//reconfig
		LogsUpdate(source::MBTCPS, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Reconfig" });
		mbtcps_sharedData[MBTCPS_SHM_DIAG_MBTCPS_PROCESS_CONTROL_INDEX] = MBTCPS_PROCESS_CONTROL_RECONFIG;
		break;
	default:
		LogsUpdate(source::MBTCPS, Event::SIGNAL_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Unknown signal received" });
		std::cerr << "Unknown signal received (MBTCPS): " << signal << std::endl;
		break;
	}
}

int mbtcps_runChildProcess() {

	// Get the parent process's starting directory
	wchar_t parentDirectory[MAX_PATH];
	GetCurrentDirectory(MAX_PATH, parentDirectory);

	// Start the child process
	STARTUPINFO si1 = { sizeof(si1) };
	PROCESS_INFORMATION pi1;
	ZeroMemory(&si1, sizeof(si1));
	si1.cb = sizeof(si1);

	bool startIndex = false;
	bool terminateIndex = false;
	DWORD exitCode;
	while (true) {

		switch (mbtcps_socketOperation.load())
		{
		case 1:
		{
			std::string cmdLine1s = "IPC_Child_Modbus_Server.exe" + (string)" ";  // Pass parameters to the child process
			std::wstring cmdLine1ws(cmdLine1s.begin(), cmdLine1s.end());
			cmdLine1ws.append(MBTCPS_SHM_NAME_CONFIG); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(L"1"); // add shared memory operations name and events names config name with id to the arguments of the child
			cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(MBTCPS_SHM_NAME_DIAG); // add shared memory diagnostics name to the arguments of the child and default size is 100 KB


			if (!CreateProcess(
				NULL,   // Name of the child process executable
				(LPWSTR)cmdLine1ws.c_str(),           // Command line
				NULL,           // Process handle not inheritable
				NULL,           // Thread handle not inheritable
				FALSE,          // Set handle inheritance to FALSE
				0,              // No creation flags
				NULL,           // Use parent's environment block
				parentDirectory,// Use parent's starting directory
				&si1,            // Pointer to STARTUPINFO structure
				&pi1)) {         // Pointer to PROCESS_INFORMATION structure
				LogsUpdate(source::MBTCPS, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Create Process failed" });
				std::cerr << "CreateProcess failed (" << GetLastError() << ")" << std::endl;
				UnmapViewOfFile(mbtcps_sharedData);
				CloseHandle(mbtcps_hMapFile);
				return 1;
			}
			LogsUpdate(source::MBTCPS, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Running Child Process" });
			//Sleep(100);// Wait for a brief period to allow the child process to initialize

			//mbtcps_sharedData[MBTCPS_SHM_SIZE - 1] = 1;   // to stop the cyclic operation and the communication update the value to 0

			//thread t1(my_handler, mbtcps_sharedData, MBTCPS_SHM_SIZE - 1);


			/************************************** MBTCPS_final (Begin) ************************************************/

				// Set the system timer resolution to 1 millisecond
				//timeBeginPeriod(1);
			WaitForSingleObject(mbtcps_startEvent, 5000);
			ResetEvent(mbtcps_startEvent);

			mbtcps_sharedData[MBTCPS_SHM_DIAG_MBTCPS_PROCESS_CONTROL_INDEX] = MBTCPS_PROCESS_CONTROL_START;
			startIndex = true;
			while (mbtcps_sharedData[MBTCPS_SHM_DIAG_MBTCPS_PROCESS_CONTROL_INDEX] != MBTCPS_PROCESS_CONTROL_TERMINATE) {
				switch (mbtcps_sharedData[MBTCPS_SHM_DIAG_MBTCPS_PROCESS_CONTROL_INDEX])
				{
				case MBTCPS_PROCESS_CONTROL_START:
				case MBTCPS_PROCESS_CONTROL_STOP:
					GetExitCodeProcess(pi1.hProcess, &exitCode);
					if (exitCode != STILL_ACTIVE) {
						LogsUpdate(source::MBTCPS, Event::CHILD_PROCESS, result::Terminated, getFormattedTimestamp(), { "message","Child process exited" });
						std::cout << "Child process exited with code: " << exitCode << "\n";
						mbtcps_processSignal(2);
						break;
					}
					Sleep(1000); // Poll every second
					break;
				case MBTCPS_PROCESS_CONTROL_RECONFIG:
					ResetEvent(mbtcps_startEvent);
					ResetEvent(mbtcps_endEvent);
					ResetEvent(mbtcps_ackEvent);
					WaitForSingleObject(pi1.hProcess, INFINITE);

					//CloseHandle(pi1.hProcess);
					//CloseHandle(pi1.hThread);
					ZeroMemory(&pi1, sizeof(PROCESS_INFORMATION));

					cmdLine1s = "IPC_Child_Modbus_Server.exe" + (string)" ";  // Pass parameters to the child process
					cmdLine1ws.assign(cmdLine1s.begin(), cmdLine1s.end());
					cmdLine1ws.append(MBTCPS_SHM_NAME_CONFIG); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(L"1"); // add shared memory operations name and events names config name with id to the arguments of the child
					cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(MBTCPS_SHM_NAME_DIAG); // add shared memory diagnostics name to the arguments of the child and default size is 100 KB

					mbtcps_sharedData[MBTCPS_SHM_DIAG_MBTCPS_PROCESS_CONTROL_INDEX] = MBTCPS_PROCESS_CONTROL_START;

					if (!CreateProcess(
						NULL,   // Name of the child process executable
						(LPWSTR)cmdLine1ws.c_str(),           // Command line
						NULL,           // Process handle not inheritable
						NULL,           // Thread handle not inheritable
						FALSE,          // Set handle inheritance to FALSE
						0,              // No creation flags
						NULL,           // Use parent's environment block
						parentDirectory,// Use parent's starting directory
						&si1,            // Pointer to STARTUPINFO structure
						&pi1)) {         // Pointer to PROCESS_INFORMATION structure
						LogsUpdate(source::MBTCPS, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Create Process failed" });
						std::cerr << "CreateProcess failed (" << GetLastError() << ")" << std::endl;
						UnmapViewOfFile(mbtcps_sharedData);
						CloseHandle(mbtcps_hMapFile);
						UnmapViewOfFile(mbtcps_sharedDataConfig);
						CloseHandle(mbtcps_hMapFileConfig);
						delete mbtcps_diagQueuep;
						return 1;
					}
					LogsUpdate(source::MBTCPS, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Running Child Process" });
					WaitForSingleObject(mbtcps_startEvent, 5000);
					ResetEvent(mbtcps_startEvent);
					break;

				default:
					std::cerr << "Unsupported Process control flag " << mbtcps_sharedData[MBTCPS_SHM_DIAG_MBTCPS_PROCESS_CONTROL_INDEX] << std::endl;
					break;
				}

			}
			// Restore the original system timer resolution
			//timeEndPeriod(1);
			SetEvent(mbtcps_ackEvent);
			ResetEvent(mbtcps_startEvent);
			ResetEvent(mbtcps_endEvent);
			ResetEvent(mbtcps_ackEvent);
			WaitForSingleObject(pi1.hProcess, INFINITE);
			//setDiagToJsonFileTillEnd();
			//t1.detach();

			// Clean up
			delete mbtcps_diagQueuep;
			CloseHandle(mbtcps_startEvent);
			CloseHandle(mbtcps_endEvent);
			CloseHandle(mbtcps_ackEvent);
			UnmapViewOfFile(mbtcps_sharedData);
			UnmapViewOfFile(mbtcps_sharedDataConfig);
			CloseHandle(mbtcps_hMapFile);
			CloseHandle(mbtcps_hMapFileConfig);
			CloseHandle(pi1.hProcess);
			CloseHandle(pi1.hThread);

			// Clean up allocated memory
			delete[] mbtcps_serverNames;
			delete[] mbtcps_serverIps;

			terminateIndex = true;
			LogsUpdate(source::MBTCPS, Event::CHILD_PROCESS, result::Terminated, getFormattedTimestamp(), { "message","Child process exited" });


		}
		break;
		default:
			break;
		}
		if (terminateIndex) {
			break;
		}
	}

	return 0;
}

int mbtcps_read_to_tag(byte mbtcps_sharedData[], string operation_key) {
	if (!mbtcps_umapServerOperation.count(operation_key)) {
		LogsUpdate(source::MBTCPS, Event::READ_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		cerr << "opearation key not exist !" << endl;
		return -1;
	}
	vector <string> correspondingDataMappingKeys;
	for (const auto& key_DataMapping : mbtcps_umap_datamapping) {
		if (key_DataMapping.second.operation_key == operation_key) {
			correspondingDataMappingKeys.push_back(key_DataMapping.first);
		}
	}
	S7_SetDIntAt(mbtcps_sharedData, MBTCPS_SHM_INDEX_START_INDEX, mbtcps_umapServerOperation[operation_key].start_address); // index
	S7_SetByteAt(mbtcps_sharedData, MBTCPS_SHM_DATA_TYPE_START_INDEX, mbtcps_umapServerOperation[operation_key].data_type); // data type
	S7_SetByteAt(mbtcps_sharedData, MBTCPS_SHM_RW_START_INDEX, READ); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(mbtcps_sharedData, MBTCPS_SHM_NO_OF_VALUES_START_INDEX, mbtcps_umapServerOperation[operation_key].no_of_addresses); // no of values
	S7_SetDIntAt(mbtcps_sharedData, MBTCPS_SHM_SERVER_ID_INDEX, mbtcps_umapServerOperation[operation_key].serverId); // no of values

	SetEvent(mbtcps_ackEvent);
	WaitForSingleObject(mbtcps_endEvent, INFINITE);
	ResetEvent(mbtcps_endEvent);

	if (correspondingDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingDataMappingKeys.size(); i++) {
			switch (mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].TagDataType)
			{
			case TagDataType::BYTE_TYPE:
				globalByteTags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetByteAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::SINT_TYPE:
				globalSIntTags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetSIntAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::BOOL_TYPE:
			{
				int byte_sub_offset = static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset);
				int bit_sub_offset = static_cast<int>(round((mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset - byte_sub_offset) * 10));
				globalBoolTags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = (S7_GetIntAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset)) >> bit_sub_offset) & 1;
			}
			break;
			case TagDataType::INT_TYPE:
				globalInt16Tags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetIntAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::INT32_TYPE:
				globalInt32Tags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetDIntAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::INT64_TYPE:
				globalInt64Tags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetLIntAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::FLOAT_TYPE:
				globalFloatTags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetRealAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::WORD_TYPE:
				globalWordTags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetUIntAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;

			case TagDataType::STRING_TYPE:
			{
				string Value_str;
				int string_length = S7_GetDIntAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				Value_str = "";
				for (int j = 0; j < string_length; j++) {
					Value_str += S7_GetByteAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset + 4 + j));
				}
				globalStringTags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = Value_str;
			}
			break;
			default:
				break;
			}
		}
	}
	mbtcps_umapServerOperation[operation_key].operation_execute_count += 1;
	mbtcps_SHM_updateOperationsExecuteCount(mbtcps_sharedData, operation_key, mbtcps_umapServerOperation[operation_key].operation_execute_count);
	LogsUpdate(source::MBTCPS, Event::READ_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Read Operation" });
	return 0;
}
int mbtcps_write_to_tag(byte mbtcps_sharedData[], string operation_key) {

	if (!mbtcps_umapServerOperation.count(operation_key)) {
		LogsUpdate(source::MBTCPS, Event::WRITE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		cerr << "opearation key not exist !" << endl;
		return -1;
	}

	vector<string> correspondingDataMappingKeys;
	for (const auto& key_operationDataMapping : mbtcps_umap_operation_datamapping_config_metadata) {
		if (key_operationDataMapping.second["operation_key"] == operation_key) {
			correspondingDataMappingKeys.push_back(key_operationDataMapping.first);
		}
	}

	S7_SetDIntAt(mbtcps_sharedData, MBTCPS_SHM_INDEX_START_INDEX, mbtcps_umapServerOperation[operation_key].start_address); // index
	S7_SetByteAt(mbtcps_sharedData, MBTCPS_SHM_DATA_TYPE_START_INDEX, mbtcps_umapServerOperation[operation_key].data_type); // data type
	S7_SetByteAt(mbtcps_sharedData, MBTCPS_SHM_RW_START_INDEX, WRITE); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(mbtcps_sharedData, MBTCPS_SHM_NO_OF_VALUES_START_INDEX, mbtcps_umapServerOperation[operation_key].no_of_addresses); // no of values
	S7_SetDIntAt(mbtcps_sharedData, MBTCPS_SHM_SERVER_ID_INDEX, mbtcps_umapServerOperation[operation_key].serverId); // no of values

	if (correspondingDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingDataMappingKeys.size(); i++) {
			switch (mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].TagDataType)
			{
			case TagDataType::BYTE_TYPE:
				S7_SetByteAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalByteTags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::SINT_TYPE:
				S7_SetSIntAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalSIntTags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::BOOL_TYPE:
			{
				int byte_sub_offset = static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset);
				int bit_sub_offset = static_cast<int>(round((mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset - byte_sub_offset) * 10));
				S7_SetBitAt(mbtcps_sharedData, byte_sub_offset, bit_sub_offset, globalBoolTags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
			}
			break;
			case TagDataType::INT_TYPE:
				S7_SetIntAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt16Tags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::WORD_TYPE:
				S7_SetUIntAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalWordTags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::INT32_TYPE:
				S7_SetDIntAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt32Tags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::INT64_TYPE:
				S7_SetLIntAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt64Tags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::FLOAT_TYPE:
				S7_SetRealAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalFloatTags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::STRING_TYPE:
			{
				int string_length = globalStringTags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key].length();
				S7_SetDIntAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset), string_length);
				for (int j = 0; j < string_length; j++) {
					S7_SetByteAt(mbtcps_sharedData, static_cast<int>(mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].offset + 4 + j), globalStringTags[mbtcps_umap_datamapping[correspondingDataMappingKeys[i]].tag_key][j]);
				}
			}
			break;
			default:
				break;
			}
		}
	}
	SetEvent(mbtcps_ackEvent);
	WaitForSingleObject(mbtcps_endEvent, INFINITE);
	ResetEvent(mbtcps_endEvent);

	mbtcps_umapServerOperation[operation_key].operation_execute_count += 1;
	mbtcps_SHM_updateOperationsExecuteCount(mbtcps_sharedData, operation_key, mbtcps_umapServerOperation[operation_key].operation_execute_count);
	LogsUpdate(source::MBTCPS, Event::WRITE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Write Operation" });
	return 0;
}
int mbtcps_operation_to_tag(byte mbtcps_sharedData[], string operation_key) {
	int result = 0;
	if (!mbtcps_umapServerOperation.count(operation_key)) {
		return -1;
		cerr << "opearation key not exist !" << endl;
	}
	if (mbtcps_umapServerOperation[operation_key].operation_type == READ) {
		result = mbtcps_read_to_tag(mbtcps_sharedData, operation_key);
	}
	else {
		result = mbtcps_write_to_tag(mbtcps_sharedData, operation_key);
	}

	return 0;
}

int mbtcps_apply_action() {
	int result = 0;
	if (mbtcps_socketOperation.load() == 0) { // if it's in no change state ===> begin
		result = mbtcps_metadata_maps_to_child();
		if (result == 0) {
			LogsUpdate(source::MBTCPS, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
			mbtcps_processSignal(MBTCPS_PROCESS_SIGNAL_BEGIN);
		}
	}
	else if (mbtcps_socketOperation.load() == 2) { // process is terminated
		LogsUpdate(source::MBTCPS, Event::APPLY_ACTION, result::FAILURE, getFormattedTimestamp(), { "message","Apply Action Fail - Prcess Terminated" });
		result = -1;
	}
	else {
		string child_status = mbtcps_get_child_process_status();
		if (child_status == "running") {
			result = mbtcps_metadata_maps_to_child();
			if (result == 0) {
				LogsUpdate(source::MBTCPS, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
				mbtcps_processSignal(MBTCPS_PROCESS_SIGNAL_RECONFIG);
			}
		}
		else if (child_status == "stopped") {
			LogsUpdate(source::MBTCPS, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
			mbtcps_processSignal(MBTCPS_PROCESS_SIGNAL_START);
		}
		else if (child_status == "terminated") {
			LogsUpdate(source::MBTCPS, Event::APPLY_ACTION, result::FAILURE, getFormattedTimestamp(), { "message","Apply Action Fail - Prcess Terminated" });
			result = -1;
		}
	}
	return result;
}

int mbtcps_umap_operation_data_mapping_config_add(const json& data)
{
	LogsUpdate(source::MBTCPS, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding operation data mapping" });

	json j = data;
	j["sync"] = 0;
	mbtcps_umap_operation_datamapping_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int mbtcps_umap_operation_data_mapping_config_delete(const json& data)
{
	LogsUpdate(source::MBTCPS, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete operation data mapping" });

	json j = data;
	mbtcps_umap_operation_datamapping_config_metadata.erase(j["id"].get<string>());
	return 0;
}
json mbtcps_umap_operation_data_mapping_config_get(const json& data)
{
	LogsUpdate(source::MBTCPS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting operation data mapping" });

	json j = data;
	json config(json::value_t::object);
	config = mbtcps_umap_operation_datamapping_config_metadata[j["id"].get<string>()];
	return config;
}
json mbtcps_umap_operation_data_mapping_config_get_all()
{
	LogsUpdate(source::MBTCPS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all operation data mapping" });

	json configs(json::value_t::array);
	for (const auto& key_operationDataMapping : mbtcps_umap_operation_datamapping_config_metadata) {
		configs.push_back(key_operationDataMapping.second);
	}
	//if (mbtcps_umap_operation_datamapping_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int mbtcps_umap_operation_data_mapping_config_delete_all()
{
	LogsUpdate(source::MBTCPS, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all operation data mapping" });
	mbtcps_umap_operation_datamapping_config_metadata.clear();
	return 0;
}

int mbtcps_umap_operation_config_add(const json& data)
{
	LogsUpdate(source::MBTCPS, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding operation" });

	json j = data;
	j["sync"] = 0;
	mbtcps_umap_operation_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int mbtcps_umap_operation_config_delete(const json& data)
{
	LogsUpdate(source::MBTCPS, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete operation" });

	json j = data;
	mbtcps_umap_operation_config_metadata.erase(j["id"].get<string>());
	vector<string> correspondingOpsDataMappingKeys;
	for (const auto& key_operationDataMapping : mbtcps_umap_operation_datamapping_config_metadata) {
		if (key_operationDataMapping.second["operation_key"] == j["id"].get<string>()) {
			correspondingOpsDataMappingKeys.push_back(key_operationDataMapping.first);
		}
	}
	if (correspondingOpsDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingOpsDataMappingKeys.size(); i++) {
			json temp;
			temp["id"] = correspondingOpsDataMappingKeys[i];
			mbtcps_umap_operation_data_mapping_config_delete(temp);
		}
	}
	return 0;
}
json mbtcps_umap_operation_config_get(const json& data)
{
	LogsUpdate(source::MBTCPS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting operation" });

	json j = data;
	json config(json::value_t::object);
	config = mbtcps_umap_operation_config_metadata[j["id"].get<string>()];
	return config;
}
json mbtcps_umap_operation_config_get_all()
{
	LogsUpdate(source::MBTCPS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all operations" });

	json configs(json::value_t::array);
	for (const auto& key_operation : mbtcps_umap_operation_config_metadata) {
		configs.push_back(key_operation.second);
	}
	//if (mbtcps_umap_operation_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int mbtcps_umap_operation_config_delete_all()
{
	LogsUpdate(source::MBTCPS, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all operations" });

	int result = 0;
	mbtcps_umap_operation_config_metadata.clear();
	result |= mbtcps_umap_operation_data_mapping_config_delete_all();
	return result;
}

int mbtcps_umap_server_config_add(const json& data)
{
	LogsUpdate(source::MBTCPS, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding server" });

	json j = data;
	j["sync"] = 0;
	mbtcps_umap_server_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int mbtcps_umap_server_config_delete(const json& data)
{
	LogsUpdate(source::MBTCPS, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete server" });

	json j = data;
	mbtcps_umap_server_config_metadata.erase(j["id"].get<string>());
	vector<string> correspondingOperationsKeys;
	for (const auto& key_operation : mbtcps_umap_operation_config_metadata) {
		if (key_operation.second["server_key"] == j["id"].get<string>()) {
			correspondingOperationsKeys.push_back(key_operation.first);
		}
	}
	if (correspondingOperationsKeys.size() > 0) {
		for (int i = 0; i < correspondingOperationsKeys.size(); i++) {
			json temp;
			temp["id"] = correspondingOperationsKeys[i];
			mbtcps_umap_operation_config_delete(temp);
		}
	}
	return 0;
}
json mbtcps_umap_server_config_get(const json& data)
{
	LogsUpdate(source::MBTCPS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting server" });
	json j = data;
	json config(json::value_t::object);
	config = mbtcps_umap_server_config_metadata[j["id"].get<string>()];
	return config;
}
json mbtcps_umap_server_config_get_all()
{
	LogsUpdate(source::MBTCPS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all servers" });
	json configs(json::value_t::array);
	for (const auto& key_server : mbtcps_umap_server_config_metadata) {
		configs.push_back(key_server.second);
	}
	//if (mbtcps_umap_server_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int mbtcps_umap_server_config_delete_all()
{
	LogsUpdate(source::MBTCPS, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all servers" });

	int result = 0;
	mbtcps_umap_server_config_metadata.clear();
	result |= mbtcps_umap_operation_config_delete_all();
	return result;
}
json mbtcps_umaps_configs_get_all_metadata()
{
	json configs(json::value_t::object);
	configs["servers"] = mbtcps_umap_server_config_get_all();
	configs["operations"] = mbtcps_umap_operation_config_get_all();
	configs["operations_data_mapping"] = mbtcps_umap_operation_data_mapping_config_get_all();
	LogsUpdate(source::MBTCPS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all metadata" });
	return configs;
}
json mbtcps_umaps_configs_get_all()
{
	json configs(json::value_t::object);
	configs = industrial_comm_config["industrial_communications"]["MBTCPS"];
	LogsUpdate(source::MBTCPS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all data" });
	return configs;
}

json mbtcps_getDiagTillEnd() {
	int result = 0;
	json jsonData;
	json fullJsonData;
	while (true) {
		result = mbtcps_diagQueuep->pop(jsonData);
		// Step 4: Parse the JSON string back to JSON object
		if (result != 0) {
			break;
		}

		// Append new log entry
		fullJsonData.push_back(jsonData);
	}
	LogsUpdate(source::MBTCPS, Event::DIAGNOSTICS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Diagnostics" });
	return fullJsonData;

}

int mbtcps_save_all_configs(const json& data) {
	json j = data;
	string path = j["path"].get<string>();

	std::ifstream logFileRead(path);
	if (logFileRead.good()) {
		industrial_comm_config.clear();
		logFileRead >> industrial_comm_config;
		logFileRead.close();
	}

	industrial_comm_config["industrial_communications"]["MBTCPS"]["servers"] = mbtcps_umap_server_config_metadata;
	industrial_comm_config["industrial_communications"]["MBTCPS"]["operations"] = mbtcps_umap_operation_config_metadata;
	industrial_comm_config["industrial_communications"]["MBTCPS"]["operations_data_mapping"] = mbtcps_umap_operation_datamapping_config_metadata;
	// Write updated log data back to file
	std::ofstream logFile(path);
	if (logFile.is_open()) {
		logFile << industrial_comm_config.dump(4); // Indent with 4 spaces for readability
		logFile.close();
	}
	else {
		LogsUpdate(source::MBTCPS, Event::CONFIG_SAVE, result::FAILURE, getFormattedTimestamp(), { "message","save all configs fail - Unable to open log file from parent" });
		std::cerr << "Unable to open log file from parent." << std::endl;
		return -1;
	}
	LogsUpdate(source::MBTCPS, Event::CONFIG_SAVE, result::SUCCESS, getFormattedTimestamp(), { "message","save all configs" });
	return 0;
}

int mbtcps_stop_process()
{
	try
	{
		mbtcps_processSignal(MBTCPS_PROCESS_SIGNAL_STOP);
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return -1;
	}
	return 0;
}

string mbtcps_umap_operation_read_value(const json& data) {
	json j = data;
	string operationKey = j["id"];
	if (!mbtcps_umapServerOperation.count(operationKey)) {
		LogsUpdate(source::MBTCPS, Event::READ_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		return "";
	}
	typedef union {
		uint16_t uint16_val;
		uint8_t uint8_val;
	} multi_t;

	multi_t Value[100] = { 0 };

	//read
	S7_SetDIntAt(mbtcps_sharedData, MBTCPS_SHM_INDEX_START_INDEX, mbtcps_umapServerOperation[operationKey].start_address); // index
	S7_SetByteAt(mbtcps_sharedData, MBTCPS_SHM_DATA_TYPE_START_INDEX, mbtcps_umapServerOperation[operationKey].data_type); // data type
	S7_SetByteAt(mbtcps_sharedData, MBTCPS_SHM_RW_START_INDEX, READ); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(mbtcps_sharedData, MBTCPS_SHM_NO_OF_VALUES_START_INDEX, mbtcps_umapServerOperation[operationKey].no_of_addresses); // no of values
	S7_SetDIntAt(mbtcps_sharedData, MBTCPS_SHM_SERVER_ID_INDEX, mbtcps_umapServerOperation[operationKey].serverId); // no of values
	string singleValue;
	for (int i = 0; i < mbtcps_umapServerOperation[operationKey].no_of_addresses; i++)
	{
		SetEvent(mbtcps_ackEvent);
		WaitForSingleObject(mbtcps_endEvent, 5000);
		ResetEvent(mbtcps_endEvent);

		switch (mbtcps_umapServerOperation[operationKey].data_type)
		{
		case MBTCPS_DATA_TYPE_BITS:
		case MBTCPS_DATA_TYPE_INPUT_BITS:
			Value[i].uint8_val = S7_GetByteAt(mbtcps_sharedData, MBTCPS_SHM_VALUE_START_INDEX + i);
			singleValue = to_string(Value[i].uint8_val);
			break;
		case MBTCPS_DATA_TYPE_REGISTERS:
		case MBTCPS_DATA_TYPE_INPUT_REGISTERS:
			Value[i].uint16_val = S7_GetUIntAt(mbtcps_sharedData, MBTCPS_SHM_VALUE_START_INDEX + (i * 2));
			singleValue = to_string(Value[i].uint16_val);
			break;
		default:
			break;
		}
	}
	mbtcps_umapServerOperation[operationKey].operation_execute_count += 1;
	mbtcps_SHM_updateOperationsExecuteCount(mbtcps_sharedData, operationKey, mbtcps_umapServerOperation[operationKey].operation_execute_count);

	LogsUpdate(source::MBTCPS, Event::READ_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Read Operation" });
	return singleValue;
}
int mbtcps_umap_operation_write_value(const json& data) {
	json j = data;
	string operationKey = j["id"];
	if (!mbtcps_umapServerOperation.count(operationKey)) {
		LogsUpdate(source::MBTCPS, Event::WRITE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		return -1;
	}
	typedef union {
		uint16_t uint16_val;
		uint8_t uint8_val;
	} multi_t;

	multi_t Value[100] = { 0 };


	S7_SetDIntAt(mbtcps_sharedData, MBTCPS_SHM_INDEX_START_INDEX, mbtcps_umapServerOperation[operationKey].start_address); // index
	S7_SetByteAt(mbtcps_sharedData, MBTCPS_SHM_DATA_TYPE_START_INDEX, mbtcps_umapServerOperation[operationKey].data_type); // data type
	S7_SetByteAt(mbtcps_sharedData, MBTCPS_SHM_RW_START_INDEX, WRITE); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(mbtcps_sharedData, MBTCPS_SHM_NO_OF_VALUES_START_INDEX, mbtcps_umapServerOperation[operationKey].no_of_addresses); // no of values
	S7_SetDIntAt(mbtcps_sharedData, MBTCPS_SHM_SERVER_ID_INDEX, mbtcps_umapServerOperation[operationKey].serverId); // no of values
	for (int i = 0; i < mbtcps_umapServerOperation[operationKey].no_of_addresses; i++)
	{
		switch (mbtcps_umapServerOperation[operationKey].data_type)
		{
		case MBTCPS_DATA_TYPE_BITS:
		case MBTCPS_DATA_TYPE_INPUT_BITS:
			Value[i].uint8_val = j["value"];
			S7_SetByteAt(mbtcps_sharedData, MBTCPS_SHM_VALUE_START_INDEX + i, Value[i].uint8_val);
			break;
		case MBTCPS_DATA_TYPE_REGISTERS:
		case MBTCPS_DATA_TYPE_INPUT_REGISTERS:
			Value[i].uint16_val = j["value"];
			S7_SetUIntAt(mbtcps_sharedData, MBTCPS_SHM_VALUE_START_INDEX + (i * 2), Value[i].uint16_val);
			break;
		default:
			break;
		}
	}
	SetEvent(mbtcps_ackEvent);
	WaitForSingleObject(mbtcps_endEvent, 5000);
	ResetEvent(mbtcps_endEvent);
	mbtcps_umapServerOperation[operationKey].operation_execute_count += 1;
	mbtcps_SHM_updateOperationsExecuteCount(mbtcps_sharedData, operationKey, mbtcps_umapServerOperation[operationKey].operation_execute_count);
	LogsUpdate(source::MBTCPS, Event::WRITE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Write Operation" });

	return 0;

}
json mbtcps_diagnostics_get_all()
{
	json configs(json::value_t::array);
	configs = mbtcps_getDiagTillEnd();
	return configs;
}

json mbtcps_get_operations_execute_count()
{
	json statuses(json::value_t::object);
	json parsedJson;
	if (S7_GetDIntAt(mbtcps_sharedData, MBTCPS_SHM_DIAG_OP_EXECUTE_COUNT_SIZE) != 0) {
		std::string jsonString(((char*)mbtcps_sharedData) + MBTCPS_SHM_DIAG_OP_EXECUTE_COUNT, S7_GetDIntAt(mbtcps_sharedData, MBTCPS_SHM_DIAG_OP_EXECUTE_COUNT_SIZE));
		try {
			parsedJson = json::parse(jsonString);
			if (parsedJson.contains("statuses")) {
				statuses = parsedJson["statuses"];
			}
		}
		catch (const json::parse_error& e) {
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	return statuses;
}
json mbtcps_get_servers_connection_status()
{
	json statuses(json::value_t::object);
	json parsedJson;
	if (S7_GetDIntAt(mbtcps_sharedData, MBTCPS_SHM_DIAG_CONN_STATUS_SIZE) != 0) {
		std::string jsonString(((char*)mbtcps_sharedData) + MBTCPS_SHM_DIAG_CONN_STATUS, S7_GetDIntAt(mbtcps_sharedData, MBTCPS_SHM_DIAG_CONN_STATUS_SIZE));
		try {
			parsedJson = json::parse(jsonString);
			if (parsedJson.contains("statuses")) {
				statuses = parsedJson["statuses"];
			}
		}
		catch (const json::parse_error& e) {
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	return statuses;
}
json mbtcps_get_servers_connection_status_full()
{
	json statuses;
	json key_connection = mbtcps_get_servers_connection_status();
	for (auto& el : key_connection.items())
	{
		json status;
		status["key"] = el.key();
		status["connection"] = el.value();
		status["mandatory"] = INT(mbtcps_umapServerConfig[el.key()].mandatory);
		statuses[el.key()] = status;
	}
	return statuses;
}


/***************************************** OPCUA Server *****************************************/

int opcuas_SHM_updateOperationsExecuteCount(byte sharedData[], string key, int executionCount) {
	json operationsExecuteCountJsonFull;
	if (S7_GetDIntAt(sharedData, OPCUAS_SHM_DIAG_OP_EXECUTE_COUNT_SIZE) == 0) {
		string statusJsonString = R"( {"type": "operationsExecuteCount", "statuses": {}} )";
		try {
			operationsExecuteCountJsonFull = json::parse(statusJsonString);
		}
		catch (const json::parse_error& e) {
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	else {
		std::string jsonStringFull(((char*)sharedData) + OPCUAS_SHM_DIAG_OP_EXECUTE_COUNT, S7_GetDIntAt(sharedData, OPCUAS_SHM_DIAG_OP_EXECUTE_COUNT_SIZE));
		try {
			operationsExecuteCountJsonFull = json::parse(jsonStringFull);
		}
		catch (const json::parse_error& e) {
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}

	json statusJson;

	statusJson[key] = executionCount;
	operationsExecuteCountJsonFull["statuses"].update(statusJson, true);
	int size = storeJsonInSharedMemory(sharedData, OPCUAS_SHM_DIAG_OP_EXECUTE_COUNT, operationsExecuteCountJsonFull, OPCUAS_SHM_DIAG_OP_EXECUTE_COUNT_MAX_SIZE);
	if (size) {
		S7_SetDIntAt(sharedData, OPCUAS_SHM_DIAG_OP_EXECUTE_COUNT_SIZE, size);
	}
	return size;
}

float opcuas_calculate_operation_mapping_memory_offset(int index, int byte_offset, int bit_offset, int operation_tag_length) {
	int sub_offset = 0;
	sub_offset = OPCUAS_SHM_VALUE_START_INDEX + (index * operation_tag_length) + byte_offset;
	return sub_offset + bit_offset / 10.0f;
}
int opcuas_init_sharedMemory_Events() {
	LogsUpdate(source::OPCUAS, Event::SHM_INITIALIZATION, result::Start, getFormattedTimestamp(), { "message","Init Shared Memory and Events" });

	// Create a memory-mapped file
	opcuas_hMapFile = CreateFileMapping(
		INVALID_HANDLE_VALUE,   // Use paging file
		NULL,                   // Default security
		PAGE_READWRITE,         // Read/write access
		0,                      // Maximum object size (high-order DWORD)
		OPCUAS_SHM_SIZE,               // Maximum object size (low-order DWORD)
		OPCUAS_SHM_NAME);              // Name of mapping object

	if (opcuas_hMapFile == NULL) {
		LogsUpdate(source::OPCUAS, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create file mapping object" });
		std::cerr << "Could not create file mapping object (" << GetLastError() << ")" << std::endl;
		return 1;
	}


	// Map the file to the address space
	opcuas_sharedData = (byte*)MapViewOfFile(
		opcuas_hMapFile,               // Handle to map object
		FILE_MAP_ALL_ACCESS,    // Read/write permission
		0,
		0,
		OPCUAS_SHM_SIZE);

	if (opcuas_sharedData == NULL) {
		LogsUpdate(source::OPCUAS, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not map view of file" });
		std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
		CloseHandle(opcuas_hMapFile);
		return 1;
	}

	//////////////////////////////////////////////// Shared Memory for Config ////////////////////////////////////////////////
	// Create a memory-mapped file
	opcuas_hMapFileConfig = CreateFileMapping(
		INVALID_HANDLE_VALUE,   // Use paging file
		NULL,                   // Default security
		PAGE_READWRITE,         // Read/write access
		0,                      // Maximum object size (high-order DWORD)
		OPCUAS_SHM_SIZE_CONFIG,               // Maximum object size (low-order DWORD)
		OPCUAS_SHM_NAME_CONFIG);              // Name of mapping object

	if (opcuas_hMapFileConfig == NULL) {
		LogsUpdate(source::OPCUAS, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create file mapping object" });
		std::cerr << "Could not create file mapping object (" << GetLastError() << ")" << std::endl;
		return 1;
	}

	opcuas_sharedDataConfig = (byte*)MapViewOfFile(
		opcuas_hMapFileConfig,               // Handle to map object
		FILE_MAP_ALL_ACCESS,    // Read/write permission
		0,
		0,
		OPCUAS_SHM_SIZE_CONFIG);

	if (opcuas_sharedDataConfig == NULL) {
		LogsUpdate(source::OPCUAS, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not map view of file" });
		std::cerr << "Could not map view of file (" << GetLastError() << ")" << std::endl;
		CloseHandle(opcuas_hMapFileConfig);
		CloseHandle(opcuas_hMapFile);
		return 1;
	}
	//////////////////////////////////////////////// Shared Memory for Diagnostics ////////////////////////////////////////////////
	opcuas_diagQueuep = new opcuas_SharedMemoryQueue(OPCUAS_SHM_NAME_DIAG, 1);

	//////////////////////////////////////////////// Events ////////////////////////////////////////////////
	// Create event objects for synchronization
	opcuas_startEvent = CreateEvent(NULL, TRUE, FALSE, OPCUAS_EVENT_START);
	if (opcuas_startEvent == NULL) {
		LogsUpdate(source::OPCUAS, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - START" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		UnmapViewOfFile(opcuas_sharedData);
		CloseHandle(opcuas_hMapFile);
		UnmapViewOfFile(opcuas_sharedDataConfig);
		CloseHandle(opcuas_hMapFileConfig);
		delete opcuas_diagQueuep;
		return 1;
	}
	opcuas_endEvent = CreateEvent(NULL, TRUE, FALSE, OPCUAS_EVENT_END);
	if (opcuas_endEvent == NULL) {
		LogsUpdate(source::OPCUAS, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - END" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		CloseHandle(opcuas_startEvent);
		UnmapViewOfFile(opcuas_sharedData);
		CloseHandle(opcuas_hMapFile);
		UnmapViewOfFile(opcuas_sharedDataConfig);
		CloseHandle(opcuas_hMapFileConfig);
		delete opcuas_diagQueuep;
		return 1;
	}
	opcuas_ackEvent = CreateEvent(NULL, TRUE, FALSE, OPCUAS_EVENT_ACK);
	if (opcuas_ackEvent == NULL) {
		LogsUpdate(source::OPCUAS, Event::SHM_INITIALIZATION, result::FAILURE, getFormattedTimestamp(), { "message","Could not create event object - ACK" });
		std::cerr << "Could not create event object (" << GetLastError() << ")" << std::endl;
		CloseHandle(opcuas_startEvent);
		CloseHandle(opcuas_endEvent);
		UnmapViewOfFile(opcuas_sharedData);
		CloseHandle(opcuas_hMapFile);
		UnmapViewOfFile(opcuas_sharedDataConfig);
		CloseHandle(opcuas_hMapFileConfig);
		delete opcuas_diagQueuep;
		return 1;
	}
	Sleep(100);
	LogsUpdate(source::OPCUAS, Event::SHM_INITIALIZATION, result::SUCCESS, getFormattedTimestamp(), { "message","Init Shared Memory and Events" });

}
int opcuas_load_all_configs(const json& data) {
	json j = data;
	string path = j["path"].get<string>();


	std::ifstream logFileRead(path);
	if (logFileRead.good()) {
		industrial_comm_config.clear();
		logFileRead >> industrial_comm_config;
		logFileRead.close();
	}
	else {
		LogsUpdate(source::OPCUAS, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - Unable to open log file from parent" });
		std::cerr << "Unable to open log file from parent." << std::endl;
		return -1;
	}

	//check existance of all keys
	if (!industrial_comm_config.contains("industrial_communications")) {
		LogsUpdate(source::OPCUAS, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain industrial_communications key" });
		std::cerr << "file doesn't contain industrial_communications key" << std::endl;
		return -1;
	}
	if (!industrial_comm_config["industrial_communications"].contains("OPCUAS")) {
		LogsUpdate(source::OPCUAS, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain OPCUAS key indside the industrial_communications key" });
		std::cerr << "file doesn't contain OPCUAS key indside the industrial_communications key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["OPCUAS"].contains("servers")) {
		LogsUpdate(source::OPCUAS, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain OPCUAS-servers key" });
		std::cerr << "file doesn't contain OPCUAS-servers key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["OPCUAS"].contains("nodes")) {
		LogsUpdate(source::OPCUAS, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain OPCUAS-nodes key" });
		std::cerr << "file doesn't contain OPCUAS-nodes key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["OPCUAS"].contains("operations")) {
		LogsUpdate(source::OPCUAS, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain OPCUAS-operations key" });
		std::cerr << "file doesn't contain OPCUAS-operations key" << std::endl;
		return -1;
	}
	else if (!industrial_comm_config["industrial_communications"]["OPCUAS"].contains("operations_data_mapping")) {
		LogsUpdate(source::OPCUAS, Event::CONFIG_LOAD, result::FAILURE, getFormattedTimestamp(), { "message","load all configs fail - file doesn't contain OPCUAS-operations_data_mapping key" });
		std::cerr << "file doesn't contain OPCUAS-operations_data_mapping key" << std::endl;
		return -1;
	}

	//clear the old meta data
	opcuas_umap_server_config_metadata.clear();
	opcuas_umap_node_config_metadata.clear();
	opcuas_umap_operation_config_metadata.clear();
	opcuas_umap_operation_datamapping_config_metadata.clear();
	//load meta data
	opcuas_umap_server_config_metadata = industrial_comm_config["industrial_communications"]["OPCUAS"]["servers"];
	opcuas_umap_node_config_metadata = industrial_comm_config["industrial_communications"]["OPCUAS"]["nodes"];
	opcuas_umap_operation_config_metadata = industrial_comm_config["industrial_communications"]["OPCUAS"]["operations"];
	opcuas_umap_operation_datamapping_config_metadata = industrial_comm_config["industrial_communications"]["OPCUAS"]["operations_data_mapping"];
	LogsUpdate(source::OPCUAS, Event::CONFIG_LOAD, result::SUCCESS, getFormattedTimestamp(), { "message","load all configs" });
	return 0;
}
string opcuas_get_child_process_status()
{
	string status = "";

	if (opcuas_socketOperation.load() == 0) { // if it's in no change state ===> begin
		status = "not begin";
	}
	else { // process is terminated
		try
		{
			switch (opcuas_sharedData[OPCUAS_SHM_DIAG_OPCUAS_PROCESS_CONTROL_INDEX]) {
			case OPCUAS_PROCESS_CONTROL_START:
				status = "running";
				break;
			case OPCUAS_PROCESS_CONTROL_STOP:
				status = "stopped";
				break;
			case OPCUAS_PROCESS_CONTROL_TERMINATE:
				status = "terminated";
				break;
			case OPCUAS_PROCESS_CONTROL_RECONFIG:
				status = "reconfiguring";
				break;
			default:
				break;
			}
		}
		catch (const std::exception& e)
		{
			LogsUpdate(source::OPCUAS, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Getting Child Process Status Fail" });
			std::cerr << "Error: " << e.what() << std::endl;
		}
	}

	LogsUpdate(source::OPCUAS, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Child Process Status" });
	return status;
}
int opcuas_datamapping_metadata_to_config_umap(const json& data) {
	json j = data;
	opcuas_umap_datamapping[j["id"]].id = j["id"];
	opcuas_umap_datamapping[j["id"]].operation_key = j["operation_key"];
	opcuas_umap_datamapping[j["id"]].index = j["index"];
	opcuas_umap_datamapping[j["id"]].byte_offset = j["byte_offset"];
	opcuas_umap_datamapping[j["id"]].bit_offset = j["bit_offset"];
	opcuas_umap_datamapping[j["id"]].tag_key = j["tag_key"];
	opcuas_umap_datamapping[j["id"]].TagDataType = getDataTypeForKey(j["tag_key"]);
	int operation_tag_length = data_length_from_data_type(opcuas_umap_datamapping[j["id"]].TagDataType);
	opcuas_umap_datamapping[j["id"]].offset = opcuas_calculate_operation_mapping_memory_offset(j["index"], j["byte_offset"], j["bit_offset"], operation_tag_length);
	return 0;
}
void opcuas_IndexCalaculation(json& nodes, json& operations) {

	json tempOperations = operations; // Ensure deep copy
	int nodeIdIndex = 0;
	json tempNodes = nodes; // Ensure deep copy
	for (json::iterator it = tempNodes.begin(); it != tempNodes.end(); ++it) {
		nodes[it.key()]["ref"] = nodeIdIndex++;
	}
	tempNodes = nodes;
	for (json::iterator it = tempOperations.begin(); it != tempOperations.end(); ++it) {
		string nodeKey = (*it)["node_key"];
		for (json::iterator it2 = tempNodes.begin(); it2 != tempNodes.end(); ++it2) {
			if (nodeKey == it2.key()) {
				operations[it.key()]["nodeId"] = (*it2)["ref"];
				break;
			}
		}
	}

}

void opcuas_myDataIndexCalaculation(json& nodes) {
	int myDataIndex_byte = 0;
	int myDataIndex_int = 0;
	int myDataIndex_dint = 0;
	int myDataIndex_longlong = 0;
	int myDataIndex_float = 0;
	int myDataIndex_bool = 0;
	int myDataIndex_string = 0;
	json tempNodes = nodes; // Ensure deep copy

	for (json::iterator it = tempNodes.begin(); it != tempNodes.end(); ++it) {
		if (it->contains("data_type")) {
			int data_size = (*it)["data_type"];
			if ((*it)["node_id"]["typeString"]["enable"]) {
				opcuas_umapNodeConfig[it.key()].node_id.no_of_addresses = 1;
			}
			else {
				opcuas_umapNodeConfig[it.key()].node_id.no_of_addresses = (*it)["node_id"]["no_of_addresses"];
			}
			switch (data_size) {
			case OPCUAS_PLC_DATA_TYPE_BIT:
				if (nodes.contains(it.key())) {
					nodes[it.key()]["myData_index"] = myDataIndex_bool;
					myDataIndex_bool = myDataIndex_bool + opcuas_umapNodeConfig[it.key()].node_id.no_of_addresses;
				}
				break;
			case OPCUAS_PLC_DATA_TYPE_BYTE:
				if (nodes.contains(it.key())) {
					nodes[it.key()]["myData_index"] = myDataIndex_byte;
					myDataIndex_byte = myDataIndex_byte + opcuas_umapNodeConfig[it.key()].node_id.no_of_addresses;
				}
				break;
			case OPCUAS_PLC_DATA_TYPE_INT:
				if (nodes.contains(it.key())) {
					nodes[it.key()]["myData_index"] = myDataIndex_int;
					myDataIndex_int = myDataIndex_int + opcuas_umapNodeConfig[it.key()].node_id.no_of_addresses;
				}
				break;
			case OPCUAS_PLC_DATA_TYPE_DINT:
				if (nodes.contains(it.key())) {
					nodes[it.key()]["myData_index"] = myDataIndex_dint;
					myDataIndex_dint = myDataIndex_dint + opcuas_umapNodeConfig[it.key()].node_id.no_of_addresses;
				}
				break;
			case OPCUAS_PLC_DATA_TYPE_STRING:
				if (nodes.contains(it.key())) {
					nodes[it.key()]["myData_index"] = myDataIndex_string;
					myDataIndex_string = myDataIndex_string + opcuas_umapNodeConfig[it.key()].node_id.no_of_addresses;
				}
				break;
			case OPCUAS_PLC_DATA_TYPE_REAL:
				if (nodes.contains(it.key())) {
					nodes[it.key()]["myData_index"] = myDataIndex_float;
					myDataIndex_float = myDataIndex_float + opcuas_umapNodeConfig[it.key()].node_id.no_of_addresses;
				}
				break;
			case OPCUAS_PLC_DATA_TYPE_LONGLONG:
				if (nodes.contains(it.key())) {
					nodes[it.key()]["myData_index"] = myDataIndex_longlong;
					myDataIndex_longlong = myDataIndex_longlong + opcuas_umapNodeConfig[it.key()].node_id.no_of_addresses;
				}
				break;
			default:
				break;
			}
		}
	}
}


void opcuas_setDataToSharedMemory_fromJson(byte* sharedDataConfig, json& myJsonServers, json& myJsonNodes) {
	json fullConfig;
	fullConfig["servers"] = myJsonServers;
	fullConfig["nodes"] = myJsonNodes;

	std::string jsonString = fullConfig.dump(); // Convert to string
	cout << jsonString << endl;
	if (jsonString.size() > OPCUAS_SHM_SIZE_CONFIG) {
		LogsUpdate(source::OPCUAS, Event::SHM_STORE, result::FAILURE, getFormattedTimestamp(), { "message","JSON file too large for shared memory" });
		std::cerr << "JSON file too large for shared memory" << std::endl;
		return;
	}
	memcpy(sharedDataConfig, jsonString.c_str(), jsonString.size() + 1); // +1 for null terminator
	LogsUpdate(source::OPCUAS, Event::SHM_STORE, result::SUCCESS, getFormattedTimestamp(), { "message","Setting Data To Shared Memory from Json" });

}

int opcuas_metadata_maps_to_child() {
	if (opcuas_umap_server_config_metadata.size() == 0 || opcuas_umap_operation_config_metadata.size() == 0) {
		LogsUpdate(source::OPCUAS, Event::SHM_STORE, result::FAILURE, getFormattedTimestamp(), { "message","metadata maps to child fail - metadata size is empty" });
		return -1;
	}
	json serversJson, nodesJson, operationsJson;
	vector<string> serverKeys, nodeKeys, operationKeys, OperationDataMappingKeys;
	for (const auto& key_server : opcuas_umap_server_config_metadata) {
		serversJson[key_server.first]["id"] = key_server.second["id"];
		serversJson[key_server.first]["server_name"] = key_server.second["server_name"];
		serversJson[key_server.first]["port"] = key_server.second["port"];
		serversJson[key_server.first]["custom_nameSpaces"] = key_server.second["custom_nameSpaces"];
		serversJson[key_server.first]["mandatory"] = key_server.second["mandatory"];
		serverKeys.push_back(key_server.first);
	}

	for (const auto& key_node : opcuas_umap_node_config_metadata) {
		nodesJson[key_node.first]["id"] = key_node.second["id"];
		nodesJson[key_node.first]["server_key"] = key_node.second["server_key"];
		nodesJson[key_node.first]["display_name"] = key_node.second["display_name"];
		nodesJson[key_node.first]["name_space"]["typeNum"] = key_node.second["nameSpace_typeNum"];
		nodesJson[key_node.first]["name_space"]["typeString"]["enable"] = key_node.second["nameSpace_typeString_enable"];
		nodesJson[key_node.first]["name_space"]["typeString"]["value"] = key_node.second["nameSpace_typeString_value"];
		nodesJson[key_node.first]["node_id"]["typeNum"] = key_node.second["nodeId_typeNum"];
		nodesJson[key_node.first]["node_id"]["no_of_addresses"] = key_node.second["nodeId_noOfAddresses"];
		nodesJson[key_node.first]["node_id"]["typeString"]["enable"] = key_node.second["nodeId_typeString_enable"];
		nodesJson[key_node.first]["node_id"]["typeString"]["value"] = key_node.second["nodeId_typeString_value"];
		nodesJson[key_node.first]["data_type"] = key_node.second["data_type"];
		nodesJson[key_node.first]["access_level_mask"] = key_node.second["access_level_mask"];
		nodeKeys.push_back(key_node.first);
	}

	for (const auto& key_operation : opcuas_umap_operation_config_metadata) {
		operationsJson[key_operation.first]["id"] = key_operation.second["id"];
		operationsJson[key_operation.first]["node_key"] = key_operation.second["node_key"];
		operationsJson[key_operation.first]["no_of_addresses"] = key_operation.second["no_of_addresses"];
		operationsJson[key_operation.first]["operation_type"] = key_operation.second["operation_type"];
		operationKeys.push_back(key_operation.first);
	}


	opcuas_IndexCalaculation(nodesJson, operationsJson);
	opcuas_myDataIndexCalaculation(nodesJson);

	// Initialize server configurations
	for (json::iterator it = serversJson.begin(); it != serversJson.end(); ++it) {
		opcuas_umapServerConfig[it.key()].server_name = (*it)["server_name"];
		opcuas_umapServerConfig[it.key()].port = (*it)["port"];
        int no_of_custom_nameSpaces = ((*it)["custom_nameSpaces"]).size();
        vector<string> custom_nameSpaces;
        for (int i = 0; i < no_of_custom_nameSpaces; i++) {
            custom_nameSpaces.push_back((*it)["custom_nameSpaces"][i]);
        }
		opcuas_umapServerConfig[it.key()].no_of_custom_nameSpaces = no_of_custom_nameSpaces;
		opcuas_umapServerConfig[it.key()].custom_nameSpaces = custom_nameSpaces;
		opcuas_umapServerConfig[it.key()].mandatory = (*it)["mandatory"];
	}

	for (json::iterator it = nodesJson.begin(); it != nodesJson.end(); ++it) {
		if ((*it)["node_id"]["typeString"]["enable"]) {
			opcuas_umapNodeConfig[it.key()].node_id.no_of_addresses = 1;
		}

		opcuas_umapNodeConfig[it.key()].server_key = (*it)["server_key"];
		opcuas_umapNodeConfig[it.key()].ref = (*it)["ref"];
		opcuas_umapNodeConfig[it.key()].display_name = (*it)["display_name"];
		opcuas_umapNodeConfig[it.key()].node_id.typeNum = (*it)["node_id"]["typeNum"];
		opcuas_umapNodeConfig[it.key()].node_id.no_of_addresses = (*it)["node_id"]["no_of_addresses"];
		opcuas_umapNodeConfig[it.key()].node_id.typeString.enable = (*it)["node_id"]["typeString"]["enable"];
		opcuas_umapNodeConfig[it.key()].node_id.typeString.value = (*it)["node_id"]["typeString"]["value"];
		opcuas_umapNodeConfig[it.key()].name_space.typeNum = (*it)["name_space"]["typeNum"];
		opcuas_umapNodeConfig[it.key()].name_space.typeString.enable = (*it)["name_space"]["typeString"]["enable"];
		opcuas_umapNodeConfig[it.key()].name_space.typeString.value = (*it)["name_space"]["typeString"]["value"];
		opcuas_umapNodeConfig[it.key()].data_type = (*it)["data_type"];
		opcuas_umapNodeConfig[it.key()].access_level_mask = (*it)["access_level_mask"];
		opcuas_umapNodeConfig[it.key()].myData_index = (*it)["myData_index"];
	}

	// Initialize server operations from JSON data
	for (json::iterator it = operationsJson.begin(); it != operationsJson.end(); ++it) {
		opcuas_umapServerOperation[it.key()].node_key = (*it)["node_key"];
		opcuas_umapServerOperation[it.key()].nodeId = (*it)["nodeId"];
		opcuas_umapServerOperation[it.key()].no_of_addresses = (*it)["no_of_addresses"];
		opcuas_umapServerOperation[it.key()].operation_type = (*it)["operation_type"];
	}
	opcuas_setDataToSharedMemory_fromJson(opcuas_sharedDataConfig, serversJson, nodesJson);
	for (const auto& key_operationDataMapping : opcuas_umap_operation_datamapping_config_metadata) {
		opcuas_datamapping_metadata_to_config_umap(key_operationDataMapping.second);
		OperationDataMappingKeys.push_back(key_operationDataMapping.first);
	}
	if (serverKeys.size()) {
		for (int i = 0; i < serverKeys.size(); i++)
		{
			if (opcuas_umap_server_config_metadata.count(serverKeys[i])) {
				opcuas_umap_server_config_metadata[serverKeys[i]]["sync"] = 1;
			}
		}
	}
	if (nodeKeys.size()) {
		for (int i = 0; i < nodeKeys.size(); i++)
		{
			if (opcuas_umap_node_config_metadata.count(nodeKeys[i])) {
				opcuas_umap_node_config_metadata[nodeKeys[i]]["sync"] = 1;
			}
		}
	}
	if (operationKeys.size()) {
		for (int i = 0; i < operationKeys.size(); i++)
		{
			if (opcuas_umap_operation_config_metadata.count(operationKeys[i])) {
				opcuas_umap_operation_config_metadata[operationKeys[i]]["sync"] = 1;
			}
		}
	}
	if (OperationDataMappingKeys.size()) {
		for (int i = 0; i < OperationDataMappingKeys.size(); i++)
		{
			if (opcuas_umap_operation_datamapping_config_metadata.count(OperationDataMappingKeys[i])) {
				opcuas_umap_operation_datamapping_config_metadata[OperationDataMappingKeys[i]]["sync"] = 1;
			}
		}
	}
	LogsUpdate(source::OPCUAS, Event::SHM_STORE, result::SUCCESS, getFormattedTimestamp(), { "message","metadata maps to child" });
	return 0;
}
void opcuas_processSignal(int signal) {

	switch (signal)
	{
	case 0:
		//do nothing
		LogsUpdate(source::OPCUAS, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Do Nothing" });
		opcuas_socketOperation.store(0);
		break;
	case 1:
		// begin
		LogsUpdate(source::OPCUAS, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Begin" });
		opcuas_socketOperation.store(1);
		break;
	case 2:
		//terminate
		opcuas_sharedData[OPCUAS_SHM_DIAG_OPCUAS_PROCESS_CONTROL_INDEX] = OPCUAS_PROCESS_CONTROL_STOP;
		Sleep(3000);
		opcuas_socketOperation.store(2);
		LogsUpdate(source::OPCUAS, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Terminate" });
		opcuas_sharedData[OPCUAS_SHM_DIAG_OPCUAS_PROCESS_CONTROL_INDEX] = OPCUAS_PROCESS_CONTROL_TERMINATE;
		break;
	case 3:
		// start
		if (opcuas_sharedData[OPCUAS_SHM_DIAG_OPCUAS_PROCESS_CONTROL_INDEX] == OPCUAS_PROCESS_CONTROL_STOP) {
			LogsUpdate(source::OPCUAS, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Start" });
			opcuas_sharedData[OPCUAS_SHM_DIAG_OPCUAS_PROCESS_CONTROL_INDEX] = OPCUAS_PROCESS_CONTROL_START;
		}
		break;
	case 4:
		// stop
		LogsUpdate(source::OPCUAS, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Stop" });
		opcuas_sharedData[OPCUAS_SHM_DIAG_OPCUAS_PROCESS_CONTROL_INDEX] = OPCUAS_PROCESS_CONTROL_STOP;
		break;
	case 5:
		//reconfig
		LogsUpdate(source::OPCUAS, Event::SIGNAL_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","SIGNAL PROCESS - Reconfig" });
		opcuas_sharedData[OPCUAS_SHM_DIAG_OPCUAS_PROCESS_CONTROL_INDEX] = OPCUAS_PROCESS_CONTROL_RECONFIG;
		break;
	default:
		LogsUpdate(source::OPCUAS, Event::SIGNAL_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Unknown signal received" });
		std::cerr << "Unknown signal received (OPCUAS): " << signal << std::endl;
		break;
	}
}

int opcuas_runChildProcess() {

	// Get the parent process's starting directory
	wchar_t parentDirectory[MAX_PATH];
	GetCurrentDirectory(MAX_PATH, parentDirectory);

	// Start the child process
	STARTUPINFO si1 = { sizeof(si1) };
	PROCESS_INFORMATION pi1;
	ZeroMemory(&si1, sizeof(si1));
	si1.cb = sizeof(si1);

	bool startIndex = false;
	bool terminateIndex = false;
	DWORD exitCode;
	while (true) {

		switch (opcuas_socketOperation.load())
		{
		case 1:
		{
			std::string cmdLine1s = "IPC_Child_OPCUA_Server.exe" + (string)" ";  // Pass parameters to the child process
			std::wstring cmdLine1ws(cmdLine1s.begin(), cmdLine1s.end());
			cmdLine1ws.append(OPCUAS_SHM_NAME_CONFIG); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(L"1"); // add shared memory operations name and events names config name with id to the arguments of the child
			cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
			cmdLine1ws.append(OPCUAS_SHM_NAME_DIAG); // add shared memory diagnostics name to the arguments of the child and default size is 100 KB


			if (!CreateProcess(
				NULL,   // Name of the child process executable
				(LPWSTR)cmdLine1ws.c_str(),           // Command line
				NULL,           // Process handle not inheritable
				NULL,           // Thread handle not inheritable
				FALSE,          // Set handle inheritance to FALSE
				0,              // No creation flags
				NULL,           // Use parent's environment block
				parentDirectory,// Use parent's starting directory
				&si1,            // Pointer to STARTUPINFO structure
				&pi1)) {         // Pointer to PROCESS_INFORMATION structure
				LogsUpdate(source::OPCUAS, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Create Process failed" });
				std::cerr << "CreateProcess failed (" << GetLastError() << ")" << std::endl;
				UnmapViewOfFile(opcuas_sharedData);
				CloseHandle(opcuas_hMapFile);
				return 1;
			}
			LogsUpdate(source::OPCUAS, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Running Child Process" });
			//Sleep(100);// Wait for a brief period to allow the child process to initialize

			//opcuas_sharedData[OPCUAS_SHM_SIZE - 1] = 1;   // to stop the cyclic operation and the communication update the value to 0

			//thread t1(my_handler, opcuas_sharedData, OPCUAS_SHM_SIZE - 1);


			/************************************** OPCUAS_final (Begin) ************************************************/

				// Set the system timer resolution to 1 millisecond
				//timeBeginPeriod(1);
			WaitForSingleObject(opcuas_startEvent, 5000);
			ResetEvent(opcuas_startEvent);

			opcuas_sharedData[OPCUAS_SHM_DIAG_OPCUAS_PROCESS_CONTROL_INDEX] = OPCUAS_PROCESS_CONTROL_START;
			startIndex = true;
			while (opcuas_sharedData[OPCUAS_SHM_DIAG_OPCUAS_PROCESS_CONTROL_INDEX] != OPCUAS_PROCESS_CONTROL_TERMINATE) {
				switch (opcuas_sharedData[OPCUAS_SHM_DIAG_OPCUAS_PROCESS_CONTROL_INDEX])
				{
				case OPCUAS_PROCESS_CONTROL_START:
				case OPCUAS_PROCESS_CONTROL_STOP:
					GetExitCodeProcess(pi1.hProcess, &exitCode);
					if (exitCode != STILL_ACTIVE) {
						LogsUpdate(source::OPCUAS, Event::CHILD_PROCESS, result::Terminated, getFormattedTimestamp(), { "message","Child process exited" });
						std::cout << "Child process exited with code: " << exitCode << "\n";
						opcuas_processSignal(2);
						break;
					}
					Sleep(1000); // Poll every second
					break;
				case OPCUAS_PROCESS_CONTROL_RECONFIG:
					ResetEvent(opcuas_startEvent);
					ResetEvent(opcuas_endEvent);
					ResetEvent(opcuas_ackEvent);
					WaitForSingleObject(pi1.hProcess, INFINITE);

					//CloseHandle(pi1.hProcess);
					//CloseHandle(pi1.hThread);
					ZeroMemory(&pi1, sizeof(PROCESS_INFORMATION));

					cmdLine1s = "IPC_Child_OPCUA_Server.exe" + (string)" ";  // Pass parameters to the child process
					cmdLine1ws.assign(cmdLine1s.begin(), cmdLine1s.end());
					cmdLine1ws.append(OPCUAS_SHM_NAME_CONFIG); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(L"1"); // add shared memory operations name and events names config name with id to the arguments of the child
					cmdLine1ws.append(L" "); // add shared memory config name to the arguments of the child and default size is 10 KB
					cmdLine1ws.append(OPCUAS_SHM_NAME_DIAG); // add shared memory diagnostics name to the arguments of the child and default size is 100 KB

					opcuas_sharedData[OPCUAS_SHM_DIAG_OPCUAS_PROCESS_CONTROL_INDEX] = OPCUAS_PROCESS_CONTROL_START;

					if (!CreateProcess(
						NULL,   // Name of the child process executable
						(LPWSTR)cmdLine1ws.c_str(),           // Command line
						NULL,           // Process handle not inheritable
						NULL,           // Thread handle not inheritable
						FALSE,          // Set handle inheritance to FALSE
						0,              // No creation flags
						NULL,           // Use parent's environment block
						parentDirectory,// Use parent's starting directory
						&si1,            // Pointer to STARTUPINFO structure
						&pi1)) {         // Pointer to PROCESS_INFORMATION structure
						LogsUpdate(source::OPCUAS, Event::CHILD_PROCESS, result::FAILURE, getFormattedTimestamp(), { "message","Create Process failed" });
						std::cerr << "CreateProcess failed (" << GetLastError() << ")" << std::endl;
						UnmapViewOfFile(opcuas_sharedData);
						CloseHandle(opcuas_hMapFile);
						UnmapViewOfFile(opcuas_sharedDataConfig);
						CloseHandle(opcuas_hMapFileConfig);
						delete opcuas_diagQueuep;
						return 1;
					}
					LogsUpdate(source::OPCUAS, Event::CHILD_PROCESS, result::SUCCESS, getFormattedTimestamp(), { "message","Running Child Process" });
					WaitForSingleObject(opcuas_startEvent, 5000);
					ResetEvent(opcuas_startEvent);
					break;

				default:
					std::cerr << "Unsupported Process control flag " << opcuas_sharedData[OPCUAS_SHM_DIAG_OPCUAS_PROCESS_CONTROL_INDEX] << std::endl;
					break;
				}

			}
			// Restore the original system timer resolution
			//timeEndPeriod(1);
			SetEvent(opcuas_ackEvent);
			ResetEvent(opcuas_startEvent);
			ResetEvent(opcuas_endEvent);
			ResetEvent(opcuas_ackEvent);
			WaitForSingleObject(pi1.hProcess, INFINITE);
			//setDiagToJsonFileTillEnd();
			//t1.detach();

			// Clean up
			delete opcuas_diagQueuep;
			CloseHandle(opcuas_startEvent);
			CloseHandle(opcuas_endEvent);
			CloseHandle(opcuas_ackEvent);
			UnmapViewOfFile(opcuas_sharedData);
			UnmapViewOfFile(opcuas_sharedDataConfig);
			CloseHandle(opcuas_hMapFile);
			CloseHandle(opcuas_hMapFileConfig);
			CloseHandle(pi1.hProcess);
			CloseHandle(pi1.hThread);

			//// Clean up allocated memory
			//delete[] opcuas_serverNames;
			//delete[] opcuas_serverIps;

			terminateIndex = true;

			LogsUpdate(source::OPCUAS, Event::CHILD_PROCESS, result::Terminated, getFormattedTimestamp(), { "message","Child process exited" });

		}
		break;
		default:
			break;
		}
		if (terminateIndex) {
			break;
		}
	}

	return 0;
}

int opcuas_read_to_tag(byte opcuas_sharedData[], string operation_key) {
	if (!opcuas_umapServerOperation.count(operation_key)) {
		LogsUpdate(source::OPCUAS, Event::READ_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		cerr << "opearation key not exist !" << endl;
		return -1;
	}
	vector <string> correspondingDataMappingKeys;
	for (const auto& key_DataMapping : opcuas_umap_datamapping) {
		if (key_DataMapping.second.operation_key == operation_key) {
			correspondingDataMappingKeys.push_back(key_DataMapping.first);
		}
	}

	S7_SetByteAt(opcuas_sharedData, OPCUAS_SHM_RW_START_INDEX, READ); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(opcuas_sharedData, OPCUAS_SHM_NO_OF_VALUES_START_INDEX, opcuas_umapServerOperation[operation_key].no_of_addresses); // no of values
	S7_SetDIntAt(opcuas_sharedData, OPCUAS_SHM_NODE_REF_INDEX, opcuas_umapServerOperation[operation_key].nodeId); // no of values

	SetEvent(opcuas_ackEvent);
	WaitForSingleObject(opcuas_endEvent, INFINITE);
	ResetEvent(opcuas_endEvent);

	if (correspondingDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingDataMappingKeys.size(); i++) {
			switch (opcuas_umap_datamapping[correspondingDataMappingKeys[i]].TagDataType)
			{
			case TagDataType::BYTE_TYPE:
				globalByteTags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetByteAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::SINT_TYPE:
				globalSIntTags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetSIntAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::BOOL_TYPE:
			{
				int byte_sub_offset = static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset);
				int bit_sub_offset = static_cast<int>(round((opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset - byte_sub_offset) * 10));
				globalBoolTags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = (S7_GetIntAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset)) >> bit_sub_offset) & 1;
			}
			break;
			case TagDataType::INT_TYPE:
				globalInt16Tags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetIntAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::INT32_TYPE:
				globalInt32Tags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetDIntAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::INT64_TYPE:
				globalInt64Tags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetLIntAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::FLOAT_TYPE:
				globalFloatTags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetRealAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;
			case TagDataType::WORD_TYPE:
				globalWordTags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = S7_GetUIntAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				break;

			case TagDataType::STRING_TYPE:
			{
				string Value_str;
				int string_length = S7_GetDIntAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset));
				Value_str = "";
				for (int j = 0; j < string_length; j++) {
					Value_str += S7_GetByteAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset + 4 + j));
				}
				globalStringTags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key] = Value_str;
			}
			break;
			default:
				break;
			}
		}
	}
	opcuas_umapServerOperation[operation_key].operation_execute_count += 1;
	opcuas_SHM_updateOperationsExecuteCount(opcuas_sharedData, operation_key, opcuas_umapServerOperation[operation_key].operation_execute_count);
	LogsUpdate(source::OPCUAS, Event::READ_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Read Operation" });
	return 0;
}
int opcuas_write_to_tag(byte opcuas_sharedData[], string operation_key) {

	if (!opcuas_umapServerOperation.count(operation_key)) {
		LogsUpdate(source::OPCUAS, Event::WRITE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		cerr << "opearation key not exist !" << endl;
		return -1;
	}

	vector<string> correspondingDataMappingKeys;
	for (const auto& key_operationDataMapping : opcuas_umap_operation_datamapping_config_metadata) {
		if (key_operationDataMapping.second["operation_key"] == operation_key) {
			correspondingDataMappingKeys.push_back(key_operationDataMapping.first);
		}
	}

	S7_SetByteAt(opcuas_sharedData, OPCUAS_SHM_RW_START_INDEX, WRITE); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(opcuas_sharedData, OPCUAS_SHM_NO_OF_VALUES_START_INDEX, opcuas_umapServerOperation[operation_key].no_of_addresses); // no of values
	S7_SetDIntAt(opcuas_sharedData, OPCUAS_SHM_NODE_REF_INDEX, opcuas_umapServerOperation[operation_key].nodeId); // no of values

	if (correspondingDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingDataMappingKeys.size(); i++) {
			switch (opcuas_umap_datamapping[correspondingDataMappingKeys[i]].TagDataType)
			{
			case TagDataType::BYTE_TYPE:
				S7_SetByteAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalByteTags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::SINT_TYPE:
				S7_SetSIntAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalSIntTags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::BOOL_TYPE:
			{
				int byte_sub_offset = static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset);
				int bit_sub_offset = static_cast<int>(round((opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset - byte_sub_offset) * 10));
				S7_SetBitAt(opcuas_sharedData, byte_sub_offset, bit_sub_offset, globalBoolTags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
			}
			break;
			case TagDataType::INT_TYPE:
				S7_SetIntAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt16Tags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::WORD_TYPE:
				S7_SetUIntAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalWordTags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::INT32_TYPE:
				S7_SetDIntAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt32Tags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::INT64_TYPE:
				S7_SetLIntAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalInt64Tags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::FLOAT_TYPE:
				S7_SetRealAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset), globalFloatTags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key]);
				break;
			case TagDataType::STRING_TYPE:
			{
				int string_length = globalStringTags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key].length();
				S7_SetDIntAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset), string_length);
				for (int j = 0; j < string_length; j++) {
					S7_SetByteAt(opcuas_sharedData, static_cast<int>(opcuas_umap_datamapping[correspondingDataMappingKeys[i]].offset + 4 + j), globalStringTags[opcuas_umap_datamapping[correspondingDataMappingKeys[i]].tag_key][j]);
				}
			}
			break;
			default:
				break;
			}
		}
	}
	SetEvent(opcuas_ackEvent);
	WaitForSingleObject(opcuas_endEvent, INFINITE);
	ResetEvent(opcuas_endEvent);

	opcuas_umapServerOperation[operation_key].operation_execute_count += 1;
	opcuas_SHM_updateOperationsExecuteCount(opcuas_sharedData, operation_key, opcuas_umapServerOperation[operation_key].operation_execute_count);
	LogsUpdate(source::OPCUAS, Event::WRITE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Write Operation" });
	return 0;
}
int opcuas_operation_to_tag(byte opcuas_sharedData[], string operation_key) {
	int result = 0;
	if (!opcuas_umapServerOperation.count(operation_key)) {
		return -1;
		cerr << "opearation key not exist !" << endl;
	}
	if (opcuas_umapServerOperation[operation_key].operation_type == READ) {
		result = opcuas_read_to_tag(opcuas_sharedData, operation_key);
	}
	else {
		result = opcuas_write_to_tag(opcuas_sharedData, operation_key);
	}

	return 0;
}

int opcuas_apply_action() {
	int result = 0;
	if (opcuas_socketOperation.load() == 0) { // if it's in no change state ===> begin
		result = opcuas_metadata_maps_to_child();
		if (result == 0) {
			LogsUpdate(source::OPCUAS, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
			opcuas_processSignal(OPCUAS_PROCESS_SIGNAL_BEGIN);
		}
	}
	else if (opcuas_socketOperation.load() == 2) { // process is terminated
		LogsUpdate(source::OPCUAS, Event::APPLY_ACTION, result::FAILURE, getFormattedTimestamp(), { "message","Apply Action Fail - Prcess Terminated" });
		result = -1;
	}
	else {
		string child_status = opcuas_get_child_process_status();
		if (child_status == "running") {
			result = opcuas_metadata_maps_to_child();
			if (result == 0) {
				LogsUpdate(source::OPCUAS, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
				opcuas_processSignal(OPCUAS_PROCESS_SIGNAL_RECONFIG);
			}
		}
		else if (child_status == "stopped") {
			LogsUpdate(source::OPCUAS, Event::APPLY_ACTION, result::SUCCESS, getFormattedTimestamp(), { "message","Apply Action" });
			opcuas_processSignal(OPCUAS_PROCESS_SIGNAL_START);
		}
		else if (child_status == "terminated") {
			LogsUpdate(source::OPCUAS, Event::APPLY_ACTION, result::FAILURE, getFormattedTimestamp(), { "message","Apply Action Fail - Prcess Terminated" });
			result = -1;
		}
	}
	return result;
}

int opcuas_umap_operation_data_mapping_config_add(const json& data)
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding operation data mapping" });

	json j = data;
	j["sync"] = 0;
	opcuas_umap_operation_datamapping_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int opcuas_umap_operation_data_mapping_config_delete(const json& data)
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete operation data mapping" });

	json j = data;
	opcuas_umap_operation_datamapping_config_metadata.erase(j["id"].get<string>());
	return 0;
}
json opcuas_umap_operation_data_mapping_config_get(const json& data)
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting operation data mapping" });

	json j = data;
	json config(json::value_t::object);
	config = opcuas_umap_operation_datamapping_config_metadata[j["id"].get<string>()];
	return config;
}
json opcuas_umap_operation_data_mapping_config_get_all()
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all operation data mapping" });

	json configs(json::value_t::array);
	for (const auto& key_operationDataMapping : opcuas_umap_operation_datamapping_config_metadata) {
		configs.push_back(key_operationDataMapping.second);
	}
	//if (opcuas_umap_operation_datamapping_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int opcuas_umap_operation_data_mapping_config_delete_all()
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all operation data mapping" });
	opcuas_umap_operation_datamapping_config_metadata.clear();
	return 0;
}
int opcuas_umap_operation_config_add(const json& data)
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding operation" });

	json j = data;
	j["sync"] = 0;
	opcuas_umap_operation_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int opcuas_umap_operation_config_delete(const json& data)
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete operation" });

	json j = data;
	opcuas_umap_operation_config_metadata.erase(j["id"].get<string>());
	vector<string> correspondingOpsDataMappingKeys;
	for (const auto& key_operationDataMapping : opcuas_umap_operation_datamapping_config_metadata) {
		if (key_operationDataMapping.second["operation_key"] == j["id"].get<string>()) {
			correspondingOpsDataMappingKeys.push_back(key_operationDataMapping.first);
		}
	}
	if (correspondingOpsDataMappingKeys.size() > 0) {
		for (int i = 0; i < correspondingOpsDataMappingKeys.size(); i++) {
			json temp;
			temp["id"] = correspondingOpsDataMappingKeys[i];
			opcuas_umap_operation_data_mapping_config_delete(temp);
		}
	}
	return 0;
}
json opcuas_umap_operation_config_get(const json& data)
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting operation" });

	json j = data;
	json config(json::value_t::object);
	config = opcuas_umap_operation_config_metadata[j["id"].get<string>()];
	return config;
}
json opcuas_umap_operation_config_get_all()
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all operations" });

	json configs(json::value_t::array);
	for (const auto& key_operation : opcuas_umap_operation_config_metadata) {
		configs.push_back(key_operation.second);
	}
	//if (opcuas_umap_operation_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int opcuas_umap_operation_config_delete_all()
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all operations" });

	int result = 0;
	opcuas_umap_operation_config_metadata.clear();
	result |= opcuas_umap_operation_data_mapping_config_delete_all();
	return result;
}
int opcuas_umap_node_config_add(const json& data)
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding node" });

	json j = data;
	j["sync"] = 0;
	opcuas_umap_node_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int opcuas_umap_node_config_delete(const json& data)
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete node" });

	json j = data;
	opcuas_umap_node_config_metadata.erase(j["id"].get<string>());
	vector<string> correspondingOpsKeys;
	for (const auto& key_operation : opcuas_umap_operation_config_metadata) {
		if (key_operation.second["node_key"] == j["id"].get<string>()) {
			correspondingOpsKeys.push_back(key_operation.first);
		}
	}
	if (correspondingOpsKeys.size() > 0) {
		for (int i = 0; i < correspondingOpsKeys.size(); i++) {
			json temp;
			temp["id"] = correspondingOpsKeys[i];
			opcuas_umap_operation_config_delete(temp);
		}
	}
	return 0;
}
json opcuas_umap_node_config_get(const json& data)
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting node" });

	json j = data;
	json config(json::value_t::object);
	config = opcuas_umap_node_config_metadata[j["id"].get<string>()];
	return config;
}
json opcuas_umap_node_config_get_all()
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all nodes" });

	json configs(json::value_t::array);
	for (const auto& key_node : opcuas_umap_node_config_metadata) {
		configs.push_back(key_node.second);
	}
	//if (opcuas_umap_node_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int opcuas_umap_node_config_delete_all()
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all nodes" });

	int result = 0;
	opcuas_umap_node_config_metadata.clear();
	result |= opcuas_umap_operation_config_delete_all();
	return result;
}
int opcuas_umap_server_config_add(const json& data)
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_UPDATE, result::SUCCESS, getFormattedTimestamp(), { "message","adding server" });

	json j = data;
	j["sync"] = 0;
	opcuas_umap_server_config_metadata[j["id"].get<string>()] = j;
	return 0;
}
int opcuas_umap_server_config_delete(const json& data)
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete server" });

	json j = data;
	opcuas_umap_server_config_metadata.erase(j["id"].get<string>());
	vector<string> correspondingNodesKeys;
	for (const auto& key_node : opcuas_umap_node_config_metadata) {
		if (key_node.second["server_key"] == j["id"].get<string>()) {
			correspondingNodesKeys.push_back(key_node.first);
		}
	}
	if (correspondingNodesKeys.size() > 0) {
		for (int i = 0; i < correspondingNodesKeys.size(); i++) {
			json temp;
			temp["id"] = correspondingNodesKeys[i];
			opcuas_umap_node_config_delete(temp);
		}
	}
	return 0;
}
json opcuas_umap_server_config_get(const json& data)
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting server" });
	json j = data;
	json config(json::value_t::object);
	config = opcuas_umap_server_config_metadata[j["id"].get<string>()];
	return config;
}
json opcuas_umap_server_config_get_all()
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all servers" });
	json configs(json::value_t::array);
	for (const auto& key_server : opcuas_umap_server_config_metadata) {
		configs.push_back(key_server.second);
	}
	//if (opcuas_umap_server_config_metadata.size() == 0) {
	//	configs.push_back({});
	//}
	return configs;
}
int opcuas_umap_server_config_delete_all()
{
	LogsUpdate(source::OPCUAS, Event::CONFIG_DELETE, result::SUCCESS, getFormattedTimestamp(), { "message","delete all servers" });

	int result = 0;
	opcuas_umap_server_config_metadata.clear();
	result |= opcuas_umap_node_config_delete_all();
	return result;
}

json opcuas_umaps_configs_get_all_metadata()
{
	json configs(json::value_t::object);
	configs["servers"] = opcuas_umap_server_config_get_all();
	configs["nodes"] = opcuas_umap_node_config_get_all();
	configs["operations"] = opcuas_umap_operation_config_get_all();
	configs["operations_data_mapping"] = opcuas_umap_operation_data_mapping_config_get_all();
	LogsUpdate(source::OPCUAS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all metadata" });
	return configs;
}
json opcuas_umaps_configs_get_all()
{
	json configs(json::value_t::object);
	configs = industrial_comm_config["industrial_communications"]["OPCUAS"];
	LogsUpdate(source::OPCUAS, Event::CONFIG_RETRIEVE, result::SUCCESS, getFormattedTimestamp(), { "message","getting all data" });
	return configs;
}

json opcuas_getDiagTillEnd() {
	int result = 0;
	json jsonData;
	json fullJsonData;
	while (true) {
		result = opcuas_diagQueuep->pop(jsonData);
		// Step 4: Parse the JSON string back to JSON object
		if (result != 0) {
			break;
		}

		// Append new log entry
		fullJsonData.push_back(jsonData);
	}
	LogsUpdate(source::OPCUAS, Event::DIAGNOSTICS, result::SUCCESS, getFormattedTimestamp(), { "message","Getting Diagnostics" });
	return fullJsonData;

}

int opcuas_save_all_configs(const json& data) {
	json j = data;
	string path = j["path"].get<string>();

	std::ifstream logFileRead(path);
	if (logFileRead.good()) {
		industrial_comm_config.clear();
		logFileRead >> industrial_comm_config;
		logFileRead.close();
	}

	industrial_comm_config["industrial_communications"]["OPCUAS"]["servers"] = opcuas_umap_server_config_metadata;
	industrial_comm_config["industrial_communications"]["OPCUAS"]["nodes"] = opcuas_umap_node_config_metadata;
	industrial_comm_config["industrial_communications"]["OPCUAS"]["operations"] = opcuas_umap_operation_config_metadata;
	industrial_comm_config["industrial_communications"]["OPCUAS"]["operations_data_mapping"] = opcuas_umap_operation_datamapping_config_metadata;
	// Write updated log data back to file
	std::ofstream logFile(path);
	if (logFile.is_open()) {
		logFile << industrial_comm_config.dump(4); // Indent with 4 spaces for readability
		logFile.close();
	}
	else {
		LogsUpdate(source::OPCUAS, Event::CONFIG_SAVE, result::FAILURE, getFormattedTimestamp(), { "message","save all configs fail - Unable to open log file from parent" });
		std::cerr << "Unable to open log file from parent." << std::endl;
		return -1;
	}
	LogsUpdate(source::OPCUAS, Event::CONFIG_SAVE, result::SUCCESS, getFormattedTimestamp(), { "message","save all configs" });
	return 0;
}

int opcuas_stop_process()
{
	try
	{
		opcuas_processSignal(OPCUAS_PROCESS_SIGNAL_STOP);
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return -1;
	}
	return 0;
}

string opcuas_umap_operation_read_value(const json& data) {
	json j = data;
	string operationKey = j["id"];
	if (!opcuas_umapServerOperation.count(operationKey)) {
		LogsUpdate(source::OPCUAS, Event::READ_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		return "";
	}
	typedef union Multi {
		byte byte_val;
		int32_t int32_val;
		long long longlong_val;
		int16_t int16_val;
		int int_val;
		float float_val;
	} multi_t;

	multi_t Value[100] = { 0 };
	string Value_str[100];

	//read
	S7_SetByteAt(opcuas_sharedData, OPCUAS_SHM_RW_START_INDEX, READ); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(opcuas_sharedData, OPCUAS_SHM_NODE_REF_INDEX, opcuas_umapServerOperation[operationKey].nodeId); // no of values
	string nodeKey = opcuas_umapServerOperation[operationKey].node_key;
	if (opcuas_umapNodeConfig[nodeKey].node_id.typeString.enable) {
		opcuas_umapNodeConfig[nodeKey].node_id.no_of_addresses = 1;
		S7_SetDIntAt(opcuas_sharedData, OPCUAS_SHM_NO_OF_VALUES_START_INDEX, 1); // no of values
	}
	else {
		S7_SetDIntAt(opcuas_sharedData, OPCUAS_SHM_NO_OF_VALUES_START_INDEX, opcuas_umapServerOperation[operationKey].no_of_addresses); // no of values
	}
	
	string singleValue;
	for (int i = 0; i < opcuas_umapServerOperation[operationKey].no_of_addresses; i++)
	{
		SetEvent(opcuas_ackEvent);
		WaitForSingleObject(opcuas_endEvent, 5000);
		ResetEvent(opcuas_endEvent);

		switch (opcuas_umapNodeConfig[nodeKey].data_type)
		{
		case OPCUAS_PLC_DATA_TYPE_BYTE:
			Value[i].byte_val = S7_GetByteAt(opcuas_sharedData, OPCUAS_SHM_VALUE_START_INDEX + i);
			singleValue = to_string(Value[i].byte_val);
			break;
		case OPCUAS_PLC_DATA_TYPE_INT:
			Value[i].int16_val = S7_GetIntAt(opcuas_sharedData, OPCUAS_SHM_VALUE_START_INDEX + (i * 2));
			singleValue = to_string(Value[i].int16_val);
			break;
		case OPCUAS_PLC_DATA_TYPE_DINT:
			Value[i].int32_val = S7_GetDIntAt(opcuas_sharedData, OPCUAS_SHM_VALUE_START_INDEX + (i * 4));
			singleValue = to_string(Value[i].int32_val);
			break;
		case OPCUAS_PLC_DATA_TYPE_LONGLONG:
			Value[i].longlong_val = S7_GetLIntAt(opcuas_sharedData, OPCUAS_SHM_VALUE_START_INDEX + (i * 8));
			singleValue = to_string(Value[i].longlong_val);
			break;
		case OPCUAS_PLC_DATA_TYPE_REAL:
			Value[i].float_val = S7_GetRealAt(opcuas_sharedData, OPCUAS_SHM_VALUE_START_INDEX + (i * 4));
			singleValue = to_string(Value[i].float_val);
			break;
		case OPCUAS_PLC_DATA_TYPE_BIT:
			Value[i].int_val = S7_GetIntAt(opcuas_sharedData, OPCUAS_SHM_VALUE_START_INDEX + (i * 2));
			singleValue = to_string(Value[i].int_val);
			break;
		case OPCUAS_PLC_DATA_TYPE_STRING:
		{
			int string_length = S7_GetDIntAt(opcuas_sharedData, OPCUAS_SHM_VALUE_START_INDEX + (i * 114));
			Value_str[i] = "";
			for (int j = 0; j < string_length; j++) {
				Value_str[i] += S7_GetByteAt(opcuas_sharedData, OPCUAS_SHM_VALUE_START_INDEX + (i * 114) + 4 + j);
			}
			singleValue = Value_str[i];
		}
		break;
		default:
			break;
		}
	}
	opcuas_umapServerOperation[operationKey].operation_execute_count += 1;
	opcuas_SHM_updateOperationsExecuteCount(opcuas_sharedData, operationKey, opcuas_umapServerOperation[operationKey].operation_execute_count);
	LogsUpdate(source::OPCUAS, Event::READ_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Read Operation" });

	return singleValue;
}
int opcuas_umap_operation_write_value(const json& data) {
	json j = data;
	string operationKey = j["id"];
	if (!opcuas_umapServerOperation.count(operationKey)) {
		LogsUpdate(source::OPCUAS, Event::WRITE_OPERATION, result::FAILURE, getFormattedTimestamp(), { "message","Opeartion key not found" });
		return -1;
	}
	typedef union Multi {
		byte byte_val;
		int32_t int32_val;
		long long longlong_val;
		int16_t int16_val;
		int int_val;
		float float_val;
	} multi_t;

	multi_t Value[100] = { 0 };
	string Value_str[100];

	S7_SetByteAt(opcuas_sharedData, OPCUAS_SHM_RW_START_INDEX, WRITE); // 0 ==> read , 1 ==> write
	S7_SetDIntAt(opcuas_sharedData, OPCUAS_SHM_NODE_REF_INDEX, opcuas_umapServerOperation[operationKey].nodeId); // no of values

	string nodeKey = opcuas_umapServerOperation[operationKey].node_key;
	if (opcuas_umapNodeConfig[nodeKey].node_id.typeString.enable) {
		opcuas_umapNodeConfig[nodeKey].node_id.no_of_addresses = 1;
		S7_SetDIntAt(opcuas_sharedData, OPCUAS_SHM_NO_OF_VALUES_START_INDEX, 1); // no of values
	}
	else {
		S7_SetDIntAt(opcuas_sharedData, OPCUAS_SHM_NO_OF_VALUES_START_INDEX, opcuas_umapServerOperation[operationKey].no_of_addresses); // no of values
	}
	for (int i = 0; i < opcuas_umapServerOperation[operationKey].no_of_addresses; i++)
	{
		switch (opcuas_umapNodeConfig[nodeKey].data_type)
		{
		case OPCUAS_PLC_DATA_TYPE_BYTE:
			Value[i].byte_val = j["value"];
			S7_SetByteAt(opcuas_sharedData, OPCUAS_SHM_VALUE_START_INDEX + i, Value[i].byte_val);
			break;
		case OPCUAS_PLC_DATA_TYPE_INT:
			Value[i].int16_val = j["value"];
			S7_SetIntAt(opcuas_sharedData, OPCUAS_SHM_VALUE_START_INDEX + (i * 2), Value[i].int16_val);
			break;
		case OPCUAS_PLC_DATA_TYPE_BIT:
			Value[i].int_val = j["value"];
			S7_SetIntAt(opcuas_sharedData, OPCUAS_SHM_VALUE_START_INDEX + (i * 2), Value[i].int_val);
			break;
		case OPCUAS_PLC_DATA_TYPE_DINT:
			Value[i].int32_val = j["value"];
			S7_SetDIntAt(opcuas_sharedData, OPCUAS_SHM_VALUE_START_INDEX + (i * 4), Value[i].int32_val);
			break;
		case OPCUAS_PLC_DATA_TYPE_LONGLONG:
			Value[i].longlong_val = j["value"];
			S7_SetLIntAt(opcuas_sharedData, OPCUAS_SHM_VALUE_START_INDEX + (i * 8), Value[i].longlong_val);
			break;
		case OPCUAS_PLC_DATA_TYPE_STRING:
		{
			Value_str[i] = j["value"];

			int string_length = (Value_str[i]).length();
			S7_SetDIntAt(opcuas_sharedData, OPCUAS_SHM_VALUE_START_INDEX + (i * 114), string_length);

			// Set the DATA array (starting from offset 2)
			for (int j = 0; j < string_length; j++) {
				S7_SetByteAt(opcuas_sharedData, OPCUAS_SHM_VALUE_START_INDEX + (i * 114) + 4 + j, (Value_str[i])[j]);
			}
		}
		break;
		case OPCUAS_PLC_DATA_TYPE_REAL:
			Value[i].float_val = j["value"];
			S7_SetRealAt(opcuas_sharedData, OPCUAS_SHM_VALUE_START_INDEX + (i * 4), Value[i].float_val);
			break;
		default:
			break;
		}
	}
	SetEvent(opcuas_ackEvent);
	WaitForSingleObject(opcuas_endEvent, 5000);
	ResetEvent(opcuas_endEvent);
	opcuas_umapServerOperation[operationKey].operation_execute_count += 1;
	opcuas_SHM_updateOperationsExecuteCount(opcuas_sharedData, operationKey, opcuas_umapServerOperation[operationKey].operation_execute_count);
	LogsUpdate(source::OPCUAS, Event::WRITE_OPERATION, result::SUCCESS, getFormattedTimestamp(), { "message","Write Operation" });

	return 0;

}
json opcuas_diagnostics_get_all()
{
	json configs(json::value_t::array);
	configs = opcuas_getDiagTillEnd();
	return configs;
}

json opcuas_get_operations_execute_count()
{
	json statuses(json::value_t::object);
	json parsedJson;
	if (S7_GetDIntAt(opcuas_sharedData, OPCUAS_SHM_DIAG_OP_EXECUTE_COUNT_SIZE) != 0) {
		std::string jsonString(((char*)opcuas_sharedData) + OPCUAS_SHM_DIAG_OP_EXECUTE_COUNT, S7_GetDIntAt(opcuas_sharedData, OPCUAS_SHM_DIAG_OP_EXECUTE_COUNT_SIZE));
		try {
			parsedJson = json::parse(jsonString);
			if (parsedJson.contains("statuses")) {
				statuses = parsedJson["statuses"];
			}
		}
		catch (const json::parse_error& e) {
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	return statuses;
}
json opcuas_get_servers_connection_status()
{
	json statuses(json::value_t::object);
	json parsedJson;
	if (S7_GetDIntAt(opcuas_sharedData, OPCUAS_SHM_DIAG_CONN_STATUS_SIZE) != 0) {
		std::string jsonString(((char*)opcuas_sharedData) + OPCUAS_SHM_DIAG_CONN_STATUS, S7_GetDIntAt(opcuas_sharedData, OPCUAS_SHM_DIAG_CONN_STATUS_SIZE));
		try {
			parsedJson = json::parse(jsonString);
			if (parsedJson.contains("statuses")) {
				statuses = parsedJson["statuses"];
			}
		}
		catch (const json::parse_error& e) {
			std::cerr << "JSON parse error: " << e.what() << std::endl;
		}
	}
	return statuses;
}
json opcuas_get_servers_connection_status_full()
{
	json statuses;
	json key_connection = opcuas_get_servers_connection_status();
	for (auto& el : key_connection.items())
	{
		json status;
		status["key"] = el.key();
		status["connection"] = el.value();
		status["mandatory"] = INT(opcuas_umapServerConfig[el.key()].mandatory);
		statuses[el.key()] = status;
	}
	return statuses;
}
