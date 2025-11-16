
#include "../Dependencies/libplctag/libplctag.h"
#include <cstdio>
#include <cstdlib>
#include <chrono>
#include <thread>
#include <unordered_map>
#include <string>
#include <iostream>
#include <future>
#include <chrono>

#include <fstream>
#include "../Dependencies/nlohmann/json.hpp"
#include <Windows.h>
#include <bitset>
#include "../Dependencies/s7/s7.h"
#include <sstream>


const wchar_t* SHM_NAME;
const size_t SHM_SIZE = 1024 * 1024 * 10; // 10 MB
const size_t SHM_SIZE_CONFIG = 1024 * 1024; // 1 MB
const size_t SHM_SIZE_DIAG = 1024 * 1024; // 1 MB
const size_t MAX_JSON_ENTRY_SIZE = 1024;

#define FIRST_SHM_FLAG_INDEX (SHM_SIZE/2);
#define SECOND_SHM_FLAG_INDEX ((SHM_SIZE/2)+4);
#define THIRD_SHM_FLAG_INDEX ((SHM_SIZE/2)+8);
#define FOURTH_SHM_FLAG_INDEX ((SHM_SIZE/2)+12);
#define FIFTH_SHM_FLAG_INDEX ((SHM_SIZE/2)+16);

#define PLC_DATA_TYPE_BYTE       1 //myData_byte// SINT
#define PLC_DATA_TYPE_INT        2 //myData_int16
#define PLC_DATA_TYPE_DINT       3 //myData_int32
#define PLC_DATA_TYPE_LONG       4 //myData_long
#define PLC_DATA_TYPE_REAL       5 //myData_float
#define PLC_DATA_TYPE_BIT        6 //myData_bit
#define PLC_DATA_TYPE_STRING     7 //myData_string

#define SHM_INDEX_START_INDEX                           0
#define SHM_DATA_TYPE_START_INDEX                       4
#define SHM_RW_START_INDEX                              5
#define SHM_NO_OF_VALUES_START_INDEX                    6
#define SHM_VALUE_START_INDEX                           10

#define READ       0
#define WRITE      1

#define MANDATORY          true
#define NON_MANDATORY      false
#define ALL_SERVERS        10

#define CONNECTED          0
#define NOT_CONNECTED      1
#define LOST_CONNECTION    2
#define CONNECTING       3

#define SHM_DIAG_ALL_SERVERS_INDEX                      4050
#define SHM_DIAG_CONN_SERVERS_INDEX                     4054
#define SHM_DIAG_CONNING_SERVERS_INDEX                  4072
#define SHM_DIAG_DISCONN_SERVERS_INDEX                  4058
#define SHM_DIAG_LOSTCONN_SERVERS_INDEX                 4062
#define SHM_DIAG_MASTER_CONN_STATUS_INDEX               4066
#define SHM_DIAG_PROCESS_CONTROL_INDEX                  4067
#define SHM_DIAG_COUNT_INDEX                            4068

#define SHM_DIAG_CONN_STATUS_SIZE                       5000
#define SHM_DIAG_CONN_STATUS                            5004

#define SHM_DIAG_CONN_CONTROL_SIZE                      10000
#define SHM_DIAG_CONN_CONTROL                           10004
#define SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE           4996

#define SHM_DIAG_OP_EXECUTE_CONTROL_SIZE                15000
#define SHM_DIAG_OP_EXECUTE_CONTROL                     15004
#define SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE            4996

#define SHM_DIAG_OP_EXECUTE_COUNT_SIZE                  20000
#define SHM_DIAG_OP_EXECUTE_COUNT                       20004
#define SHM_DIAG_OP_EXECUTE_COUNT_MAX_SIZE              4996

#define MASTER_CONNECTED                    0
#define MASTER_DISCONNECTED                 1

#define PROCESS_CONTROL_START               0
#define PROCESS_CONTROL_STOP                1
#define PROCESS_CONTROL_TERMINATE           2
#define PROCESS_CONTROL_RECONFIG            3

const wchar_t* ABPLC_EVENT_START;
const wchar_t* ABPLC_EVENT_END;
const wchar_t* ABPLC_EVENT_ACK;

#define REQUIRED_VERSION 2,1,0

#define READ                        0
#define WRITE                       1

#define DATA_TYPE_BIT               1
#define DATA_TYPE_INT               2
#define DATA_TYPE_STRING            114

#define DATA_TYPE_DINT              4

#define DATA_TYPE_SINT              1 //byte
#define DATA_TYPE_REAL              4
#define DATA_TYPE_LONGLONG          8 //LONG

// operation modes 
#define MODE_REPEAT_CONTINUOUS      0 
#define MODE_REPEAT_CYCLIC          1
#define MODE_SYNC_WITH_PARENT       2 // sync with flag in shared memory with the parent (rising edge bit flag)
#define MODE_DO_ONCE                3

#define PLC_DATA_TYPE_BYTE       1 //myData_byte
#define PLC_DATA_TYPE_INT        2 //myData_int16
#define PLC_DATA_TYPE_DINT       3 //myData_int32
#define PLC_DATA_TYPE_LONGLONG   4 //myData_longlong
#define PLC_DATA_TYPE_REAL       5 //myData_float
#define PLC_DATA_TYPE_BIT        6 //myData_bit
#define PLC_DATA_TYPE_STRING     7 //myData_string

using namespace std;
using json = nlohmann::json;

// Structure for server settings

typedef struct operations{
    string tag_name;
    int operation_type;
    int operation_mode;
    int myData_index;
    int timout_ms;
    //long value;
    bool done_flag = 0;
    bool on_write_new_value; // 0 => always do the operation, 1 => start only if the value to be written is a new value 
    long long cyclic_time;            // at operation_mode == MODE_REPEAT_CYCLIC in ms
    int on_change_bool_index;   // at operation_mode == MODE_SYNC_WITH_PARENT ==> work in case of rising edge and the index is the index of the bit at the shared memory (ex.19 is the 3rd byte bit no.4)
    //working parameters
    std::chrono::time_point<std::chrono::high_resolution_clock> current_time = std::chrono::high_resolution_clock::now();  // at operation_mode == MODE_REPEAT_CYCLIC // to store the time point to be start from (from std::chrono::time_point<std::chrono::high_resolution_clock>)
    bool on_change_bool_value = 0;               // at operation_mode == MODE_SYNC_WITH_PARENT // to store the old flag value
    typedef union Current_Value {
        int32_t type_int32_t = 0;           // at on_write_new_value = 1 // tot store the current value to be writen
        long long type_longlong_t;         // at on_write_new_value = 1 // tot store the current value to be writen
        int16_t type_int16_t;           // at on_write_new_value = 1 // tot store the current value to be writen
        byte type_byte;           // at on_write_new_value = 1 // tot store the current value to be writen
        float type_float;               // at on_write_new_value = 1 // tot store the current value to be writen
        string type_string;               // at on_write_new_value = 1 // tot store the current value to be writen
        int type_bit;               // at on_write_new_value = 1 // tot store the current value to be writen
        Current_Value() { new (&type_string) string(); } // Construct std::string
        ~Current_Value() { type_string.~string(); }      // Explicitly destroy std::string
    }current_value_t;
    current_value_t* current_value;
    bool operation_start = 1;
    int data_size;
    int no_of_addresses;
    int operation_execute_count = 0;                    // 1 => start, 0 => stop
    operations() { current_value = new current_value_t[100]; } // Construct std::string
    ~operations() { delete[] current_value; }      // Explicitly destroy std::string
}opeartion_t;

typedef struct {
    int32_t tag;
    string path;
    int creating_timout_ms;
    bool mandatory;
    bool auto_reconnect;
}tag_t;

const size_t sizeOfEachType = 1000;


struct JsonQueueHeader {
    size_t writeIndex;
    size_t readIndex;
    size_t entryCount;
    size_t maxEntries;
};

struct JsonQueue {
    JsonQueueHeader header;
    char data[SHM_SIZE_DIAG - sizeof(JsonQueueHeader)];
};

class SharedMemoryQueue {
public:
    SharedMemoryQueue(const std::wstring& name, bool create) : isCreator(create), memoryName(name) {
        if (isCreator) {
            // Create shared memory
            hMapFile = CreateFileMapping(
                INVALID_HANDLE_VALUE,    // Use paging file
                NULL,                    // Default security
                PAGE_READWRITE,          // Read/write access
                0,                      // Maximum object size (high-order DWORD)
                SHM_SIZE_DIAG,     // Size of shared memory
                (LPCWSTR)memoryName.c_str()       // Name of mapping object
            );

            if (hMapFile == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not create shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            pSharedMemory = (JsonQueue*)MapViewOfFile(
                hMapFile,              // Handle to map object
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                0, 0, SHM_SIZE_DIAG);

            if (pSharedMemory == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not map shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            // Initialize queue header
            memset(pSharedMemory, 0, sizeof(JsonQueue));
            pSharedMemory->header.writeIndex = 0;
            pSharedMemory->header.readIndex = 0;
            pSharedMemory->header.entryCount = 0;
            pSharedMemory->header.maxEntries = (sizeof(pSharedMemory->data) / MAX_JSON_ENTRY_SIZE);
        }
        else {
            // Open existing shared memory
            hMapFile = OpenFileMapping(
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                FALSE,                 // Do not inherit handle
                memoryName.c_str());

            if (hMapFile == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not open shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            pSharedMemory = (JsonQueue*)MapViewOfFile(
                hMapFile,              // Handle to map object
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                0, 0, SHM_SIZE_DIAG);

            if (pSharedMemory == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not map shared memory. Code: " << GetLastError() << std::endl;
                return;
            }
        }
    }

    ~SharedMemoryQueue() {
        if (pSharedMemory) UnmapViewOfFile(pSharedMemory);
        if (hMapFile) CloseHandle(hMapFile);
    }

    int push(const json& entry) {
        if (errorFlag == -1) return -1; // Shared memory error

        if (pSharedMemory->header.entryCount >= pSharedMemory->header.maxEntries) {
            std::cerr << "Queue is full!" << std::endl;
            return -1;
        }

        size_t writeIndex = pSharedMemory->header.writeIndex;
        std::string serializedEntry = entry.dump();

        if (serializedEntry.size() >= MAX_JSON_ENTRY_SIZE) {
            std::cerr << "JSON entry too large (max 256 bytes)." << std::endl;
            return -1;
        }

        memcpy(&pSharedMemory->data[writeIndex * MAX_JSON_ENTRY_SIZE], serializedEntry.c_str(), serializedEntry.size() + 1);
        pSharedMemory->header.writeIndex = (writeIndex + 1) % pSharedMemory->header.maxEntries;
        pSharedMemory->header.entryCount++;
        return 0; // Success
    }

    int pop(json& result) {
        if (errorFlag == -1) return -1; // Shared memory error

        if (pSharedMemory->header.entryCount == 0) {
            std::cerr << "Queue is empty." << std::endl;
            return -1;
        }

        size_t readIndex = pSharedMemory->header.readIndex;
        char buffer[MAX_JSON_ENTRY_SIZE];
        memcpy(buffer, &pSharedMemory->data[readIndex * MAX_JSON_ENTRY_SIZE], MAX_JSON_ENTRY_SIZE);

        pSharedMemory->header.readIndex = (readIndex + 1) % pSharedMemory->header.maxEntries;
        pSharedMemory->header.entryCount--;

        result = json::parse(buffer);
        return 0; // Success
    }

    int hasError() const { return errorFlag; }

private:
    HANDLE hMapFile = NULL;
    JsonQueue* pSharedMemory = nullptr;
    std::wstring memoryName;
    bool isCreator;
    int errorFlag = 0;
};

SharedMemoryQueue* diagQueuep;

atomic <byte>        myData_byte[sizeOfEachType];
atomic <int16_t>     myData_int16[sizeOfEachType];
atomic <int32_t>     myData_int32[sizeOfEachType];
atomic <long long>   myData_longlong[sizeOfEachType];
atomic<float>        myData_float[sizeOfEachType];
atomic<int>          myData_bit[sizeOfEachType];
atomic<uint8_t>      myData_string_data[sizeOfEachType][110];
atomic<int>          myData_string_len[sizeOfEachType];

unordered_map<string, string> tagPath;
unordered_map<string, string> tagPathDefaultHint;
unordered_map<string, opeartion_t> umap_operations;
unordered_map<string, tag_t> umap_tags;
unordered_map<string, int> umapServersConnectionStatus;

// a global instance of std::mutex to protect global variable
std::mutex myMutex;

json myJsonTags;
json myJsonOperations;
HANDLE startEvent, endEvent, ackEvent, hMapFile, hMapFileConfig;
string shmConfigName, childId, shmDiagName;
bool firstStart = true;
byte* sharedData;
byte* sharedDataConfig;
int control = 0;
bool readyToOperate = false;

/// @brief Initializes the mapping of JSON tags and operations for AB PLC.
/// @param myJsonTags JSON object containing tags.
/// @param myJsonOperations JSON object containing operations.
/// @return Status code indicating success or failure.
int abplc_init_umaps_json(json& myJsonTags, json& myJsonOperations);
/// @brief Initializes JSON tags for AB PLC.
/// @param myJsonTags JSON object containing tags.
/// @return Status code indicating success or failure.
int abplc_init_tags_json(json& myJsonTags);

/// @brief Processes JSON files for tags and operations.
/// @param jsonTagsPath Path to the JSON file containing tags.
/// @param jsonOperationsPath Path to the JSON file containing operations.
/// @return Status code indicating success or failure.

int myFunctionJson(string jsonTagsPath, string jsonOperationsPath);
/// @brief Executes a single operation.
/// @param operationKey The key identifying the operation.
/// @return Status code indicating success or failure.
int single_operation(string opeartionKey);

/// @brief Retrieves a value from a tag path string.
/// @param TagPath The full tag path string.
/// @param key The key whose value needs to be retrieved.
/// @return The value associated with the key.
std::string getValueFromTagPathString(const std::string& TagPath, const std::string& key);

/// @brief Synchronizes with the parent process.
void syncWithTheParent();

/// @brief Updates the start state of operations.
void updateOperationsStartState();

/// @brief Updates the existence status of operation tags.
void updateOperationsTagExistance();

/// @brief Monitors the server connections.
/// @param mandatory Flag indicating mandatory reconnection.
void watchServersConnection(int mandatory);

/// @brief Updates the status of server connections.
void updateServersConnctionStatus();

/// @brief Retrieves the current date and time with the time zone.
/// @return A string representing the current date and time with the time zone.
string getCurrentDateTimeTZone() {
    char text[30];
    std::chrono::system_clock::time_point currentTime = std::chrono::system_clock::now(); // you can use auto instead of chrono::system_clock::time_point
    time_t currentTime_t = std::chrono::system_clock::to_time_t(currentTime);

    // Get local time
    struct tm localTime;
    localtime_s(&localTime, &currentTime_t);

    // Format date and time
    strftime(text, sizeof(text), "%Y-%m-%d %H:%M:%S", &localTime);

    // Get UTC time
    struct tm utcTime;
    gmtime_s(&utcTime, &currentTime_t);

    // Calculate timezone offset
    int timezoneOffsetSeconds = static_cast<int>(difftime(mktime(&localTime), mktime(&utcTime)));
    int offsetHours = timezoneOffsetSeconds / 3600;
    int offsetMinutes = std::abs(timezoneOffsetSeconds % 3600) / 60;

    // Create timezone string
    ostringstream timezoneStream;
    timezoneStream << (timezoneOffsetSeconds >= 0 ? '+' : '-')
        << std::setfill('0') << std::setw(2) << std::abs(offsetHours) << ':'
        << std::setfill('0') << std::setw(2) << offsetMinutes;

    return std::string(text) + " " + timezoneStream.str();
}

/// @brief Stores a JSON object in shared memory.
/// @param Buffer The shared memory buffer.
/// @param startIndex The starting index in the buffer.
/// @param jsonObject The JSON object to store.
/// @param maxSize The maximum size of the buffer.
/// @return The number of bytes written.
size_t storeJsonInSharedMemory(byte Buffer[], size_t startIndex, const json& jsonObject, int maxSize) {
    // Serialize JSON to string
    std::string jsonString = jsonObject.dump();
    size_t jsonSize = jsonString.size();

    if (jsonSize >= maxSize) {
        cerr << "storing Json In SharedMemory size is too large" << endl;
        return 0;
    }
    // Write JSON string to shared memory at the specified index
    memcpy(Buffer + startIndex, jsonString.c_str(), jsonSize);

    return jsonSize;
}

/// @brief Updates operations execution control in shared memory.
/// @param sharedData The shared memory data buffer.
/// @param key The operation key identifier.
/// @param executeCommand The command to execute.
/// @return Status code indicating success or failure.
int SHM_updateOperationsExecuteControl(byte sharedData[], string key, string executeCommand) {
    json operationStatusControlJsonFull;
    if (S7_GetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL_SIZE) == 0) {
        string statusJsonString = R"( {"type": "execute", "statuses": {}} )";
        try {
            operationStatusControlJsonFull = json::parse(statusJsonString);
        }
        catch (const json::parse_error& e) {
            std::cerr << "JSON parse error: " << e.what() << std::endl;
        }
    }
    else {
        std::string jsonStringFull(((char*)sharedData) + SHM_DIAG_OP_EXECUTE_CONTROL, S7_GetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL_SIZE));
        try {
            operationStatusControlJsonFull = json::parse(jsonStringFull);
        }
        catch (const json::parse_error& e) {
            std::cerr << "JSON parse error: " << e.what() << std::endl;
        }
    }

    json statusJson;
    statusJson[key]["execute_command"] = executeCommand;
    statusJson[key]["done"] = false;


    operationStatusControlJsonFull["statuses"].update(statusJson, true);
    int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL, operationStatusControlJsonFull, SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE);
    if (size) {
        S7_SetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL_SIZE, size);
    }
    return size;
}

/// @brief Initializes operations execution control in shared memory.
/// @param sharedData The shared memory data buffer.
/// @param key The operation key identifier.
/// @param executeCommand The command to execute.
/// @return Status code indicating success or failure.
int SHM_initOperationsExecuteControl(byte sharedData[], string key, string executeCommand) {
    json operationStatusControlJsonFull;
    if (S7_GetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL_SIZE) == 0) {
        string statusJsonString = R"( {"type": "execute", "statuses": {}} )";
        try {
            operationStatusControlJsonFull = json::parse(statusJsonString);
        }
        catch (const json::parse_error& e) {
            std::cerr << "JSON parse error: " << e.what() << std::endl;
        }
    }
    else {
        std::string jsonStringFull(((char*)sharedData) + SHM_DIAG_OP_EXECUTE_CONTROL, S7_GetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL_SIZE));
        try {
            operationStatusControlJsonFull = json::parse(jsonStringFull);
        }
        catch (const json::parse_error& e) {
            std::cerr << "JSON parse error: " << e.what() << std::endl;
        }
    }

    json statusJson;
    statusJson[key]["execute_command"] = executeCommand;
    statusJson[key]["done"] = true;


    operationStatusControlJsonFull["statuses"].update(statusJson, true);
    int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL, operationStatusControlJsonFull, SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE);
    if (size) {
        S7_SetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL_SIZE, size);
    }
    return size;
}

/// @brief Updates server status control information in shared memory.
/// @param sharedData The shared memory data buffer.
/// @param key The server key identifier.
/// @param connectionControl Connection control status.
/// @param autoReconnect Auto-reconnect flag.
/// @param autoReconnectChangeState Whether to change the auto-reconnect state.
/// @return Status code indicating success or failure.
int SHM_updateServersStatusControl(byte sharedData[], string key, string connectionControl, bool autoReconnect, bool autoReconnectChangeState) {
    json serverStatusControlJsonFull;
    if (S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE) == 0) {
        string statusJsonString = R"( {"type": "connectionStatusControl", "statuses": {}} )";
        try {
            serverStatusControlJsonFull = json::parse(statusJsonString);
        }
        catch (const json::parse_error& e) {
            std::cerr << "JSON parse error: " << e.what() << std::endl;
        }
    }
    else {
        std::string jsonStringFull(((char*)sharedData) + SHM_DIAG_CONN_CONTROL, S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE));
        try {
            serverStatusControlJsonFull = json::parse(jsonStringFull);
        }
        catch (const json::parse_error& e) {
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
    int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_CONN_CONTROL, serverStatusControlJsonFull, SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
    if (size) {
        S7_SetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE, size);
    }
    return size;
}

/// @brief Initializes server status control information in shared memory.
/// @param sharedData The shared memory data buffer.
/// @param key The server key identifier.
/// @param connectionControl Connection control status.
/// @param autoReconnect Auto-reconnect flag.
/// @param autoReconnectChangeState Whether to change the auto-reconnect state.
/// @return Status code indicating success or failure.
int SHM_initServersStatusControl(byte sharedData[], string key, string connectionControl, bool autoReconnect, bool autoReconnectChangeState) {
    json serverStatusControlJsonFull;
    if (S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE) == 0) {
        string statusJsonString = R"( {"type": "connectionStatusControl", "statuses": {}} )";
        try {
            serverStatusControlJsonFull = json::parse(statusJsonString);
        }
        catch (const json::parse_error& e) {
            std::cerr << "JSON parse error: " << e.what() << std::endl;
        }
    }
    else {
        std::string jsonStringFull(((char*)sharedData) + SHM_DIAG_CONN_CONTROL, S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE));
        try {
            serverStatusControlJsonFull = json::parse(jsonStringFull);
        }
        catch (const json::parse_error& e) {
            std::cerr << "JSON parse error: " << e.what() << std::endl;
        }
    }

    json statusJson;
    if (!autoReconnectChangeState) {
        statusJson[key]["connect_control"] = connectionControl;
        statusJson[key]["done"] = true;
    }
    else {
        statusJson[key]["auto_reconnect"] = autoReconnect;
    }
    serverStatusControlJsonFull["statuses"].update(statusJson, true);
    int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_CONN_CONTROL, serverStatusControlJsonFull, SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
    if (size) {
        S7_SetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE, size);
    }
    return size;
}

/// @brief Updates execution count for operations in shared memory.
/// @param sharedData The shared memory data buffer.
/// @param key The operation key identifier.
/// @param executionCount The new execution count.
/// @return Status code indicating success or failure.
int SHM_updateOperationsExecuteCount(byte sharedData[], string key, int executionCount) {
    json operationsExecuteCountJsonFull;
    if (S7_GetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_COUNT_SIZE) == 0) {
        string statusJsonString = R"( {"type": "operationsExecuteCount", "statuses": {}} )";
        try {
            operationsExecuteCountJsonFull = json::parse(statusJsonString);
        }
        catch (const json::parse_error& e) {
            std::cerr << "JSON parse error: " << e.what() << std::endl;
        }
    }
    else {
        std::string jsonStringFull(((char*)sharedData) + SHM_DIAG_OP_EXECUTE_COUNT, S7_GetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_COUNT_SIZE));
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
    int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_OP_EXECUTE_COUNT, operationsExecuteCountJsonFull, SHM_DIAG_OP_EXECUTE_COUNT_MAX_SIZE);
    if (size) {
        S7_SetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_COUNT_SIZE, size);
    }
    return size;
}

/// @brief Logs diagnostic information in JSON format.
/// @param diagObject The diagnostic object as a JSON string.
/// @param diagEvent The diagnostic event details.
void diagLogJson(const std::string& diagObject, const std::string& diagEvent) {

    // Create a JSON entry for the log.
    json logEntry;
    logEntry["object"] = diagObject;
    logEntry["event"] = diagEvent;
    logEntry["date_and_time"] = getCurrentDateTimeTZone();

    // Push the log entry to the diagnostic queue.
    int result = 0;
    result = diagQueuep->push(logEntry);

    // If pushing to the queue fails, print an error and roll back the incremented count.
    if (result != 0) {
        cerr << "Error Pushing Diagnostic Entry to Shared Memory (Diag) !";
        return;
    }
}

/// @brief Start client single operations for AB PLC.
/// @param opeartionKey The operation key identifier.
/// @return Status code indicating success or failure.
int single_operation(string opeartionKey)
{
    //opeartion_t opeartion = umap_operations[opeartionKey];
    int rc = 0;
    int element_size = stoi(getValueFromTagPathString(umap_tags[umap_operations[opeartionKey].tag_name].path, "elem_size"));
    int element_count = stoi(getValueFromTagPathString(umap_tags[umap_operations[opeartionKey].tag_name].path, "elem_count"));
    string type = getValueFromTagPathString(umap_tags[umap_operations[opeartionKey].tag_name].path, "type");
    switch (umap_operations[opeartionKey].operation_type)
    {
    case READ:
        /* get the data */
        rc = plc_tag_read(umap_tags[umap_operations[opeartionKey].tag_name].tag, umap_operations[opeartionKey].timout_ms);
        if (rc != PLCTAG_STATUS_OK) {
            fprintf(stderr, "ERROR:tag:%s Unable to read the data! Got error code %d: %s\n", umap_operations[opeartionKey].tag_name.c_str(), rc, plc_tag_decode_error(rc));
            diagLogJson(opeartionKey, "ERROR:tag: " + umap_operations[opeartionKey].tag_name + " Unable to read the data!Got error code " + to_string(rc) + " : " + plc_tag_decode_error(rc));
            

            if (umapServersConnectionStatus[umap_operations[opeartionKey].tag_name] == CONNECTED) {
                umapServersConnectionStatus[umap_operations[opeartionKey].tag_name] = LOST_CONNECTION;

            }
            else if (umapServersConnectionStatus[umap_operations[opeartionKey].tag_name] == CONNECTING) {
                umapServersConnectionStatus[umap_operations[opeartionKey].tag_name] = NOT_CONNECTED;
            }
            //plc_tag_destroy(umap_tags[umap_operations[opeartionKey].tag_name].tag);
            //umap_tags.erase(umap_operations[opeartionKey].tag_name);
            return -1;
        }
        umap_operations[opeartionKey].operation_execute_count += 1;
        SHM_updateOperationsExecuteCount(sharedData, opeartionKey, umap_operations[opeartionKey].operation_execute_count);
        if (umapServersConnectionStatus[umap_operations[opeartionKey].tag_name] == CONNECTING) {
            umapServersConnectionStatus[umap_operations[opeartionKey].tag_name] = CONNECTED;
        }
        switch (element_size)
        {
        case 4: //DATA_TYPE_DINT or DATA_TYPE_REAL

            if (type == "DINT") {
                for (int i = 0; i < element_count; i++) {
                    myData_int32[umap_operations[opeartionKey].myData_index + i].store(plc_tag_get_int32(umap_tags[umap_operations[opeartionKey].tag_name].tag, (i * element_size)));
                }
            }
            else if (type == "REAL") {
                for (int i = 0; i < element_count; i++) {
                    myData_float[umap_operations[opeartionKey].myData_index + i].store(plc_tag_get_float32(umap_tags[umap_operations[opeartionKey].tag_name].tag, (i * element_size)));
                }
            }
            break;
        case DATA_TYPE_INT:
            for (int i = 0; i < element_count; i++) {
                //fprintf(stderr, "data[%d]=%d\n", i, plc_tag_get_int32(tag, (i * stoi(tagPath["elem_size"]))));
                myData_int16[umap_operations[opeartionKey].myData_index + i].store(plc_tag_get_int16(umap_tags[umap_operations[opeartionKey].tag_name].tag, (i * element_size)));
            }
            break;
        case DATA_TYPE_LONGLONG:
            for (int i = 0; i < element_count; i++) {
                //fprintf(stderr, "data[%d]=%d\n", i, plc_tag_get_int32(tag, (i * stoi(tagPath["elem_size"]))));
                myData_longlong[umap_operations[opeartionKey].myData_index + i].store(plc_tag_get_int64(umap_tags[umap_operations[opeartionKey].tag_name].tag, (i * element_size)));
            }
            break;
        case 1: //DATA_TYPE_BIT or DATA_TYPE_SINT
            if (type == "BOOL") {
                for (int i = 0; i < element_count; i++) {
                    //fprintf(stderr, "data[%d]=%d\n", i, plc_tag_get_bit(tag, (i * stoi(tagPath["elem_size"]))));
                    myData_bit[umap_operations[opeartionKey].myData_index + i].store(plc_tag_get_bit(umap_tags[umap_operations[opeartionKey].tag_name].tag, (i * element_size)));
                }
            }
            else if (type == "SINT") {
                for (int i = 0; i < element_count; i++) {
                    //fprintf(stderr, "data[%d]=%d\n", i, plc_tag_get_int32(tag, (i * stoi(tagPath["elem_size"]))));
                    myData_byte[umap_operations[opeartionKey].myData_index + i].store(plc_tag_get_uint8(umap_tags[umap_operations[opeartionKey].tag_name].tag, (i * element_size)));
                }
            }

            break;
        case DATA_TYPE_STRING:
            for (int i = 0; i < element_count; i++) {

                std::string result;
                // Set the LEN field (first 4 bytes in the STRING structure)
                int string_length = plc_tag_get_int32(umap_tags[umap_operations[opeartionKey].tag_name].tag, 0);
                myData_string_len[umap_operations[opeartionKey].myData_index + i].store(string_length);


                // Set the DATA array (starting from offset 2)
                for (int j = 0; j < string_length; j++) {
                    char ch = static_cast<char>(plc_tag_get_uint8(umap_tags[umap_operations[opeartionKey].tag_name].tag, 4 + j));
                    result += ch;
                    myData_string_data[umap_operations[opeartionKey].myData_index + i][j].store(ch);
                }

            }
            break;
        default:
            break;
        }

        break;
    case WRITE:

        switch (element_size)
        {
        case DATA_TYPE_INT:
            for (int i = 0; i < element_count; i++) {
                plc_tag_set_int16(umap_tags[umap_operations[opeartionKey].tag_name].tag, (i * element_size), myData_int16[umap_operations[opeartionKey].myData_index + i].load());
            }
            break;
        case DATA_TYPE_LONGLONG:
            for (int i = 0; i < element_count; i++) {
                plc_tag_set_int64(umap_tags[umap_operations[opeartionKey].tag_name].tag, (i * element_size), myData_longlong[umap_operations[opeartionKey].myData_index + i].load());
            }
            break;
        case 4: //DATA_TYPE_DINT or DATA_TYPE_REAL
            if (type == "DINT"){
                for (int i = 0; i < element_count; i++) {
                    plc_tag_set_int32(umap_tags[umap_operations[opeartionKey].tag_name].tag, (i * element_size), myData_int32[umap_operations[opeartionKey].myData_index + i].load());
                }
            }else if(type == "REAL") {
                for (int i = 0; i < element_count; i++) {
                    plc_tag_set_float32(umap_tags[umap_operations[opeartionKey].tag_name].tag, (i * element_size), myData_float[umap_operations[opeartionKey].myData_index + i].load());
                }
            }
            break;
        case 1: //DATA_TYPE_BIT or DATA_TYPE_SINT
            if (type == "BOOL") {
                for (int i = 0; i < element_count; i++) {
                    plc_tag_set_bit(umap_tags[umap_operations[opeartionKey].tag_name].tag, 0 + (i * element_size), myData_bit[umap_operations[opeartionKey].myData_index + i].load());
                    plc_tag_set_bit(umap_tags[umap_operations[opeartionKey].tag_name].tag, 1 + (i * element_size), myData_bit[umap_operations[opeartionKey].myData_index + i].load());
                    plc_tag_set_bit(umap_tags[umap_operations[opeartionKey].tag_name].tag, 2 + (i * element_size), myData_bit[umap_operations[opeartionKey].myData_index + i].load());
                    plc_tag_set_bit(umap_tags[umap_operations[opeartionKey].tag_name].tag, 3 + (i * element_size), myData_bit[umap_operations[opeartionKey].myData_index + i].load());
                    plc_tag_set_bit(umap_tags[umap_operations[opeartionKey].tag_name].tag, 4 + (i * element_size), myData_bit[umap_operations[opeartionKey].myData_index + i].load());
                    plc_tag_set_bit(umap_tags[umap_operations[opeartionKey].tag_name].tag, 5 + (i * element_size), myData_bit[umap_operations[opeartionKey].myData_index + i].load());
                    plc_tag_set_bit(umap_tags[umap_operations[opeartionKey].tag_name].tag, 6 + (i * element_size), myData_bit[umap_operations[opeartionKey].myData_index + i].load());
                    plc_tag_set_bit(umap_tags[umap_operations[opeartionKey].tag_name].tag, 7 + (i * element_size), myData_bit[umap_operations[opeartionKey].myData_index + i].load());
                }
            }
            else if (type == "SINT") {
                for (int i = 0; i < element_count; i++) {
                    plc_tag_set_uint8(umap_tags[umap_operations[opeartionKey].tag_name].tag, (i * element_size), myData_byte[umap_operations[opeartionKey].myData_index + i].load());
                }
            }

            break;
        case DATA_TYPE_STRING:
            for (int i = 0; i < element_count; i++) {

                int string_length = myData_string_len[umap_operations[opeartionKey].myData_index + i].load();

                // Set the LEN field (first 2 bytes in the STRING structure)
                plc_tag_set_int32(umap_tags[umap_operations[opeartionKey].tag_name].tag, 0, string_length);

                // Set the DATA array (starting from offset 2)
                for (int j = 0; j < string_length; j++) {
                    plc_tag_set_uint8(umap_tags[umap_operations[opeartionKey].tag_name].tag, 4 + j, myData_string_data[umap_operations[opeartionKey].myData_index + i][j].load());
                }

            }
            break;
        default:
            break;
        }
        rc = plc_tag_write(umap_tags[umap_operations[opeartionKey].tag_name].tag, umap_operations[opeartionKey].timout_ms);
        //std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        if (rc != PLCTAG_STATUS_OK) {
            fprintf(stderr, "ERROR:tag:%s Unable to write the data! Got error code %d: %s\n", umap_operations[opeartionKey].tag_name.c_str(), rc, plc_tag_decode_error(rc));
            diagLogJson(opeartionKey, "ERROR:tag: " + umap_operations[opeartionKey].tag_name + " Unable to write the data!Got error code " + to_string(rc) + " : " + plc_tag_decode_error(rc));

            if (umapServersConnectionStatus[umap_operations[opeartionKey].tag_name] == CONNECTED) {
                umapServersConnectionStatus[umap_operations[opeartionKey].tag_name] = LOST_CONNECTION;

            }
            else if (umapServersConnectionStatus[umap_operations[opeartionKey].tag_name] == CONNECTING) {
                umapServersConnectionStatus[umap_operations[opeartionKey].tag_name] = NOT_CONNECTED;
            }
            //plc_tag_destroy(umap_tags[umap_operations[opeartionKey].tag_name].tag);
            //umap_tags.erase(umap_operations[opeartionKey].tag_name);
            return -1;
        }
        if (umapServersConnectionStatus[umap_operations[opeartionKey].tag_name] == CONNECTING) {
            umapServersConnectionStatus[umap_operations[opeartionKey].tag_name] = CONNECTED;
        }
        umap_operations[opeartionKey].operation_execute_count += 1;
        SHM_updateOperationsExecuteCount(sharedData, opeartionKey, umap_operations[opeartionKey].operation_execute_count);

        break;
    default:
        break;
    }
    return 0;
}

/// @brief Executes all operations for AB PLC.
/// @return Status code indicating success or failure.
int abplc_all_operations() {
    int returnVal = 0;
    for (const auto& operation : umap_operations) {
        if (!(operation.second.operation_start)) {
            continue;
        }
        if (umapServersConnectionStatus[operation.second.tag_name] == NOT_CONNECTED || umapServersConnectionStatus[operation.second.tag_name] == LOST_CONNECTION) {
            continue;
        }
        if (single_operation(operation.first) == -1) { returnVal = -1; }
    }
    return returnVal;
}

/// @brief Getting a value from full path of libplctag for AB PLC.
/// @param TagPath full path of libplctag.
/// @param key The key that will get its value.
/// @return Value of the key from the full path of libplctag for AB PLC.
std::string getValueFromTagPathString(const std::string& TagPath, const std::string& key) {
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

/// @brief Initializes client operations for AB PLC.
/// @param key The operation key identifier.
/// @return Status code indicating success or failure.
int abplc_init_umaps_json(json& myJsonTags, json& myJsonOperations)
{

    for (json::iterator it = myJsonTags.begin(); it != myJsonTags.end(); ++it) {
        if ((*it)["tag"]["full_tag_name"]["enable"] == true) {
            umap_tags[it.key()].path = "protocol=" + string((*it)["protocol"])
                + "&gateway=" + string((*it)["ip"])
                + "&path=" + string((*it)["cpu_path"]["backplane"]) + "," + string((*it)["cpu_path"]["slot"])
                + "&cpu=" + string((*it)["cpu_type"])
                + "&name=" + string((*it)["tag"]["full_tag_name"]["tag_name"])
                + "&elem_size=" + string((*it)["element_size"])
                + "&type=" + string((*it)["type"])
                + "&elem_count=" + string((*it)["element_count"]);
            umap_tags[it.key()].creating_timout_ms = (*it)["creating_timout_ms"];
            umap_tags[it.key()].mandatory = (*it)["mandatory"];
            umap_tags[it.key()].auto_reconnect = (*it)["auto_reconnect"];
        }
        else {
            umap_tags[it.key()].path = "protocol=" + string((*it)["protocol"])
                + "&gateway=" + string((*it)["ip"])
                + "&path=" + string((*it)["cpu_path"]["backplane"]) + "," + string((*it)["cpu_path"]["slot"])
                + "&cpu=" + string((*it)["cpu_type"])
                + "&name=" + string((*it)["tag"]["location"]) + ":" + string((*it)["tag"]["slot"]) + ":" + string((*it)["tag"]["type"]) + "." + string((*it)["tag"]["array_name"]) + "[" + string((*it)["tag"]["array_index"]) + "]"
                + "&elem_size=" + string((*it)["element_size"])
                + "&type=" + string((*it)["type"])
                + "&elem_count=" + string((*it)["element_count"]);
            umap_tags[it.key()].creating_timout_ms = (*it)["creating_timout_ms"];
            umap_tags[it.key()].mandatory = (*it)["mandatory"];
            umap_tags[it.key()].auto_reconnect = (*it)["auto_reconnect"];

        }
    }


    for (json::iterator it = myJsonOperations.begin(); it != myJsonOperations.end(); ++it) {

        umap_operations[it.key()].tag_name = (*it)["tag_name"];
        umap_operations[it.key()].operation_type = (*it)["operation_type"];
        umap_operations[it.key()].operation_mode = (*it)["operation_mode"];
        umap_operations[it.key()].myData_index = (*it)["myData_index"];
        umap_operations[it.key()].timout_ms = (*it)["timout_ms"];
        umap_operations[it.key()].cyclic_time = (*it)["cyclic_time"];
        umap_operations[it.key()].on_change_bool_index = (*it)["on_change_bool_index"];
        umap_operations[it.key()].on_write_new_value = (*it)["on_write_new_value"];
        umap_operations[it.key()].data_size = stoi(getValueFromTagPathString(umap_tags[(*it)["tag_name"]].path, "elem_size"));
        umap_operations[it.key()].no_of_addresses = stoi(getValueFromTagPathString(umap_tags[(*it)["tag_name"]].path, "elem_count"));
    }
    return 0;
}

/// @brief Initializes tags JSON configuration for AB PLC.
/// @param tags JSON object containing tags.
int abplc_init_tags_json(json& myJsonTags)
{
    int rc = 0;
    for (json::iterator it = myJsonTags.begin(); it != myJsonTags.end(); ++it) {

        umap_tags[it.key()].tag = plc_tag_create(umap_tags[it.key()].path.c_str()
            , umap_tags[it.key()].creating_timout_ms);

        /* everything OK? */
        if (umap_tags[it.key()].tag < 0) {
            fprintf(stderr, "ERROR %s: Could not create tag:%s!\n", plc_tag_decode_error(umap_tags[it.key()].tag), it.key().c_str());
            diagLogJson(it.key(), "TAG ERROR "+ string(plc_tag_decode_error(umap_tags[it.key()].tag)) +" : Could not create tag : " + it.key());

            umap_tags.erase(it.key());
            //system("pause");
            continue;
        }

        if ((rc = plc_tag_status(umap_tags[it.key()].tag)) != PLCTAG_STATUS_OK) {
            fprintf(stderr, "Error setting up tag:%s internal state. Error %s\n", it.key().c_str(), plc_tag_decode_error(rc));
            diagLogJson(it.key(), "TAG ERROR: setting up tag: "+ it.key() +"internal state.Error: "+ string(plc_tag_decode_error(rc)));
            plc_tag_destroy(umap_tags[it.key()].tag);
            umap_tags.erase(it.key());
            //system("pause");
            continue;
        }
        umapServersConnectionStatus.insert({ it.key(), NOT_CONNECTED });
        int size = SHM_initServersStatusControl(sharedData, it.key(), "disconnect", false, false); // init the status control in shared memory
        size |= SHM_updateServersStatusControl(sharedData, it.key(), "connect", false, false); // as initial state be connect
        size |= SHM_initServersStatusControl(sharedData, it.key(), "", umap_tags[it.key()].auto_reconnect, true);
        if (!size) {
            return -1;
        }

    }

    if (umap_tags.empty()) {
        cerr << "There is no tag is valid to operate with" << endl;
        diagLogJson("Tags Error", "There is no tag is valid to operate with !");
        sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] = PROCESS_CONTROL_STOP;
        //system("pause");
        //exit(1);
        return -1;
    }
}

/// @brief Initializes operation JSON configuration for AB PLC.
/// @param key for operation to initalize its parameters and umap.
/// @return Status code indicating success or failure.
int abplc_client_init_operation(string key) {
    int size = SHM_initOperationsExecuteControl(sharedData, key, "no_change");
    size |= SHM_updateOperationsExecuteCount(sharedData, key, 0);
    if (!size) {
        return -1;
    }
}

/// @brief Initializes operations JSON configuration for AB PLC.
/// @param operations JSON object containing operations.
void abplc_init_operations_json(json& operations) {
    for (json::iterator it = operations.begin(); it != operations.end(); ++it) {
        abplc_client_init_operation(it.key());  // Initialize server
    }
}

/// @brief Reconnects lost connection servers.
/// @param mandatory Flag indicating mandatory reconnection.
void reconnect_lost_connection_servers(int mandatory) {
    // Iterate over all servers' connection statuses
    std::string jsonStringFull;
    json serverStatusControlJsonFull;
    if (S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE) == 0) {
        for (const auto& key_conStatus : umapServersConnectionStatus) {
            // Reconnect servers with lost connection and mandatory flag
            if ((key_conStatus.second == LOST_CONNECTION) && ((mandatory == umap_tags[key_conStatus.first].mandatory) || (mandatory == ALL_SERVERS))) {
                umapServersConnectionStatus[key_conStatus.first] = CONNECTING;  // Reconnect server
            }
        }
        return;  // Return number of failed reconnections
    }
    jsonStringFull.assign(((char*)sharedData) + SHM_DIAG_CONN_CONTROL, S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE));
    try {
        serverStatusControlJsonFull = json::parse(jsonStringFull);
    }
    catch (const json::parse_error& e) {
        std::cerr << "JSON parse error: " << e.what() << std::endl;
    }

    for (const auto& key_conStatus : umapServersConnectionStatus) {
        if (!serverStatusControlJsonFull["statuses"][key_conStatus.first]["auto_reconnect"]) {
            continue;
        }
        // Reconnect servers with lost connection and mandatory flag
        if ((key_conStatus.second == LOST_CONNECTION) && ((mandatory == umap_tags[key_conStatus.first].mandatory) || (mandatory == ALL_SERVERS))) {
            umapServersConnectionStatus[key_conStatus.first] = CONNECTING;  // Reconnect server
        }
    }
    return;  // Return number of failed reconnections
}

/// @brief Disconnects servers using JSON configuration.
/// @param servers JSON object containing server configurations.
void disconnect_servers_json(json& servers) {
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        umapServersConnectionStatus[it.key()] = NOT_CONNECTED;  // Disconnect server
    }
}

/// @brief Reconnects disconnected servers.
/// @param mandatory Flag indicating mandatory reconnection.
void reconnect_disconnected_servers(int mandatory) {
    // Iterate over all servers' connection statuses
    std::string jsonStringFull;
    json serverStatusControlJsonFull;
    if (S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE) == 0) {
        for (const auto& key_conStatus : umapServersConnectionStatus) {
            // Reconnect servers with lost connection and mandatory flag
            if ((key_conStatus.second == NOT_CONNECTED) && ((mandatory == umap_tags[key_conStatus.first].mandatory) || (mandatory == ALL_SERVERS))) {
                umapServersConnectionStatus[key_conStatus.first] = CONNECTING;  // Reconnect server
            }
        }
        return;  // Return number of failed reconnections
    }
    jsonStringFull.assign(((char*)sharedData) + SHM_DIAG_CONN_CONTROL, S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE));
    try {
        serverStatusControlJsonFull = json::parse(jsonStringFull);
    }
    catch (const json::parse_error& e) {
        std::cerr << "JSON parse error: " << e.what() << std::endl;
    }

    for (const auto& key_conStatus : umapServersConnectionStatus) {
        if (!serverStatusControlJsonFull["statuses"][key_conStatus.first]["auto_reconnect"]) {
            continue;
        }
        // Reconnect servers that are not connected and mandatory flag
        if ((key_conStatus.second == NOT_CONNECTED) && ((mandatory == umap_tags[key_conStatus.first].mandatory) || (mandatory == ALL_SERVERS))) {
            umapServersConnectionStatus[key_conStatus.first] = CONNECTING;  // Reconnect server
        }
    }
    return;  // Return number of failed reconnections
}

/// @brief Retrieves the current date and time.
/// @return A string representing the current date and time.
std::string getCurrentDateTime() {
    char text[30];
    chrono::system_clock::time_point currentTime = std::chrono::system_clock::now(); // you can use auto instead of chrono::system_clock::time_point
    time_t currentTime_t = std::chrono::system_clock::to_time_t(currentTime);
    ctime_s(text, sizeof(text), &currentTime_t);
    text[strlen(text) - 1] = 0;
    return std::string(text);
}

/// @brief Logs a new action in JSON format.
/// @param title The title of the action.
/// @param description The description of the action.
void logNewActionJson(const std::string& title, const std::string& description) {

    long tempCount = 0;
    S7_SetDIntAt(sharedData, SHM_DIAG_COUNT_INDEX, tempCount);

    json logEntry;
    logEntry["no"] = tempCount;
    logEntry["title"] = title;
    logEntry["description"] = description;
    logEntry["date_and_time"] = getCurrentDateTime();


    int result=0;
    result = diagQueuep->push(logEntry);
    if (result != 0) {
        cerr << "Error Pushing Diagnostic Entry to Shared Memory (Diag) !";
        return;
    }

}

/// @brief Removes tags for AB PLC.
/// @return Status code indicating success or failure.
int abplc_remove_tags() {
    for (const auto& tag : umap_tags) {
        plc_tag_destroy(tag.second.tag);
    }
    return 0;
}

/// @brief Performs diagnostic checks on server connection control.
void diag_servers_connection_control() {
    if (S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE) != 0) {
        std::string jsonStringFull;
        json serverStatusControlJsonFull;
        jsonStringFull.assign(((char*)sharedData) + SHM_DIAG_CONN_CONTROL, S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE));
        try {
            serverStatusControlJsonFull = json::parse(jsonStringFull);
        }
        catch (const json::parse_error& e) {
            std::cerr << "JSON parse error: " << e.what() << std::endl;
        }

        for (const auto& key_conStatus : umapServersConnectionStatus) {
            if (serverStatusControlJsonFull["statuses"][key_conStatus.first]["done"]) {
                continue;
            }
            if (serverStatusControlJsonFull["statuses"][key_conStatus.first]["connect_control"] == "connect") {
                serverStatusControlJsonFull["statuses"][key_conStatus.first]["done"] = true;
                int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_CONN_CONTROL, serverStatusControlJsonFull, SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
                if (size) {
                    S7_SetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE, size);
                }
                umapServersConnectionStatus[key_conStatus.first] = CONNECTING;  // Reconnect server
            }
            else if (serverStatusControlJsonFull["statuses"][key_conStatus.first]["connect_control"] == "disconnect") {
                serverStatusControlJsonFull["statuses"][key_conStatus.first]["done"] = true;
                int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_CONN_CONTROL, serverStatusControlJsonFull, SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
                if (size) {
                    S7_SetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE, size);
                }
                umapServersConnectionStatus[key_conStatus.first] = NOT_CONNECTED;  // Reconnect server
            }

        }
    }

}

/// @brief Performs diagnostic checks on operations execution control.
void diag_operations_execution_control() {
    if (S7_GetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL_SIZE) != 0) {
        std::string jsonStringFull;
        json serverStatusControlJsonFull;
        jsonStringFull.assign(((char*)sharedData) + SHM_DIAG_OP_EXECUTE_CONTROL, S7_GetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL_SIZE));
        try {
            serverStatusControlJsonFull = json::parse(jsonStringFull);
        }
        catch (const json::parse_error& e) {
            std::cerr << "JSON parse error: " << e.what() << std::endl;
        }

        for (const auto& key_operation : umap_operations) {
            if (serverStatusControlJsonFull["statuses"][key_operation.first]["done"]) {
                continue;
            }
            if (serverStatusControlJsonFull["statuses"][key_operation.first]["execute_command"] == "execute_once") {
                serverStatusControlJsonFull["statuses"][key_operation.first]["done"] = true;
                int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL, serverStatusControlJsonFull, SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE);
                if (size) {
                    S7_SetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL_SIZE, size);
                }
                umap_operations[key_operation.first].operation_start = 1;
                if (umap_operations[key_operation.first].operation_mode == MODE_REPEAT_CYCLIC) {
                    umap_operations[key_operation.first].current_time = std::chrono::high_resolution_clock::now();
                }
            }
            else {}

        }
    }
}
