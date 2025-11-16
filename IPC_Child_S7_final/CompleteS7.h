#ifndef COMPLETE_S7_H
#define COMPLETE_S7_H
#include <iostream>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <map>
#include <unordered_map>
#include <string>
#include <regex>
#include <future>
#include <chrono>
#include "S7/snap7.h"
#include "S7/s7.h"
#include <Windows.h>
#include <bitset>
#include <fstream>
#include "../Dependencies/nlohmann/json.hpp"

#include <sstream>

#define S1_OFFSET 0
#define S2_OFFSET 100
#define S3_OFFSET 200

#define READ       0
#define WRITE      1
#define READ_WRITE 2

#define Q          0
#define I          1
#define M          2
#define DB         3

#define MANDATORY          true
#define NON_MANDATORY      false
#define ALL_SERVERS        10

#define CONNECTED          0
#define NOT_CONNECTED      1
#define LOST_CONNECTION    2

#define PLC_BOOLEAN_SIZE    1
#define PLC_BYTE_SIZE       1
#define PLC_INT_SIZE        2
#define PLC_DINT_SIZE       4 // for plc ==> REAL and DINT
#define PLC_UINT_SIZE       2

#define PLC_DATA_TYPE_BOOLEAN    0 //s7_uint8_myData
#define PLC_DATA_TYPE_BYTE       1 //s7_uint8_myData
#define PLC_DATA_TYPE_INT        2 //s7_int16_myData
#define PLC_DATA_TYPE_DINT       3 //s7_uint32_myData
#define PLC_DATA_TYPE_UINT       4 //s7_uint16_myData
#define PLC_DATA_TYPE_REAL       5 //s7_float_myData

// operation modes 
#define MODE_REPEAT_CONTINUOUS      0 
#define MODE_REPEAT_CYCLIC          1
#define MODE_SYNC_WITH_PARENT       2
#define ERROR_MASTER_LOST_CONNECTION 599878
#define ERROR_TIMEOUT_CONNECTION     599884

#define SHM_VALUE_START_INDEX                           10
#define SHM_DIAG_ALL_SERVERS_INDEX                      4050
#define SHM_DIAG_CONN_SERVERS_INDEX                     4054
#define SHM_DIAG_DISCONN_SERVERS_INDEX                  4058
#define SHM_DIAG_LOST_CONN_SERVERS_INDEX                4062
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

using namespace std;
using json = nlohmann::json;

typedef struct s7_server_config {
    const char* server_name;
    const char* ip;
    int rack;
    int slot;
    bool mandatory;
    bool auto_reconnect;
}s7_server_config_t;
typedef struct s7_server_data_operation{
    //user parameters
    string server_key; //(key of umapServerConfig "the same as umapServers key")
    int db_number;
    int start_address;
    int data_size;
    int no_of_addresses;
    int operation_type; // READ WRITE READ_WRITE
    int s7_myData_index;
    int s7_server_area_type; //m - q - i - db
    bool on_write_new_value; // 0 => always do the operation, 1 => start only if the value to be written is a new value 
    int operation_mode;         // MODE_REPEAT_CONTINUOUS - MODE_REPEAT_CYCLIC - MODE_SYNC_WITH_PARENT
    long long cyclic_time;            // at operation_mode == MODE_REPEAT_CYCLIC in ms
    int on_change_bool_index;   // at operation_mode == MODE_SYNC_WITH_PARENT ==> work in case of rising edge and the index is the index of the bit at the shared memory (ex.19 is the 3rd byte bit no.4)
    //working parameters
    std::chrono::time_point<std::chrono::high_resolution_clock> current_time = std::chrono::high_resolution_clock::now();  // at operation_mode == MODE_REPEAT_CYCLIC // to store the time point to be start from (from std::chrono::time_point<std::chrono::high_resolution_clock>)
    bool on_change_bool_value = 0;               // at operation_mode == MODE_SYNC_WITH_PARENT // to store the old flag value
    union Current_Value {
        int32_t type_int32_t = 0;           // at on_write_new_value = 1 // tot store the current value to be writen
        uint16_t type_uint16_t;         // at on_write_new_value = 1 // tot store the current value to be writen
        int16_t type_int16_t;           // at on_write_new_value = 1 // tot store the current value to be writen
        uint8_t type_uint8_t;           // at on_write_new_value = 1 // tot store the current value to be writen
        float type_float;               // at on_write_new_value = 1 // tot store the current value to be writen
    }current_value[100];
    bool operation_start = 1;                    // 1 => start, 0 => stop
    int operation_execute_count = 0;                   
}s7_server_data_operation_t;

const wchar_t* SHM_NAME;
const wchar_t* S7_EVENT_START;
const wchar_t* S7_EVENT_END;
const wchar_t* S7_EVENT_ACK;

const size_t SHM_SIZE = 1024 * 1024 * 10; // 10 MB
const size_t SHM_SIZE_CONFIG = 1024 * 1024; // 1 MB
const size_t SHM_SIZE_DIAG = 1024 * 1024; // 1 MB
const size_t MAX_JSON_ENTRY_SIZE = 1024;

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

// a global instance of std::mutex to protect global variable
std::mutex myMutex;
const size_t sizeOfEachType = 1000;
atomic<int32_t> s7_int32_myData[sizeOfEachType];
atomic<uint16_t> s7_uint16_myData[sizeOfEachType];
atomic<int16_t>  s7_int16_myData[sizeOfEachType];
atomic<uint8_t>  s7_uint8_myData[sizeOfEachType];
atomic<float>    s7_float_myData[sizeOfEachType];
unordered_map<string, s7_server_config_t> s7_umapServerConfig;
unordered_map<string, s7_server_data_operation_t> s7_umapServerOperation;
unordered_map<string, TS7Client*> s7_umapServers; // connected servers
unordered_map<string, int> s7_umapServersConnectionStatus;
bool readyToOperate = false;
SharedMemoryQueue* diagQueuep;
byte* sharedData;
byte* sharedDataConfig;
json serJson;
json opJson;
HANDLE startEvent, endEvent, ackEvent, hMapFile, hMapFileConfig;
string shmConfigName, childId, shmDiagName;
std::string* serverNames, * serverIps;
bool firstStart = true;


/// @brief Synchronizes with the parent process.
void syncWithTheParent();

/// @brief Updates the start state of operations.
void updateOperationsStartState();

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
    int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL, operationStatusControlJsonFull,SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE);
    if (size) {
        S7_SetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL_SIZE, size);
    }
    return size;
}

/// @brief Updates execution count for operations in shared memory.
/// @param sharedData The shared memory data buffer.
/// @param key The operation key identifier.
/// @param executionCount The execution count to update.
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

/// @brief Initializes an S7 client connection to a server.
/// @param key The server key identifier.
/// @return Status code indicating success or failure.
int s7_client_init_server(string key) {
    // Ensure the server key exists in the configuration map.
    if (!s7_umapServerConfig.count(key)) {
        return 1; // Return error if key doesn't exist.
    }

    // Retrieve the server configuration for the given key.
    s7_server_config_t server = s7_umapServerConfig.at(key);

    // Create a new TS7Client and insert it into the umapServers.
    TS7Client* ctx = new TS7Client();
    s7_umapServers.insert({ key, ctx });

    // Initialize the connection status for the server to NOT_CONNECTED.
    s7_umapServersConnectionStatus.insert({ key, NOT_CONNECTED });

    int size = SHM_initServersStatusControl(sharedData, key, "disconnect", false, false); // init the status control in shared memory
    //size |= SHM_updateServersStatusControl(sharedData, key, "connect", false, false); // as initial state be connect
    size |= SHM_initServersStatusControl(sharedData,key, "", s7_umapServerConfig[key].auto_reconnect, true);
    if (!size) {
        return - 1;
    }
    return 0; // Return success.
}

/// @brief Initializes an operation for an S7 client.
/// @param key The operation key identifier.
/// @return Status code indicating success or failure.
int s7_client_init_operation(string key) {
    int size = SHM_initOperationsExecuteControl(sharedData, key, "no_change");
    size |= SHM_updateOperationsExecuteCount(sharedData, key, 0);
    if (!size) {
        return -1;
    }
}

/// @brief Connects an S7 client to a server.
/// @param key The server key identifier.
/// @return Status code indicating success or failure.
int s7_client_connect_server(string key) {
    // Ensure the server key exists in the umapServers map.
    if (!s7_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return 1; // Return error if key doesn't exist.
    }

    // Attempt to connect to the server using the configuration details.
    if (s7_umapServers[key]->ConnectTo(s7_umapServerConfig[key].ip, s7_umapServerConfig[key].rack, s7_umapServerConfig[key].slot) != 0) {
        cerr << "the server key : " << key << " Connection failed: " << endl;

        // If connection fails, update the connection status to NOT_CONNECTED.
        if (s7_umapServersConnectionStatus[key] != LOST_CONNECTION) {
            s7_umapServersConnectionStatus[key] = NOT_CONNECTED;
        }
        return 1; // Return error if connection fails.
    }

    // Update the connection status to CONNECTED.
    s7_umapServersConnectionStatus[key] = CONNECTED;
    return 0; // Return success.
}

/// @brief Disconnects an S7 client from a server.
/// @param key The server key identifier.
/// @return Status code indicating success or failure.
int s7_client_disconnect_server(string key) {
    // Ensure the server key exists in the umapServers map.
    if (!s7_umapServers.count(key)) {
        return 1; // Return error if key doesn't exist.
    }

    // If connected, disconnect the server and update the connection status.
    if (s7_umapServersConnectionStatus[key] == CONNECTED) {
        s7_umapServers[key]->Disconnect();
        s7_umapServersConnectionStatus[key] = NOT_CONNECTED;
    }
    return 0; // Return success.
}

/// @brief Removes an S7 server.
/// @param key The server key identifier.
/// @return Status code indicating success or failure.
int s7_client_remove_server(string key) {
    // Ensure the server key exists in the umapServers map.
    if (!s7_umapServers.count(key)) {
        return 1; // Return error if key doesn't exist.
    }

    // If connected, disconnect the server before removing.
    if (s7_umapServersConnectionStatus[key] == CONNECTED) {
        s7_umapServers[key]->Disconnect();
    }

    // Free the server memory and erase it from the map.
    delete s7_umapServers[key];
    s7_umapServersConnectionStatus.erase(key);
    s7_umapServers.erase(key);

    return 0; // Return success.
}

/// @brief Validates the S7 server configuration map.
/// @return A vector of validation errors, if any.
vector<string> s7_is_valid_umapServerConfig() {
    vector<string> invalidConfig_ServerKeys;
    regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
    regex pattern_server_name("^[a-zA-Z0-9.-]+$");
    regex pattern_positive_no("^[0-9]\\d*$");
    regex pattern_mandatory("^(0|1)$");
    regex pattern_auto_reconnect("^(0|1)$");

    for (const auto& key_serverConfig : s7_umapServerConfig) {
        if (!regex_match(key_serverConfig.second.ip, pattern_ip)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
        if (!regex_match(to_string(key_serverConfig.second.rack), pattern_positive_no)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
        if (!regex_match(to_string(key_serverConfig.second.slot), pattern_positive_no)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
        if (!regex_match(key_serverConfig.second.server_name, pattern_server_name)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
        if (!regex_match(to_string(key_serverConfig.second.mandatory), pattern_mandatory)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
        if (!regex_match(to_string(key_serverConfig.second.auto_reconnect), pattern_auto_reconnect)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
    }
    return invalidConfig_ServerKeys;
}

/// @brief Validates the S7 server operation map.
/// @return A vector of validation errors, if any.
vector<string> s7_is_valid_umapServerOperation() {
    vector<string> invalidConfig_OperationsKeys;
    regex pattern_server_key("^[a-zA-Z0-9.-]+$");
    regex pattern_positive_no("^[0-9]\\d*$");
    regex pattern_operation_type("^(0|1|2)$");
    regex pattern_s7_server_area_type("^(0|1|2|3)$");
    regex pattern_operation_mode("^(0|1|2)$");
    regex pattern_boolean_value("^(0|1)$");

    for (const auto& key_operation : s7_umapServerOperation) {
        if (!regex_match(key_operation.second.server_key, pattern_server_key)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.operation_type), pattern_operation_type)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.start_address), pattern_positive_no)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.data_size), pattern_positive_no)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.no_of_addresses), pattern_positive_no)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.s7_myData_index), pattern_positive_no)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.db_number), pattern_positive_no)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.s7_server_area_type), pattern_s7_server_area_type)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.operation_mode), pattern_operation_mode)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string((INT(key_operation.second.on_write_new_value))), pattern_boolean_value)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.cyclic_time), pattern_positive_no)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.on_change_bool_index), pattern_positive_no)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
    }
    return invalidConfig_OperationsKeys;
}

/// @brief Performs a single operation as an S7 client.
/// @param key The operation key identifier.
/// @return Status code indicating success or failure.
int s7_client_single_operation(string key) {
    char* textMessage = NULL;
    char errorText[1024];
    int result = 0;
    if (!s7_umapServerOperation.count(key)) {
        return -1;
    }
    s7_server_data_operation_t operation = s7_umapServerOperation[key];
    if (!s7_umapServers.count(operation.server_key)) {
        return -1;
    }
    int rc = 0;
    int noOfBytes = 0;

    uint8_t* buffer = NULL;

    switch (operation.data_size) {
    case PLC_DATA_TYPE_UINT:
    case PLC_DATA_TYPE_INT:
        noOfBytes = PLC_UINT_SIZE * operation.no_of_addresses; // uint16_t s7_myData ==> PLC_UINT_SIZE
        buffer = new uint8_t[noOfBytes];
        break;

    case PLC_DATA_TYPE_BYTE:
        noOfBytes = PLC_BYTE_SIZE * operation.no_of_addresses; // uint16_t s7_myData ==> PLC_UINT_SIZE
        buffer = new uint8_t[noOfBytes];
        break;

    case PLC_DATA_TYPE_REAL:
    case PLC_DATA_TYPE_DINT:
        noOfBytes = PLC_DINT_SIZE * operation.no_of_addresses; // uint16_t s7_myData ==> PLC_UINT_SIZE
        buffer = new uint8_t[noOfBytes];
        break;

    default:
        std::cerr << "Unsupported data type: " << operation.data_size << std::endl;
        // Handle the error case
        break;
    }

    switch (operation.operation_type) {
    case WRITE:
        for (int i = 0; i < operation.no_of_addresses; i++) {
            switch (operation.data_size) {
            case PLC_DATA_TYPE_UINT:
                S7_SetUIntAt(buffer, i * 2, s7_uint16_myData[(operation.s7_myData_index) + i].load());

                break;

            case PLC_DATA_TYPE_INT:
                S7_SetIntAt(buffer, i * 2, s7_int16_myData[(operation.s7_myData_index) + i].load());
                break;

            case PLC_DATA_TYPE_BYTE:
                S7_SetByteAt(buffer, i, s7_uint8_myData[(operation.s7_myData_index) + i].load());
                break;

            case PLC_DATA_TYPE_REAL:
                S7_SetRealAt(buffer, i * 4, s7_float_myData[(operation.s7_myData_index) + i].load());
                break;

            case PLC_DATA_TYPE_DINT:
                S7_SetDWordAt(buffer, i * 4, s7_int32_myData[(operation.s7_myData_index) + i].load());
                break;

            default:
                std::cerr << "Unsupported data type: " << operation.data_size << std::endl;
                // Handle the error case if necessary
                break;
            }
        }
        switch (operation.s7_server_area_type) {
        case DB:
            rc = s7_umapServers[operation.server_key]->DBWrite(operation.db_number, operation.start_address, noOfBytes, (void*)buffer);
            break;

        case Q:
            switch (operation.data_size) {
            case PLC_DATA_TYPE_BOOLEAN:
                rc = s7_umapServers[operation.server_key]->WriteArea(S7AreaPA, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLBit, (void*)buffer);
                break;
            case PLC_DATA_TYPE_BYTE:
                rc = s7_umapServers[operation.server_key]->WriteArea(S7AreaPA, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLByte, (void*)buffer);
                break;
            default:
                std::cerr << "Unsupported data type for Q area: " << operation.data_size << std::endl;
                break;
            }
            break;

        case I:
            switch (operation.data_size) {
            case PLC_DATA_TYPE_BOOLEAN:
                rc = s7_umapServers[operation.server_key]->WriteArea(S7AreaPE, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLBit, (void*)buffer);
                break;
            case PLC_DATA_TYPE_BYTE:
                rc = s7_umapServers[operation.server_key]->WriteArea(S7AreaPE, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLByte, (void*)buffer);
                break;
            default:
                std::cerr << "Unsupported data type for I area: " << operation.data_size << std::endl;
                break;
            }
            break;

        case M:
            switch (operation.data_size) {
            case PLC_DATA_TYPE_BOOLEAN:
                rc = s7_umapServers[operation.server_key]->WriteArea(S7AreaMK, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLBit, (void*)buffer);
                break;
            case PLC_DATA_TYPE_BYTE:
                rc = s7_umapServers[operation.server_key]->WriteArea(S7AreaMK, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLByte, (void*)buffer);
                break;
            case PLC_DATA_TYPE_REAL:
                rc = s7_umapServers[operation.server_key]->WriteArea(S7AreaMK, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLReal, (void*)buffer);
                break;
            case PLC_DATA_TYPE_DINT:
                rc = s7_umapServers[operation.server_key]->WriteArea(S7AreaMK, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLDWord, (void*)buffer);
                break;
            case PLC_DATA_TYPE_UINT:
            case PLC_DATA_TYPE_INT:
                rc = s7_umapServers[operation.server_key]->WriteArea(S7AreaMK, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLWord, (void*)buffer);
                break;
            default:
                std::cerr << "Unsupported data type for M area: " << operation.data_size << std::endl;
                break;
            }
            break;

        default:
            std::cerr << "Unsupported server area type: " << operation.s7_server_area_type << std::endl;
            break;
        }

        if (rc != 0) {
            result |= -1;
            cerr << endl << "------------------- Error Message !---------------------" << endl;
            cerr << "ERROR s7_write:" << " Server Key: " << operation.server_key << " - Operation key: " << key << endl;
            Cli_ErrorText(rc, errorText, sizeof(errorText));
            cout << "Error Message: " << errorText << endl;
            if (!s7_umapServers[operation.server_key]->Connected() || rc == ERROR_MASTER_LOST_CONNECTION || rc == ERROR_TIMEOUT_CONNECTION) {
                if (s7_umapServersConnectionStatus[operation.server_key] == CONNECTED) {
                    s7_umapServersConnectionStatus[operation.server_key] = LOST_CONNECTION;
                }
                if (sharedData[SHM_DIAG_MASTER_CONN_STATUS_INDEX] == MASTER_CONNECTED && rc == ERROR_MASTER_LOST_CONNECTION) {
                    sharedData[SHM_DIAG_MASTER_CONN_STATUS_INDEX] = MASTER_DISCONNECTED;
                    // the access to this function is mutually exclusive
                    std::lock_guard<std::mutex> guard(myMutex);
                    diagLogJson(key, "Master Connection Lost");
                }
            }

        }
        else if (rc == 0 && sharedData[SHM_DIAG_MASTER_CONN_STATUS_INDEX] == MASTER_DISCONNECTED) {
            sharedData[SHM_DIAG_MASTER_CONN_STATUS_INDEX] = MASTER_CONNECTED;
            // the access to this function is mutually exclusive
            std::lock_guard<std::mutex> guard(myMutex);
            diagLogJson(key, "Master is Reconnected");
        }
        break;
    case READ:
        switch (operation.s7_server_area_type) {
        case DB:
            rc = s7_umapServers[operation.server_key]->DBRead(operation.db_number, operation.start_address, noOfBytes, (void*)buffer);
            break;

        case Q:
            switch (operation.data_size) {
            case PLC_DATA_TYPE_BOOLEAN:
                rc = s7_umapServers[operation.server_key]->ReadArea(S7AreaPA, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLBit, (void*)buffer);
                break;
            case PLC_DATA_TYPE_BYTE:
                rc = s7_umapServers[operation.server_key]->ReadArea(S7AreaPA, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLByte, (void*)buffer);
                break;
            default:
                std::cerr << "Unsupported data type for Q area: " << operation.data_size << std::endl;
                break;
            }
            break;

        case I:
            switch (operation.data_size) {
            case PLC_DATA_TYPE_BOOLEAN:
                rc = s7_umapServers[operation.server_key]->ReadArea(S7AreaPE, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLBit, (void*)buffer);
                break;
            case PLC_DATA_TYPE_BYTE:
                rc = s7_umapServers[operation.server_key]->ReadArea(S7AreaPE, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLByte, (void*)buffer);
                break;
            default:
                std::cerr << "Unsupported data type for I area: " << operation.data_size << std::endl;
                break;
            }
            break;

        case M:
            switch (operation.data_size) {
            case PLC_DATA_TYPE_BOOLEAN:
                rc = s7_umapServers[operation.server_key]->ReadArea(S7AreaMK, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLBit, (void*)buffer);
                break;
            case PLC_DATA_TYPE_BYTE:
                rc = s7_umapServers[operation.server_key]->ReadArea(S7AreaMK, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLByte, (void*)buffer);
                break;
            case PLC_DATA_TYPE_REAL:
                rc = s7_umapServers[operation.server_key]->ReadArea(S7AreaMK, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLReal, (void*)buffer);
                break;
            case PLC_DATA_TYPE_DINT:
                rc = s7_umapServers[operation.server_key]->ReadArea(S7AreaMK, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLDWord, (void*)buffer);
                break;
            case PLC_DATA_TYPE_UINT:
            case PLC_DATA_TYPE_INT:
                rc = s7_umapServers[operation.server_key]->ReadArea(S7AreaMK, operation.db_number, operation.start_address, operation.no_of_addresses, S7WLWord, (void*)buffer);
                break;
            default:
                std::cerr << "Unsupported data type for M area: " << operation.data_size << std::endl;
                break;
            }
            break;

        default:
            std::cerr << "Unsupported server area type: " << operation.s7_server_area_type << std::endl;
            break;
        }

        for (int i = 0; i < operation.no_of_addresses; i++) {
            switch (operation.data_size) {
            case PLC_DATA_TYPE_UINT:
                s7_uint16_myData[(operation.s7_myData_index) + i].store(S7_GetUIntAt(buffer, i * 2));
                break;

            case PLC_DATA_TYPE_BYTE:
                s7_uint8_myData[(operation.s7_myData_index) + i].store(S7_GetByteAt(buffer, i));
                break;

            case PLC_DATA_TYPE_REAL:
                s7_float_myData[(operation.s7_myData_index) + i].store(S7_GetRealAt(buffer, i * 4));
                break;

            case PLC_DATA_TYPE_DINT:
                s7_int32_myData[(operation.s7_myData_index) + i].store(S7_GetDWordAt(buffer, i * 4));
                break;

            case PLC_DATA_TYPE_INT:
                s7_int16_myData[(operation.s7_myData_index) + i].store(S7_GetIntAt(buffer, i * 2));
                break;

            default:
                std::cerr << "Unsupported data type: " << operation.data_size << std::endl;
                // Handle the error case if necessary
                break;
            }

        }
        if (rc != 0) {
            result |= -1;
            cerr << endl << "------------------- Error Message !---------------------" << endl;
            cerr << "ERROR s7_read:" << " Server Key: " << operation.server_key << " - Operation key: " << key << endl;
            Cli_ErrorText(rc, errorText, sizeof(errorText));
            cout << "Error Message: " << errorText << endl;

            cout << "rc: " << rc << endl;
            if (!s7_umapServers[operation.server_key]->Connected() || rc == ERROR_MASTER_LOST_CONNECTION || rc == ERROR_TIMEOUT_CONNECTION) {
                if (s7_umapServersConnectionStatus[operation.server_key] == CONNECTED) {
                    s7_umapServersConnectionStatus[operation.server_key] = LOST_CONNECTION;
                }

                if (sharedData[SHM_DIAG_MASTER_CONN_STATUS_INDEX] == MASTER_CONNECTED && rc == ERROR_MASTER_LOST_CONNECTION) {
                    sharedData[SHM_DIAG_MASTER_CONN_STATUS_INDEX] = MASTER_DISCONNECTED;
                    // the access to this function is mutually exclusive
                    std::lock_guard<std::mutex> guard(myMutex);
                    diagLogJson(key, "Master Connection Lost");
                }
            }
        }
        else if(rc == 0 && sharedData[SHM_DIAG_MASTER_CONN_STATUS_INDEX] == MASTER_DISCONNECTED) {
            sharedData[SHM_DIAG_MASTER_CONN_STATUS_INDEX] = MASTER_CONNECTED;
            // the access to this function is mutually exclusive
            std::lock_guard<std::mutex> guard(myMutex);
            diagLogJson(key, "Master is Reconnected");
        }
        break;
    default:
        std::cerr << "Unsupported operation type: " << operation.operation_type << std::endl;
        break;
    }

    delete[] buffer;
    return result;
}

/// @brief Executes all operations for an S7 client.
/// @param operation_type The type of operation to execute.
/// @return Status code indicating success or failure.
int s7_client_all_operations(uint8_t operation_type) {
    int rc = 0;  // Return code initialization
    // Iterate over all server operations
    for (const auto& key_operation : s7_umapServerOperation) {
        // Check if the server is present in the map of servers
        if (!s7_umapServers.count(key_operation.second.server_key)) {
            return 1;  // Return error if server is missing
        }
        // Perform operations based on the type of operation (WRITE/READ/READ_WRITE)
        if ((key_operation.second.operation_type == WRITE) && (operation_type == WRITE || operation_type == READ_WRITE)) {
            s7_client_single_operation(key_operation.first);
        }
        else if ((key_operation.second.operation_type == READ && (operation_type == READ || operation_type == READ_WRITE))) {
            s7_client_single_operation(key_operation.first);
        }
    }
    return 0;  // Return success if all operations are performed
}

/// @brief Executes all operation modes for a single S7 server.
/// @param server_key The server key identifier.
/// @param operation_type The type of operation to execute.
/// @return Status code indicating success or failure.
int s7_client_all_operations_modes_single_server(string server_key, uint8_t operation_type) {
    // Iterate over all server operations
    for (const auto& key_operation : s7_umapServerOperation) {
        // Skip operations for servers that do not match the provided server_key
        if (server_key != key_operation.second.server_key) {
            continue;
        }
        // Check if the server is present in the server map
        if (!s7_umapServers.count(key_operation.second.server_key)) {
            return 1;  // Return error if server is missing
        }
        // Skip operations that are not started
        if (!key_operation.second.operation_start) {
            continue;
        }
        // Perform operations based on the type of operation (WRITE/READ/READ_WRITE)
        if ((key_operation.second.operation_type == WRITE) && (operation_type == WRITE || operation_type == READ_WRITE)) {
            int result = 0;
            result = s7_client_single_operation(key_operation.first);
            if (result == 0) {
                s7_umapServerOperation[key_operation.first].operation_execute_count += 1;
                SHM_updateOperationsExecuteCount(sharedData, key_operation.first, s7_umapServerOperation[key_operation.first].operation_execute_count);
            }
        }
        else if ((key_operation.second.operation_type == READ && (operation_type == READ || operation_type == READ_WRITE))) {
            int result = 0;
            result = s7_client_single_operation(key_operation.first);
            if (result == 0) {
                s7_umapServerOperation[key_operation.first].operation_execute_count += 1;
                SHM_updateOperationsExecuteCount(sharedData, key_operation.first, s7_umapServerOperation[key_operation.first].operation_execute_count);
            }
        }
    }
    return 0;  // Return success if all operations for the single server are performed
}

/// @brief Executes all operations on a single S7 server.
/// @param server_key The key identifying the target server.
/// @param operation_type The type of operation to execute.
/// @return Status code indicating success or failure.
int s7_client_all_operations_single_server(string server_key, uint8_t operation_type) {
    // Iterate over all server operations
    for (const auto& key_operation : s7_umapServerOperation) {
        // Skip operations for servers that do not match the provided server_key
        if (server_key != key_operation.second.server_key) {
            continue;
        }
        // Check if the server is present in the server map
        if (!s7_umapServers.count(key_operation.second.server_key)) {
            return 1;  // Return error if server is missing
        }
        // Perform operations based on the type of operation (WRITE/READ/READ_WRITE)
        if ((key_operation.second.operation_type == WRITE) && (operation_type == WRITE || operation_type == READ_WRITE)) {
            s7_client_single_operation(key_operation.first);
        }
        else if ((key_operation.second.operation_type == READ && (operation_type == READ || operation_type == READ_WRITE))) {
            s7_client_single_operation(key_operation.first);
        }
    }
    return 0;  // Return success if all operations for the single server are performed
}

/// @brief Executes all operations across multiple S7 servers.
/// @param server_keies A vector containing keys of target servers.
/// @param operation_type The type of operation to execute.
/// @return Status code indicating success or failure.
int s7_client_all_operations_multi_servers(vector<string> server_keies, uint8_t operation_type) {
    int rc = 0;  // Return code initialization
    // Iterate over each server key in the list of server keys
    for (const auto& server_key : server_keies) {
        rc += s7_client_all_operations_single_server(server_key, operation_type);  // Perform operations for each server
    }
    return rc;  // Return the total result of operations
}

/// @brief Executes all operations asynchronously.
/// @param operation_type The type of operation to execute.
/// @return Status code indicating success or failure.
int s7_client_all_operations_async(uint8_t operation_type) {
    int rc = 0;  // Return code initialization
    std::vector<std::future<int>> futures;  // Vector to store futures of async tasks
    future<int> future;
    vector<string> servers;
    vector<string>::iterator itr;

    // Iterate over all server operations
    for (const auto& key_operation : s7_umapServerOperation) {
        // Check if the server is present in the map of servers
        if (!s7_umapServers.count(key_operation.second.server_key)) {
            return 1;  // Return error if server is missing
        }
        // Check if the server has already been added for async execution
        itr = find(servers.begin(), servers.end(), key_operation.second.server_key);
        if (itr == servers.end()) {
            servers.push_back(key_operation.second.server_key);  // Add server to list
        }
        else {
            continue;
        }
        // Asynchronously perform the operations for the server
        future = std::async(std::launch::async, s7_client_all_operations_single_server, key_operation.second.server_key, operation_type);
        futures.push_back(std::move(future));  // Store the future for later
    }

    // Wait for all async tasks to finish
    for (auto& future : futures) {
        future.get();  // Blocks until the future has completed
    }
    return 0;  // Return success if all operations were completed
}

/// @brief Executes all operation modes asynchronously.
/// @param operation_type The type of operation to execute.
/// @return Status code indicating success or failure.
int s7_client_all_operations_modes_async(uint8_t operation_type) {
    int rc = 0;  // Return code initialization
    std::vector<std::future<int>> futures;  // Vector to store futures of async tasks
    future<int> future;
    vector<string> servers;
    vector<string>::iterator itr;

    // Iterate over all server operations
    for (const auto& key_operation : s7_umapServerOperation) {
        // Skip servers that are not connected
        if (!s7_umapServers.count(key_operation.second.server_key) || s7_umapServersConnectionStatus[key_operation.second.server_key] != CONNECTED) {
            continue;
        }
        // Check if the server has already been added for async execution
        itr = find(servers.begin(), servers.end(), key_operation.second.server_key);
        if (itr == servers.end()) {
            servers.push_back(key_operation.second.server_key);  // Add server to list
        }
        else {
            continue;
        }
        // Asynchronously perform operations for the server
        future = std::async(std::launch::async, s7_client_all_operations_modes_single_server, key_operation.second.server_key, operation_type);
        futures.push_back(std::move(future));  // Store the future for later
    }

    // Wait for all async tasks to finish
    for (auto& future : futures) {
        future.get();  // Blocks until the future has completed
    }
    return 0;  // Return success if all operations were completed
}

/// @brief Reconnects lost connection servers.
/// @param mandatory Flag indicating whether reconnection is mandatory.
/// @return Status code indicating success or failure.
int s7_client_reconnect_lost_connection_servers(int mandatory) {
    int noOfFailReconnect = 0;  // Counter for failed reconnects
    // Iterate over all servers' connection statuses
    std::string jsonStringFull;
    json serverStatusControlJsonFull;
    if (S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE) == 0) {
        for (const auto& key_conStatus : s7_umapServersConnectionStatus) {
            // Reconnect servers with lost connection and mandatory flag
            if ((key_conStatus.second == LOST_CONNECTION) && ((mandatory == s7_umapServerConfig[key_conStatus.first].mandatory) || (mandatory == ALL_SERVERS))) {
                noOfFailReconnect += (s7_client_connect_server(key_conStatus.first));  // Reconnect server
            }
        }
        return noOfFailReconnect;  // Return number of failed reconnections
    }
    jsonStringFull.assign(((char*)sharedData) + SHM_DIAG_CONN_CONTROL, S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE));
    try {
        serverStatusControlJsonFull = json::parse(jsonStringFull);
    }
    catch (const json::parse_error& e) {
        std::cerr << "JSON parse error: " << e.what() << std::endl;
    }
    
    for (const auto& key_conStatus : s7_umapServersConnectionStatus) {
        if (!serverStatusControlJsonFull["statuses"][key_conStatus.first]["auto_reconnect"]) {
            continue;
        }
        // Reconnect servers with lost connection and mandatory flag
        if ((key_conStatus.second == LOST_CONNECTION) && ((mandatory == s7_umapServerConfig[key_conStatus.first].mandatory) || (mandatory == ALL_SERVERS))) {
            noOfFailReconnect += (s7_client_connect_server(key_conStatus.first));  // Reconnect server
        }
    }
    return noOfFailReconnect;  // Return number of failed reconnections
}

/// @brief Reconnects disconnected servers.
/// @param mandatory Flag indicating whether reconnection is mandatory.
/// @return Status code indicating success or failure.
int s7_client_reconnect_disconnected_servers(int mandatory) {
    int noOfFailReconnect = 0;  // Counter for failed reconnects
    // Iterate over all servers' connection statuses
    std::string jsonStringFull;
    json serverStatusControlJsonFull;
    if (S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE) == 0) {
        for (const auto& key_conStatus : s7_umapServersConnectionStatus) {
            // Reconnect servers with lost connection and mandatory flag
            if ((key_conStatus.second == NOT_CONNECTED) && ((mandatory == s7_umapServerConfig[key_conStatus.first].mandatory) || (mandatory == ALL_SERVERS))) {
                noOfFailReconnect += (s7_client_connect_server(key_conStatus.first));  // Reconnect server
            }
        }
        return noOfFailReconnect;  // Return number of failed reconnections
    }
    jsonStringFull.assign(((char*)sharedData) + SHM_DIAG_CONN_CONTROL, S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE));
    try {
        serverStatusControlJsonFull = json::parse(jsonStringFull);
    }
    catch (const json::parse_error& e) {
        std::cerr << "JSON parse error: " << e.what() << std::endl;
    }
   
    for (const auto& key_conStatus : s7_umapServersConnectionStatus) {
        if (!serverStatusControlJsonFull["statuses"][key_conStatus.first]["auto_reconnect"]) {
            continue;
        }
        // Reconnect servers that are not connected and mandatory flag
        if ((key_conStatus.second == NOT_CONNECTED) && ((mandatory == s7_umapServerConfig[key_conStatus.first].mandatory) || (mandatory == ALL_SERVERS))) {
            noOfFailReconnect += s7_client_connect_server(key_conStatus.first);  // Reconnect server
        }
    }
    return noOfFailReconnect;  // Return number of failed reconnections
}

/// @brief Initializes S7 server and operation mappings from JSON configuration.
/// @param servers JSON object containing server configurations.
/// @param operations JSON object containing operation configurations.
/// @param serverIpsPtr Pointer to store server IP addresses.
/// @param serverNamesPtr Pointer to store server names.
void s7_init_umaps_json(json& servers, json& operations, std::string** serverIpsPtr, std::string** serverNamesPtr) {
    int index = 0;
    std::string* serverNames = *serverNamesPtr;
    std::string* serverIps = *serverIpsPtr;
    // Initialize server configurations
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        serverNames[index] = (*it)["server_name"];
        serverIps[index] = (*it)["ip"];
        s7_umapServerConfig[it.key()].server_name = serverNames[index].c_str();
        s7_umapServerConfig[it.key()].ip = serverIps[index].c_str();
        s7_umapServerConfig[it.key()].rack = (*it)["rack"];
        s7_umapServerConfig[it.key()].slot = (*it)["slot"];
        s7_umapServerConfig[it.key()].mandatory = (*it)["mandatory"];
        s7_umapServerConfig[it.key()].auto_reconnect = (*it)["auto_reconnect"];
        index++;
    }

    // Initialize server operations from JSON data
    for (json::iterator it = operations.begin(); it != operations.end(); ++it) {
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
}

/// @brief Initializes and connects multiple S7 servers using JSON configuration.
/// @param servers JSON object containing server configurations.
void s7_init_servers_and_connect_json(json& servers) {
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        s7_client_init_server(it.key());  // Initialize server
        s7_client_connect_server(it.key());  // Connect server
    }
}

/// @brief Initializes S7 operations from a JSON configuration.
/// @param operations JSON object containing operation configurations.
void s7_init_operations_json(json& operations) {
    for (json::iterator it = operations.begin(); it != operations.end(); ++it) {
        s7_client_init_operation(it.key());  // Initialize server
    }
}

/// @brief Initializes S7 servers using JSON configuration.
/// @param servers JSON object containing server configurations.
void s7_init_servers_json(json& servers) {
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        s7_client_init_server(it.key());  // Initialize server
    }
}

/// @brief Connects S7 servers using JSON configuration.
/// @param servers JSON object containing server configurations.
void s7_connect_servers_json(json& servers) {
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        s7_client_connect_server(it.key());  // Connect server
    }
}

/// @brief Disconnects S7 servers using JSON configuration.
/// @param servers JSON object containing server configurations.
void s7_disconnect_servers_json(json& servers) {
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        s7_client_disconnect_server(it.key());  // Disconnect server
    }
}

/// @brief Disconnects and removes S7 servers based on JSON configuration.
/// @param servers JSON object containing server configurations.
void s7_disconnect_servers_and_remove_json(json& servers) {
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        s7_client_disconnect_server(it.key());  // Disconnect server
        s7_client_remove_server(it.key());  // Remove server
    }
}

/// @brief Measures execution time for a given operation function.
/// @param func The function pointer to execute.
/// @param operation_type The type of operation to execute.
/// @return The elapsed time in milliseconds.
long long s7_run_and_show_time_elapsed(int (*func)(uint8_t), uint8_t operation_type) {
    auto start = std::chrono::high_resolution_clock::now();  // Start time measurement

    func(operation_type);  // Execute the function

    auto end = std::chrono::high_resolution_clock::now();  // End time measurement
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);  // Calculate duration
    return duration.count();  // Return time elapsed in microseconds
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

        for (const auto& key_conStatus : s7_umapServersConnectionStatus) {
            if (serverStatusControlJsonFull["statuses"][key_conStatus.first]["done"]) {
                continue;
            }
            if (serverStatusControlJsonFull["statuses"][key_conStatus.first]["connect_control"] == "connect") {
                serverStatusControlJsonFull["statuses"][key_conStatus.first]["done"] = true;
                int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_CONN_CONTROL, serverStatusControlJsonFull, SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
                if (size) {
                    S7_SetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE, size);
                }
                s7_client_connect_server(key_conStatus.first);
            }
            else if (serverStatusControlJsonFull["statuses"][key_conStatus.first]["connect_control"] == "disconnect") {
                serverStatusControlJsonFull["statuses"][key_conStatus.first]["done"] = true;
                int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_CONN_CONTROL, serverStatusControlJsonFull, SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
                if (size) {
                    S7_SetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE, size);
                }
                s7_client_disconnect_server(key_conStatus.first);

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

        for (const auto& key_operation : s7_umapServerOperation) {
            if (serverStatusControlJsonFull["statuses"][key_operation.first]["done"]) {
                continue;
            }
            if (serverStatusControlJsonFull["statuses"][key_operation.first]["execute_command"] == "execute_once") {
                serverStatusControlJsonFull["statuses"][key_operation.first]["done"] = true;
                int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL, serverStatusControlJsonFull, SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE);
                if (size) {
                    S7_SetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL_SIZE, size);
                }
                s7_umapServerOperation[key_operation.first].operation_start = 1;
                if (s7_umapServerOperation[key_operation.first].operation_mode == MODE_REPEAT_CYCLIC) {
                    s7_umapServerOperation[key_operation.first].current_time = std::chrono::high_resolution_clock::now();
                }
            }
            else {}

        }
    }
}

#endif
