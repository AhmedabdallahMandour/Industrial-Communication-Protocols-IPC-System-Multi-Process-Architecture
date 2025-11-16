#pragma once
//#include "maps_declaration.h"
#include "headers.h"
enum result {
	SUCCESS = 0,
	FAILURE = 1,
	NA = 2,
	Start = 3,
	Terminated = 4,
	TIMEDOUT =5,

	IN_PROGRESS = 6,
	NOT_FOUND = 7,
	INVALID_INPUT = 8,
};
enum source {
	Tags = 0,
	Instances = 1,
	wrapped_functions = 2,
	intialize_function = 3,
	OpenCL = 4,
	startup_code = 5,
	Server = 6,
	Startup = 7,
	File_program = 8,
	scada = 9,
	ABPLC = 10,
	MBTCPC = 11,
	S7 = 12,
	blocks = 13,
	System_function = 14,
	test_1 =15,
	MBTCPS = 16,
	OPCUA = 17,
	OPCUAS = 18,
	TCPC = 19,


};
enum Event {
	INITIALIZATION = 0,
	CONFIGURATION = 1,
	CHECK = 2,
	RUN = 3,
	CREATION = 4,
	VALIDATION = 5,
	DELETION = 6,
	STARTUP = 7,
	SHUTDOWN = 8,
	LOAD_FILE = 9,
	test_2 = 10,

	SHM_STORE = 11,
	UNIQUE_CHECK = 12,
	DLL_EXTRACTION = 13,
	DLL_CLEANUP = 14,
	SIGNAL_PROCESS = 15,
	CHILD_PROCESS = 16,
	DATA_MAPPING = 17,
	CONFIG_UPDATE = 18,
	CONFIG_RETRIEVE = 19,
	CONFIG_DELETE = 20,
	CONFIG_SAVE = 21,
	CONFIG_LOAD = 22,
	DIAGNOSTICS = 23,
	READ_OPERATION = 24,
	WRITE_OPERATION = 25,
	EXECUTE_OPERATION = 26,
	CONNECTION_ORDER = 27,
	DISCONNECTION_ORDER = 28,
	RECONNECT_ENABLE = 29,
	RECONNECT_DISABLE = 30,
	APPLY_ACTION = 31,
	API_CALL = 32,
	SHM_INITIALIZATION = 33,
	CONNECTION_STATUS = 34,
	EXECUTE_COUNT = 35,

};

// Struct to store pending updates
struct LogData {
	   
	source source_ID;    // program sections (S7, Tags, etc.)
	Event Event_ID;     //INITIALIZATION ,CONFIGURATION,CHECK ,RUN ,CREATION, VALIDATION, etc.
	result Result;         // 0 = success, 1 = failure , NA = not applicable
	std::string Timestamp;
	json Data;
	
};
// Lock-free queue for pending updates using smart pointers
boost::lockfree::queue<LogData*> LogsQueue(1024);
boost::lockfree::queue<LogData*> LogsTriggerQueue(1024);

// Add an update to the queue(lock - free)
void LogsUpdate( int sourceVal, int eventVal, int resultVal,
	const std::string& timestamp, const json& structuredData) {
	try {
		result res = static_cast<result>(resultVal);
		source src = static_cast<source>(sourceVal);
		Event evt = static_cast<Event>(eventVal);

		LogData* newUpdate = new LogData{
			src,
			evt,
			res,
			timestamp,
			structuredData
		};
		//add watchdog timer task
		while (!LogsQueue.push(newUpdate));
		while (!LogsTriggerQueue.push(newUpdate));
	}
	catch (const std::exception& e) {
		std::cerr << "Failed to log event: " << e.what() << std::endl;
	}
}

boost::optional<LogData> FetchUpLogs() {
	LogData* update;
	if (LogsQueue.pop(update)) {
		boost::optional<LogData> result = *update;
		delete update; // Free allocated memory
		return result;
	}
	return boost::none;
}
// Check if the queue is empty (lock-free)
bool isLogsQueueEmpty() {
	return LogsQueue.empty();
}
// Function to get the current timestamp in a specific format
std::string getFormattedTimestamp() {
	using namespace std::chrono;

	// Get current time with milliseconds
	auto now = system_clock::now();
	auto ms = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;

	std::time_t timeNow = system_clock::to_time_t(now);
	//std::tm* tmNow = std::localtime(&timeNow); // Local time
	std::tm* tmNow = nullptr;
	localtime_s(tmNow,&timeNow); // Local time
	//std::tm* gmtNow = std::gmtime(&timeNow);   // UTC time	
	std::tm* gmtNow = nullptr;
	gmtime_s(gmtNow,&timeNow);   // UTC time	

	// Calculate timezone offset
	int hourDiff = tmNow->tm_hour - gmtNow->tm_hour;
	int minDiff = tmNow->tm_min - gmtNow->tm_min;
	int totalMinutes = hourDiff * 60 + minDiff;
	char sign = totalMinutes >= 0 ? '+' : '-';
	totalMinutes = std::abs(totalMinutes);
	int hours = totalMinutes / 60;
	int minutes = totalMinutes % 60;

	std::ostringstream oss;
	oss << std::put_time(tmNow, "%Y-%m-%dT%H:%M:%S"); // Base timestamp
	oss << "." << std::setw(3) << std::setfill('0') << ms.count(); // Milliseconds
	oss << sign << std::setw(2) << std::setfill('0') << hours
		<< ":" << std::setw(2) << std::setfill('0') << minutes;

	return oss.str(); // Example: "2025-04-17T16:42:12.123+02:00"
}
std::chrono::system_clock::time_point parseFormattedTimestamp(const std::string& timestamp) {
	using namespace std::chrono;

	// Extract datetime, milliseconds, and timezone using regex
	std::smatch match;
	std::regex pattern(R"((\d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2})\.(\d{3})([+-]\d{2}:\d{2}))");

	if (!std::regex_match(timestamp, match, pattern)) {
		throw std::runtime_error("Invalid timestamp format: " + timestamp);
	}

	std::string datetime = match[1];
	std::string millisStr = match[2];
	std::string tzOffsetStr = match[3];

	// Parse datetime string to std::tm
	std::tm tm = {};
	std::istringstream ss(datetime);
	ss >> std::get_time(&tm, "%Y-%m-%dT%H:%M:%S");

	if (ss.fail()) {
		throw std::runtime_error("Failed to parse datetime");
	}

	// Convert tm to time_t (UTC assumed here)
	std::time_t tt = std::mktime(&tm); // mktime treats it as local, but we’ll adjust below

	// Apply timezone offset
	int tzHours = std::stoi(tzOffsetStr.substr(1, 2));
	int tzMinutes = std::stoi(tzOffsetStr.substr(4, 2));
	int totalOffsetMinutes = tzHours * 60 + tzMinutes;
	if (tzOffsetStr[0] == '-') totalOffsetMinutes = -totalOffsetMinutes;

	tt -= totalOffsetMinutes * 60; // Convert to UTC

	// Get milliseconds
	int millis = std::stoi(millisStr);

	// Build the final time_point
	return system_clock::from_time_t(tt) + milliseconds(millis);
}

// Function to print the logs queue
//void PrintLogsQueue() {
//	while (true) {
//		boost::optional<LogData> data = FetchUpLogs();
//		if (!data) {
//			continue;
//		}
//		else
//		{
//			cout << "______________________________________________________________" << endl;
//			cout << "source_ID: " << data->source_ID << endl;
//			cout << "Event_ID: " << data->Event_ID << endl;
//			cout << "Result_ID: " << data->Result << endl;
//			cout << "Timestamp: " << data->Timestamp << endl;
//			cout << "Data: " << data->Data << endl;
//			cout << "______________________________________________________________\n" << endl;
//		}		
//	}
//}



void PrintLogsQueue() {
	std::string logFilePath = "log_output.txt";

	// 🟢 أول مرة فقط: افتح الملف وامسح محتوياته
	std::ofstream clearFile(logFilePath, std::ios::trunc);
	clearFile.close();

	// 🟢 بعد كده: افتح الملف للكتابة مع الإضافة
	std::ofstream logFile(logFilePath, std::ios::app);

	if (!logFile.is_open()) {
		std::cerr << "Error: Could not open log file for writing!" << std::endl;
		return;
	}

	while (true) {
		boost::optional<LogData> data = FetchUpLogs();
		if (!data) {
			continue;
		}
		else {
			logFile << "______________________________________________________________\n";
			logFile << "source_ID: " << data->source_ID << "\n";
			logFile << "Event_ID: " << data->Event_ID << "\n";
			logFile << "Result_ID: " << data->Result << "\n";
			logFile << "Timestamp: " << data->Timestamp << "\n";
			logFile << "Data: " << data->Data << "\n";
			logFile << "______________________________________________________________\n\n";

			logFile.flush();  // يكتب مباشرة على الهارد ديسك
		}
	}

	logFile.close();
}


//LogsUpdate(source::Instances, Event::LOAD_FILE, result::Start, getFormattedTimestamp(), { "message","load Function Data started" });
