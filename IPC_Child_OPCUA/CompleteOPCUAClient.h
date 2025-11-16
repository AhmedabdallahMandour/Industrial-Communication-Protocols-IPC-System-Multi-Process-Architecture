#ifndef COMPLETE_OPCUA_H
#define COMPLETE_OPCUA_H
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
#include <Windows.h>
#include <bitset>

#include "S7/s7.h"
#include <sstream>
#include <fstream>
#include <open62541.h>
#include "../Dependencies/nlohmann/json.hpp"

using json = nlohmann::json;

#define S1_OFFSET 0
#define S2_OFFSET 100
#define S3_OFFSET 200

#define READ       0
#define WRITE      1
#define READ_WRITE 2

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

#define PLC_DATA_TYPE_BYTE       1 //myData_byte
#define PLC_DATA_TYPE_INT        2 //myData_int16
#define PLC_DATA_TYPE_DINT       3 //myData_int32
#define PLC_DATA_TYPE_LONGLONG   4 //myData_longlong
#define PLC_DATA_TYPE_REAL       5 //myData_float
#define PLC_DATA_TYPE_BIT        6 //myData_bit
#define PLC_DATA_TYPE_STRING     7 //myData_string

// operation modes 
#define MODE_REPEAT_CONTINUOUS      0 
#define MODE_REPEAT_CYCLIC          1
#define MODE_SYNC_WITH_PARENT       2 // sync with flag in shared memory with the parent (rising edge bit flag)
#define ERROR_MASTER_LOST_CONNECTION 599878
#define ERROR_TIMEOUT_CONNECTION     599884

using namespace std;

typedef struct opcua_client_server_config {
    string server_name;
    string ip;
    string transport_protocol;
    int port;
    typedef struct security {
        bool enable;
        string policy;
        bool signWithEncryption;
        security() { new (&policy) string(); }
        ~security() { policy.~string(); }
    }security_t;
    security_t security;
    bool mandatory;
    bool auto_reconnect;
}opcua_server_config_t;
typedef struct typeString {
    bool enable;
    string value;
    typeString() { new (&value) string(); }
    ~typeString() { value.~string(); }
}typeString_t;
typedef struct id {
    int typeNum;
    typeString_t typeString;
}id_t;
typedef struct id_node :id_t {
    int no_of_addresses;
}id_node_t;
typedef struct opcua_client_server_data_operation {
    //user parameters
    string server_key; //(key of umapServerConfig "the same as umapServers key")
    id_node_t node_id;
    id_t name_space;
    int data_type;
    int no_of_trials = 0;
    int max_no_of_trials = 0;
    int operation_type; // READ WRITE READ_WRITE
    int myData_index;
    bool on_write_new_value; // 0 => always do the operation, 1 => start only if the value to be written is a new value 
    int operation_mode;         // MODE_REPEAT_CONTINUOUS - MODE_REPEAT_CYCLIC - MODE_SYNC_WITH_PARENT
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
        bool type_bit;               // at on_write_new_value = 1 // tot store the current value to be writen
        Current_Value() { new (&type_string) string(); } // Construct std::string
        ~Current_Value() { type_string.~string(); }      // Explicitly destroy std::string
    }current_value_t;
    current_value_t* current_value;
    bool operation_start = 1;
    int operation_execute_count = 0;                    // 1 => start, 0 => stop
    opcua_client_server_data_operation() { current_value = new current_value_t[100]; } // Construct std::string
    ~opcua_client_server_data_operation() { delete[] current_value; }                     // 1 => start, 0 => stop
}opcua_server_data_operation_t;

const wchar_t* SHM_NAME;
const wchar_t* OPCUA_EVENT_START;
const wchar_t* OPCUA_EVENT_END;
const wchar_t* OPCUA_EVENT_ACK;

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
                (LPCWSTR)memoryName.c_str());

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

const size_t sizeOfEachType = 100;

atomic <byte>        myData_byte[sizeOfEachType];
atomic <int16_t>     myData_int16[sizeOfEachType];
atomic <int32_t>     myData_int32[sizeOfEachType];
atomic <long long>   myData_longlong[sizeOfEachType];
atomic<float>        myData_float[sizeOfEachType];
atomic<bool>          myData_bit[sizeOfEachType];
atomic<uint8_t>      myData_string_data[sizeOfEachType][110];
atomic<int>          myData_string_len[sizeOfEachType];

unordered_map<string, opcua_server_config_t> opcua_umapServerConfig;
unordered_map<string, opcua_server_data_operation_t> opcua_umapServerOperation;
unordered_map<string, UA_Client*> opcua_umapServers; // connected servers
unordered_map<string, int> opcua_umapServersConnectionStatus;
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

/// @brief Updates the existence status of operation tags.
void updateOperationsStartState();

/// @brief Monitors the server connections.
/// @param mandatory Flag indicating mandatory reconnection.
void watchServersConnection(int mandatory);

/// @brief Updates the status of server connections.
void updateServersConnctionStatus();

/// @brief Logs diagnostic information in JSON format.
/// @param diagObject The diagnostic object as a JSON string.
/// @param diagEvent The diagnostic event details.
void diagLogJson(const std::string& diagObject, const std::string& diagEvent);

/// @brief Retrieves the namespace index for a given namespace URL in an OPC UA client.
/// @param client Pointer to the OPC UA client.
/// @param namespaceUrl The namespace URL to look up.
/// @return The namespace index if found, or an error code if the lookup fails.
int getNamespaceIndex(UA_Client* client, const std::string& namespaceUrl) {
    // Read the NamespaceArray (NodeId: ns=0;i=2255)
    UA_ReadRequest readRequest;
    UA_ReadRequest_init(&readRequest);
    readRequest.nodesToRead = UA_ReadValueId_new();
    readRequest.nodesToReadSize = 1;
    readRequest.nodesToRead[0].nodeId = UA_NODEID_NUMERIC(0, 2255); // NamespaceArray
    readRequest.nodesToRead[0].attributeId = UA_ATTRIBUTEID_VALUE;

    UA_ReadResponse readResponse = UA_Client_Service_read(client, readRequest);
    if (readResponse.responseHeader.serviceResult != UA_STATUSCODE_GOOD) {
        UA_ReadResponse_clear(&readResponse);
        return -1; // Error reading NamespaceArray
    }

    int namespaceIndex = -1;
    if (readResponse.resultsSize > 0 &&
        readResponse.results[0].hasValue &&
        readResponse.results[0].value.type == &UA_TYPES[UA_TYPES_STRING]) {
        // Get the namespace array
        UA_Variant* namespaceArray = &readResponse.results[0].value;
        UA_String* namespaceStrings = (UA_String*)namespaceArray->data;
        size_t namespaceCount = namespaceArray->arrayLength;

        // Search for the namespace URL
        for (size_t i = 0; i < namespaceCount; i++) {
            std::string ns((char*)namespaceStrings[i].data, namespaceStrings[i].length);
            if (ns == namespaceUrl) {
                namespaceIndex = static_cast<int>(i);
                break;
            }
        }
    }

    UA_ReadResponse_clear(&readResponse);
    return namespaceIndex;
}

#include "opcua_operations.h"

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
/// @param executeCommand The execution command.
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
/// @param executeCommand The execution command.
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

/// @brief Updates execution count for operations in shared memory.
/// @param sharedData The shared memory data buffer.
/// @param key The operation key identifier.
/// @param executionCount The number of executions.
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

/// @brief Configures the security policy for an OPC UA client.
/// @param client The OPC UA client instance.
/// @param policy The security policy.
/// @param mode The security mode.
/// @return True if successful, false otherwise.
bool configureSecurityPolicy(UA_Client* client, const std::string& policy, const std::string& mode) {
    UA_ClientConfig* config = UA_Client_getConfig(client);

    if (policy == "None") {
        config->securityMode = UA_MESSAGESECURITYMODE_NONE;
    }
    else if (policy == "Basic256Sha256") {
        if (mode == "Sign") {
            config->securityMode = UA_MESSAGESECURITYMODE_SIGN;
        }
        else if (mode == "signWithEncryption") {
            config->securityMode = UA_MESSAGESECURITYMODE_SIGNANDENCRYPT;
        }
        else {
            std::cerr << "Invalid security mode for Basic256Sha256: " << mode << std::endl;
            return false;
        }
        UA_ClientConfig_setDefault(config);
        std::cout << "Security policy: Basic256Sha256, Security mode: " << mode << std::endl;
    }
    else {
        std::cerr << "Unsupported security policy: " << policy << std::endl;
        return false;
    }

    return true;
}

/// @brief Initializes an OPC UA client connection to a server.
/// @param key The server key identifier.
/// @return Status code indicating success or failure.
int opcua_client_init_server(string key) {
    //init the server and store to umapServers
    if (!opcua_umapServerConfig.count(key)) {
        return 1;
    }
    UA_Client* ctx = UA_Client_new();
    UA_ClientConfig_setDefault(UA_Client_getConfig(ctx));

    if (!(opcua_umapServerConfig[key].security.enable)) {
        if (!configureSecurityPolicy(ctx, "None", "None")) {
            UA_Client_delete(ctx);
            std::lock_guard<std::mutex> guard(myMutex);
            //logActionJson("Server Initialize Error", "Server Key: " + key + " Security Policy Error !");
            diagLogJson(key, "Server Initialize Error - Security Policy Error !");
            return EXIT_FAILURE;
        }
    }
    else if (opcua_umapServerConfig[key].security.enable && opcua_umapServerConfig[key].security.signWithEncryption) {
        if (!configureSecurityPolicy(ctx, opcua_umapServerConfig[key].security.policy, "signWithEncryption")) {
            UA_Client_delete(ctx);
            std::lock_guard<std::mutex> guard(myMutex);
            //logActionJson("Server Initialize Error", "Server Key: " + key + " Security Policy Error !");
            diagLogJson(key, "Server Initialize Error - Security Policy Error !");

            return EXIT_FAILURE;
        }
    }
    else if (opcua_umapServerConfig[key].security.enable && !(opcua_umapServerConfig[key].security.signWithEncryption)) {
        if (!configureSecurityPolicy(ctx, opcua_umapServerConfig[key].security.policy, "Sign")) {
            UA_Client_delete(ctx);
            std::lock_guard<std::mutex> guard(myMutex);
            //logActionJson("Server Initialize Error", "Server Key: " + key + " Security Policy Error !");
            diagLogJson(key, "Server Initialize Error - Security Policy Error !");
            return EXIT_FAILURE;
        }
    }

    // Set logging to OFF
    UA_ClientConfig* config = UA_Client_getConfig(ctx);
    config->logging->log = nullptr;         // Disable logging by setting log function to nullptr


    opcua_umapServers.insert({ key,ctx });
    opcua_umapServersConnectionStatus.insert({ key,NOT_CONNECTED });
    
    int size = SHM_initServersStatusControl(sharedData, key, "disconnect", false, false); // init the status control in shared memory
    //size |= SHM_updateServersStatusControl(sharedData, key, "connect", false, false); // as initial state be connect
    size |= SHM_initServersStatusControl(sharedData, key, "", opcua_umapServerConfig[key].auto_reconnect, true);
    if (!size) {
        return -1;
    }
    return 0;
}

/// @brief Initializes an operation for an OPC UA client.
/// @param key The operation key identifier.
/// @return Status code indicating success or failure.
int opcua_client_init_operation(string key) {
    int size = SHM_initOperationsExecuteControl(sharedData, key, "no_change");
    size |= SHM_updateOperationsExecuteCount(sharedData, key, 0);
    if (!size) {
        return -1;
    }
}

/// @brief Connects an OPC UA client to a server.
/// @param key The server key identifier.
/// @return Status code indicating success or failure.
int opcua_client_connect_server(string key) {
    //connect
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return 1;
    }
    const std::string serverUrl = opcua_umapServerConfig[key].transport_protocol + string("://")+ opcua_umapServerConfig[key].ip + string(":")+ to_string(opcua_umapServerConfig[key].port);
    UA_StatusCode status = UA_Client_connect(opcua_umapServers[key], serverUrl.c_str());
    Sleep(100);
    if (status != UA_STATUSCODE_GOOD) {
        //fprintf(stderr, "Connection failed: %s\n", errno);
        cerr << "the server key : " << key << " Connection failed: " << endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Server Connection Error", "Server Key: " + key + " -> "+ UA_StatusCode_name(status));
        diagLogJson(key, (string)"Server Connection Error - " + UA_StatusCode_name(status) );
        UA_Client_delete(opcua_umapServers[key]);
        if (opcua_umapServersConnectionStatus[key] != LOST_CONNECTION) {
            opcua_umapServersConnectionStatus[key] = NOT_CONNECTED;
        }
        return -1;
    }
    opcua_umapServersConnectionStatus[key] = CONNECTED;
    return 0;
}

/// @brief Disconnects an OPC UA client from a server.
/// @param key The server key identifier.
/// @return Status code indicating success or failure.
int opcua_client_disconnect_server(string key) {
    //close
    if (!opcua_umapServers.count(key)) {
        return 1;
    }
    if (opcua_umapServersConnectionStatus[key] == CONNECTED) {
        UA_Client_disconnect(opcua_umapServers[key]);
        opcua_umapServersConnectionStatus[key] = NOT_CONNECTED;
    }
    return 0;
}

/// @brief Removes an OPC UA client server entry.
/// @param key The server key identifier.
/// @return Status code indicating success or failure.
int opcua_client_remove_server(string key) {
    //close
    //free
    //remove the server from umapServers
    if (!opcua_umapServers.count(key)) {
        return 1;
    }
    if (opcua_umapServersConnectionStatus[key] == CONNECTED) {
        UA_Client_disconnect(opcua_umapServers[key]);
    }
    UA_Client_delete(opcua_umapServers[key]);
    //s7_umapServerConfig.erase(key);
    opcua_umapServersConnectionStatus.erase(key);
    opcua_umapServers.erase(key);
    return 0;
}

/// @brief Validates the OPC UA server configuration map.
/// @return A vector of validation errors, if any.
vector<string> opcua_is_valid_umapServerConfig() {
    vector<string> invalidConfig_ServerKeys;
    regex pattern_server_name("^[a-zA-Z0-9.-]+$");
    regex pattern_transport_protocol("^(http|opc\\.tcp)$");
    regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
    regex pattern_positive_no("^[0-9]\\d*$");
    regex pattern_boolean_value("^(0|1)$");
    regex pattern_security_policy("^(Basic256Sha256|)$");



    for (const auto& key_serverConfig : opcua_umapServerConfig) {
        if (!regex_match(key_serverConfig.second.server_name, pattern_server_name)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
        if (!regex_match(key_serverConfig.second.transport_protocol, pattern_transport_protocol)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
        if (!regex_match(key_serverConfig.second.ip, pattern_ip)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
        
        if (!regex_match(to_string(key_serverConfig.second.port), pattern_positive_no)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
        if (!regex_match(key_serverConfig.second.security.policy, pattern_security_policy)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }

        if (!regex_match(to_string(INT(key_serverConfig.second.security.enable)), pattern_boolean_value)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
        if (!regex_match(to_string(INT(key_serverConfig.second.security.signWithEncryption)), pattern_boolean_value)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
        if (!regex_match(to_string(INT(key_serverConfig.second.mandatory)), pattern_boolean_value)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
        if (!regex_match(to_string(INT(key_serverConfig.second.auto_reconnect)), pattern_boolean_value)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
    }
    return invalidConfig_ServerKeys;
}

/// @brief Validates the OPC UA server operation map.
/// @return A vector of validation errors, if any.
vector<string> opcua_is_valid_umapServerOperation() {
    vector<string> invalidConfig_OperationsKeys;
    regex pattern_server_key("^[a-zA-Z0-9.-]+$");
    regex pattern_string("^[a-zA-Z0-9!@#\\$%\\^\\&*\\)\\(+=._\\- :/]*$");
    regex pattern_positive_no("^[0-9]\\d*$");
    regex pattern_operation_type("^(0|1|2)$");
    regex pattern_operation_mode("^(0|1|2)$");
    regex pattern_boolean_value("^(0|1)$");

    for (const auto& key_operation : opcua_umapServerOperation) {
        if (!regex_match(key_operation.second.server_key, pattern_server_key)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.node_id.no_of_addresses), pattern_positive_no)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.node_id.typeNum), pattern_positive_no)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.name_space.typeNum), pattern_positive_no)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.max_no_of_trials), pattern_positive_no)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(INT(key_operation.second.node_id.typeString.enable)), pattern_boolean_value)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(INT(key_operation.second.name_space.typeString.enable)), pattern_boolean_value)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(key_operation.second.node_id.typeString.value, pattern_string)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(key_operation.second.name_space.typeString.value, pattern_string)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }

        if (!regex_match(to_string(key_operation.second.data_type), pattern_positive_no)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }

        if (!regex_match(to_string(key_operation.second.myData_index), pattern_positive_no)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.operation_type), pattern_operation_type)) {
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
        //if (!regex_match(to_string(key_operation.second.current_time), pattern_positive_no)) {
        //    invalidConfig_OperationsKeys.push_back(key_operation.first);
        //    continue;
        //}
        //if (!regex_match(to_string(INT(key_operation.second.current_value)), pattern_boolean_value)) {
        //    invalidConfig_OperationsKeys.push_back(key_operation.first);
        //    continue;
        //}
        //if (!regex_match(to_string(INT(key_operation.second.operation_start)), pattern_boolean_value)) {
        //    invalidConfig_OperationsKeys.push_back(key_operation.first);
        //    continue;
        //}
    }
    return invalidConfig_OperationsKeys;
}

/// @brief Performs a single operation as an OPC UA client.
/// @param key The operation key identifier.
/// @return Status code indicating success or failure.
int opcua_client_single_operation(string key) {
    if (!opcua_umapServerOperation.count(key)) {
        return -1;
    }
    if (!opcua_umapServers.count(opcua_umapServerOperation[key].server_key)) {
        return -1;
    }
    int rc = 0;
    int nameSpace = 0;
    if (opcua_umapServerOperation[key].name_space.typeString.enable) {
        //string type
        nameSpace = getNamespaceIndex(opcua_umapServers[key], opcua_umapServerOperation[key].name_space.typeString.value);
        if (nameSpace == -1) {
            std::cerr << "Unsupported nameSpace type string: " << opcua_umapServerOperation[key].name_space.typeString.value << std::endl;
            std::lock_guard<std::mutex> guard(myMutex);
            //logActionJson("Operation Error", "Operation Key: "+ key +" -> "+ "Unsupported nameSpace type string: " + opcua_umapServerOperation[key].name_space.typeString.value);
            diagLogJson(key, (string)"Operation Error - " + "Unsupported nameSpace type string: " + opcua_umapServerOperation[key].name_space.typeString.value);

        }
    }
    else {
        //num type
        nameSpace = opcua_umapServerOperation[key].name_space.typeNum;
    }

    int result = 0;
    if (opcua_umapServerOperation[key].node_id.typeString.enable)
    {
        //type string
        switch (opcua_umapServerOperation[key].operation_type) {
        case WRITE:
            switch (opcua_umapServerOperation[key].data_type)
            {
            case PLC_DATA_TYPE_BYTE:
                result |=writeValue_idStr_byte(key,nameSpace,(char*)(opcua_umapServerOperation[key].node_id.typeString.value.c_str()), myData_byte[opcua_umapServerOperation[key].myData_index].load());
                break;
            case PLC_DATA_TYPE_INT:
                result |=writeValue_idStr_int16(key, nameSpace, (char*)(opcua_umapServerOperation[key].node_id.typeString.value.c_str()), myData_int16[opcua_umapServerOperation[key].myData_index].load());
                break;
            case PLC_DATA_TYPE_DINT:
                result |=writeValue_idStr_int32(key, nameSpace, (char*)(opcua_umapServerOperation[key].node_id.typeString.value.c_str()), myData_int32[opcua_umapServerOperation[key].myData_index].load());
                break;
            case PLC_DATA_TYPE_LONGLONG:
                result |=writeValue_idStr_int64(key, nameSpace, (char*)(opcua_umapServerOperation[key].node_id.typeString.value.c_str()), myData_longlong[opcua_umapServerOperation[key].myData_index].load());
                break;
            case PLC_DATA_TYPE_REAL:
                result |=writeValue_idStr_float(key, nameSpace, (char*)(opcua_umapServerOperation[key].node_id.typeString.value.c_str()), myData_float[opcua_umapServerOperation[key].myData_index].load());
                break;
            case PLC_DATA_TYPE_BIT:
                result |=writeValue_idStr_bit(key, nameSpace, (char*)(opcua_umapServerOperation[key].node_id.typeString.value.c_str()), myData_bit[opcua_umapServerOperation[key].myData_index].load());
                break;
            case PLC_DATA_TYPE_STRING:
            {
                int string_length = myData_string_len[opcua_umapServerOperation[key].myData_index].load();
                string myString;
                // Set the DATA array (starting from offset 2)
                for (int j = 0; j < string_length; j++) {
                    myString += myData_string_data[opcua_umapServerOperation[key].myData_index][j].load();
                }

                result |= writeValue_idStr_string(key, nameSpace, (char*)(opcua_umapServerOperation[key].node_id.typeString.value.c_str()), myString);
            }
                break;
            default:
                std::cerr << "Operation Key: "<< key << " Unsupported data type for write type: " << opcua_umapServerOperation[key].data_type << std::endl;
                break;
            }
            break;
        case READ:
            switch (opcua_umapServerOperation[key].data_type)
            {
            case PLC_DATA_TYPE_BYTE:
                {
                    byte temp = 0;
                    result |=readValue_idStr_byte(key, nameSpace, (char*)(opcua_umapServerOperation[key].node_id.typeString.value.c_str()), &temp);
                    if (result == 0) {
                        myData_byte[opcua_umapServerOperation[key].myData_index].store(temp);
                    }
                }
                break;
            case PLC_DATA_TYPE_INT:
                {
                    int16_t temp = 0;
                    result |=readValue_idStr_int16(key, nameSpace, (char*)(opcua_umapServerOperation[key].node_id.typeString.value.c_str()), &temp);
                    if (result == 0) {
                        myData_int16[opcua_umapServerOperation[key].myData_index].store(temp);
                    }
                }
                break;
            case PLC_DATA_TYPE_DINT:
                {
                    int32_t temp = 0;
                    result |=readValue_idStr_int32(key, nameSpace, (char*)(opcua_umapServerOperation[key].node_id.typeString.value.c_str()), &temp);
                    if (result == 0) {
                        myData_int32[opcua_umapServerOperation[key].myData_index].store(temp);
                    }
                }
                break;
            case PLC_DATA_TYPE_LONGLONG:
                {
                    long long temp = 0;
                    result |=readValue_idStr_int64(key, nameSpace, (char*)(opcua_umapServerOperation[key].node_id.typeString.value.c_str()), &temp);
                    if (result == 0) {
                        myData_longlong[opcua_umapServerOperation[key].myData_index].store(temp);
                    }
                }
                break;
            case PLC_DATA_TYPE_REAL:
                {
                    float temp = 0;
                    result |=readValue_idStr_float(key, nameSpace, (char*)(opcua_umapServerOperation[key].node_id.typeString.value.c_str()), &temp);
                    if (result == 0) {
                        myData_float[opcua_umapServerOperation[key].myData_index].store(temp);
                    }
                }
                break;
            case PLC_DATA_TYPE_BIT:
                {
                    bool temp = 0;
                    result |=readValue_idStr_bit(key, nameSpace, (char*)(opcua_umapServerOperation[key].node_id.typeString.value.c_str()), &temp);
                    if (result == 0) {
                        myData_bit[opcua_umapServerOperation[key].myData_index].store(temp);
                    }
                }
                break;
            case PLC_DATA_TYPE_STRING:
                {
                    string temp;
                    result |=readValue_idStr_string(key, nameSpace, (char*)(opcua_umapServerOperation[key].node_id.typeString.value.c_str()), &temp);
                    if (result == 0) {
                        myData_string_len[opcua_umapServerOperation[key].myData_index].store(temp.length());
                        // Set the DATA array (starting from offset 2)
                        for (int j = 0; j < temp.length(); j++) {
                            myData_string_data[opcua_umapServerOperation[key].myData_index][j].store(temp[j]);
                        }
                    }
                }
                break;
            default:
                std::cerr << "Operation Key: " << key << " Unsupported data type for read type: " << opcua_umapServerOperation[key].data_type << std::endl;
                break;
            }
            break;
        default:
            std::cerr << "Operation Key: " << key << "Unsupported operation type: " << opcua_umapServerOperation[key].operation_type << std::endl;
            break;
        }
    }
    else
    {
        //type number
        for (int i = 0;i < opcua_umapServerOperation[key].node_id.no_of_addresses;i++) {
            switch (opcua_umapServerOperation[key].operation_type) {
            case WRITE:
                switch (opcua_umapServerOperation[key].data_type)
                {
                case PLC_DATA_TYPE_BYTE:
                    result |=writeValue_idNum_byte(key, nameSpace, (opcua_umapServerOperation[key].node_id.typeNum) + i, myData_byte[(opcua_umapServerOperation[key].myData_index)+i].load());
                    break;
                case PLC_DATA_TYPE_INT:
                    result |=writeValue_idNum_int16(key, nameSpace, (opcua_umapServerOperation[key].node_id.typeNum) + i, myData_int16[(opcua_umapServerOperation[key].myData_index)+i].load());
                    break;
                case PLC_DATA_TYPE_DINT:
                    result |=writeValue_idNum_int32(key, nameSpace, (opcua_umapServerOperation[key].node_id.typeNum) + i, myData_int32[(opcua_umapServerOperation[key].myData_index)+i].load());
                    break;
                case PLC_DATA_TYPE_LONGLONG:
                    result |=writeValue_idNum_int64(key, nameSpace, (opcua_umapServerOperation[key].node_id.typeNum) + i, myData_longlong[(opcua_umapServerOperation[key].myData_index)+i].load());
                    break;
                case PLC_DATA_TYPE_REAL:
                    result |=writeValue_idNum_float(key, nameSpace, (opcua_umapServerOperation[key].node_id.typeNum) + i, myData_float[(opcua_umapServerOperation[key].myData_index)+i].load());
                    break;
                case PLC_DATA_TYPE_BIT:
                    result |=writeValue_idNum_bit(key, nameSpace, (opcua_umapServerOperation[key].node_id.typeNum) + i, myData_bit[(opcua_umapServerOperation[key].myData_index)+i].load());
                    break;
                case PLC_DATA_TYPE_STRING:
                    {
                        int string_length = myData_string_len[(opcua_umapServerOperation[key].myData_index) + i].load();
                        string myString;
                        // Set the DATA array (starting from offset 2)
                        for (int j = 0; j < string_length; j++) {
                            myString += myData_string_data[(opcua_umapServerOperation[key].myData_index) + i][j].load();
                        }

                        result |= writeValue_idNum_string(key, nameSpace, (opcua_umapServerOperation[key].node_id.typeNum) + i, myString);
                    }
                    break;
                default:
                    std::cerr << "Operation Key: " << key << " Unsupported data type for write type: " << opcua_umapServerOperation[key].data_type << std::endl;
                    break;
                }
                break;
            case READ:
                switch (opcua_umapServerOperation[key].data_type)
                {
                case PLC_DATA_TYPE_BYTE:
                {
                    byte temp = 0;
                    result |=readValue_idNum_byte(key, nameSpace, (opcua_umapServerOperation[key].node_id.typeNum) + i, &temp);
                    if (result == 0) {
                        myData_byte[(opcua_umapServerOperation[key].myData_index)+i].store(temp);
                    }
                }
                break;
                case PLC_DATA_TYPE_INT:
                {
                    int16_t temp = 0;
                    result |=readValue_idNum_int16(key, nameSpace, (opcua_umapServerOperation[key].node_id.typeNum) + i, &temp);
                    if (result == 0) {
                        myData_int16[(opcua_umapServerOperation[key].myData_index)+i].store(temp);
                    }
                }
                break;
                case PLC_DATA_TYPE_DINT:
                {
                    int32_t temp = 0;
                    result |=readValue_idNum_int32(key, nameSpace, (opcua_umapServerOperation[key].node_id.typeNum) + i, &temp);
                    if (result == 0) {
                        myData_int32[(opcua_umapServerOperation[key].myData_index)+i].store(temp);
                    }
                }
                break;
                case PLC_DATA_TYPE_LONGLONG:
                {
                    long long temp = 0;
                    result |=readValue_idNum_int64(key, nameSpace, (opcua_umapServerOperation[key].node_id.typeNum) + i, &temp);
                    if (result == 0) {
                        myData_longlong[(opcua_umapServerOperation[key].myData_index)+i].store(temp);
                    }
                }
                break;
                case PLC_DATA_TYPE_REAL:
                {
                    float temp = 0;
                    result |=readValue_idNum_float(key, nameSpace, (opcua_umapServerOperation[key].node_id.typeNum)+i, &temp);
                    if (result == 0) {
                        myData_float[(opcua_umapServerOperation[key].myData_index)+i].store(temp);
                    }
                }
                break;
                case PLC_DATA_TYPE_BIT:
                {
                    bool temp = 0;
                    result |=readValue_idNum_bit(key, nameSpace, (opcua_umapServerOperation[key].node_id.typeNum) + i, &temp);
                    if (result == 0) {
                        myData_bit[(opcua_umapServerOperation[key].myData_index)+i].store(temp);
                    }
                }
                break;
                case PLC_DATA_TYPE_STRING:
                {
                    string temp;
                    result |= readValue_idNum_string(key, nameSpace, (opcua_umapServerOperation[key].node_id.typeNum) + i, &temp);
                    if (result == 0) {
                        myData_string_len[(opcua_umapServerOperation[key].myData_index) + i].store(temp.length());
                        // Set the DATA array (starting from offset 2)
                        for (int j = 0; j < temp.length(); j++) {
                            myData_string_data[(opcua_umapServerOperation[key].myData_index) + i][j].store(temp[j]);
                        }
                    }
                }
                break;
                default:
                    std::cerr << "Operation Key: " << key << " Unsupported data type for read type: " << opcua_umapServerOperation[key].data_type << std::endl;
                    break;
                }
                break;
            default:
                std::cerr << "Operation Key: " << key << "Unsupported operation type: " << opcua_umapServerOperation[key].operation_type << std::endl;
                break;
            }
        }
    }

    return result;
}

/// @brief Executes all operation modes for a single server.
/// @param server_key The server key identifier.
/// @param operation_type The operation type.
/// @return Status code indicating success or failure.
int opcua_client_all_operations_modes_single_server(string server_key, uint8_t operation_type) {
    for (const auto& key_operation : opcua_umapServerOperation) {
        if (server_key != key_operation.second.server_key) {
            continue;
        }
        if (!opcua_umapServers.count(key_operation.second.server_key)) {
            return -1;
        }
        if (!key_operation.second.operation_start) {
            continue;
        }
        int result = 0;

        // Perform operations based on the type of operation (WRITE/READ/READ_WRITE)
        if ((key_operation.second.operation_type == WRITE) && (operation_type == WRITE || operation_type == READ_WRITE)) {
            result = 0;
            result = opcua_client_single_operation(key_operation.first);
            if (result == 0) {
                opcua_umapServerOperation[key_operation.first].operation_execute_count += 1;
                SHM_updateOperationsExecuteCount(sharedData, key_operation.first, opcua_umapServerOperation[key_operation.first].operation_execute_count);
            }
            else {
                diagLogJson(key_operation.first, "Operation Fail");
            }
        }
        else if ((key_operation.second.operation_type == READ && (operation_type == READ || operation_type == READ_WRITE))) {
            result = 0;
            result = opcua_client_single_operation(key_operation.first);
            if (result == 0) {
                opcua_umapServerOperation[key_operation.first].operation_execute_count += 1;
                SHM_updateOperationsExecuteCount(sharedData, key_operation.first, opcua_umapServerOperation[key_operation.first].operation_execute_count);
            }
            else {
                diagLogJson(key_operation.first, "Operation Fail");
            }
        }

        if (result == -1) {
            opcua_umapServerOperation[key_operation.first].no_of_trials++;
            continue;
        }

    }
    return 0;
}

/// @brief Executes all operation modes asynchronously.
/// @param operation_type The operation type.
/// @return Status code indicating success or failure.
int opcua_client_all_operations_modes_async(uint8_t operation_type) {
    int rc = 0;
    std::vector<std::future<int>> futures;
    future<int> future;
    vector<string> servers;
    vector<string>::iterator itr;

    for (const auto& key_operation : opcua_umapServerOperation) {
        //if (s7_umapServersConnectionStatus[key_operation.second.server_key] == CONNECTED) {// new (better)
        if (!opcua_umapServers.count(key_operation.second.server_key)) {
            continue; //return 1
        }
        if (opcua_umapServersConnectionStatus[key_operation.second.server_key] != CONNECTED) {
            continue;
        }
        itr = find(servers.begin(), servers.end(), key_operation.second.server_key);
        if (itr == servers.end()) {
            servers.push_back(key_operation.second.server_key);
        }
        else {
            continue;
        }
        future = std::async(std::launch::async, opcua_client_all_operations_modes_single_server, key_operation.second.server_key, operation_type);
        futures.push_back(std::move(future));
        //}
    }

    for (auto& future : futures) {
        future.get();  // Blocks until the future has completed
    }
    return 0;
}

/// @brief Executes all operation modes.
/// @param operation_type The operation type.
/// @return Status code indicating success or failure.
int opcua_client_all_operations_modes(uint8_t operation_type) {
    int rc = 0;
    for (const auto& key_operation : opcua_umapServerOperation) {
        //if (s7_umapServersConnectionStatus[key_operation.second.server_key] == CONNECTED) {// new (better)
        if (!opcua_umapServers.count(key_operation.second.server_key)) {
            continue; //return 1
        }
        if (opcua_umapServersConnectionStatus[key_operation.second.server_key] != CONNECTED) {
            continue;
        }
        opcua_client_all_operations_modes_single_server(key_operation.second.server_key, operation_type);
        //}
    }
    return 0;
}

/// @brief Reconnects lost connection servers based on a mandatory flag.
/// @param mandatory The mandatory reconnect flag.
/// @return Status code indicating success or failure.
int opcua_client_reconnect_lost_connection_servers(int mandatory) {
    //connect
    int noOfFailReconnect = 0;
    // Iterate over all servers' connection statuses
    std::string jsonStringFull;
    json serverStatusControlJsonFull;
    if (S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE) == 0) {
        for (const auto& key_conStatus : opcua_umapServersConnectionStatus) {
            // Reconnect servers with lost connection and mandatory flag
            if ((key_conStatus.second == LOST_CONNECTION) && ((mandatory == opcua_umapServerConfig[key_conStatus.first].mandatory) || (mandatory == ALL_SERVERS))) {
                noOfFailReconnect += (opcua_client_connect_server(key_conStatus.first));  // Reconnect server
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
    for (const auto& key_conStatus : opcua_umapServersConnectionStatus) {
        if (!serverStatusControlJsonFull["statuses"][key_conStatus.first]["auto_reconnect"]) {
            continue;
        }
        if ((key_conStatus.second == LOST_CONNECTION) && ((mandatory == opcua_umapServerConfig[key_conStatus.first].mandatory) || (mandatory == ALL_SERVERS))) {
            noOfFailReconnect += (opcua_client_connect_server(key_conStatus.first));
        }
    }
    return noOfFailReconnect;
}

/// @brief Reconnects disconnected servers based on a mandatory flag.
/// @param mandatory The mandatory reconnect flag.
/// @return Status code indicating success or failure.
int opcua_client_reconnect_disconnected_servers(int mandatory) {
    //connect
    int noOfFailReconnect = 0;
    // Iterate over all servers' connection statuses
    std::string jsonStringFull;
    json serverStatusControlJsonFull;
    if (S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE) == 0) {
        for (const auto& key_conStatus : opcua_umapServersConnectionStatus) {
            // Reconnect servers with lost connection and mandatory flag
            if ((key_conStatus.second == NOT_CONNECTED) && ((mandatory == opcua_umapServerConfig[key_conStatus.first].mandatory) || (mandatory == ALL_SERVERS))) {
                noOfFailReconnect += (opcua_client_connect_server(key_conStatus.first));  // Reconnect server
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
    for (const auto& key_conStatus : opcua_umapServersConnectionStatus) {
        if (!serverStatusControlJsonFull["statuses"][key_conStatus.first]["auto_reconnect"]) {
            continue;
        }
        if ((key_conStatus.second == NOT_CONNECTED) && ((mandatory == opcua_umapServerConfig[key_conStatus.first].mandatory) || (mandatory == ALL_SERVERS))) {
            noOfFailReconnect += opcua_client_connect_server(key_conStatus.first);
        }
    }
    return noOfFailReconnect;
}

/// @brief Initializes OPC UA client mappings from JSON configurations.
/// @param servers JSON object containing server configurations.
/// @param operations JSON object containing operation configurations.
void opcua_init_umaps_json(json& servers, json& operations) {

    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {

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

    for (json::iterator it = operations.begin(); it != operations.end(); ++it) {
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


}

/// @brief Initializes and connects OPC UA servers using JSON configuration.
/// @param servers JSON object containing server configurations.
void opcua_init_servers_and_connect_json(json& servers) {
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        opcua_client_init_server(it.key());
        opcua_client_connect_server(it.key());
    }
}

/// @brief Initializes OPC UA operations from a JSON configuration.
/// @param operations JSON object containing operation configurations.
void opcua_init_operations_json(json& operations) {
    for (json::iterator it = operations.begin(); it != operations.end(); ++it) {
        opcua_client_init_operation(it.key());  // Initialize server
    }
}

/// @brief Initializes OPC UA servers using JSON configuration.
/// @param servers JSON object containing server configurations.
void opcua_init_servers_json(json& servers) {
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        opcua_client_init_server(it.key());
    }
}

/// @brief Connects OPC UA servers using JSON configuration.
/// @param servers JSON object containing server configurations.
void opcua_connect_servers_json(json& servers) {
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        opcua_client_connect_server(it.key());
    }
}

/// @brief Disconnects OPC UA servers using JSON configuration.
/// @param servers JSON object containing server configurations.
void opcua_disconnect_servers_json(json& servers) {
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        opcua_client_disconnect_server(it.key());
    }
}

/// @brief Disconnects and removes OPC UA servers based on JSON configuration.
/// @param servers JSON object containing server configurations.
void opcua_disconnect_servers_and_remove_json(json& servers) {
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        opcua_client_disconnect_server(it.key());
        opcua_client_remove_server(it.key());
    }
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

        for (const auto& key_conStatus : opcua_umapServersConnectionStatus) {
            if (serverStatusControlJsonFull["statuses"][key_conStatus.first]["done"]) {
                continue;
            }
            if (serverStatusControlJsonFull["statuses"][key_conStatus.first]["connect_control"] == "connect") {
                serverStatusControlJsonFull["statuses"][key_conStatus.first]["done"] = true;
                int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_CONN_CONTROL, serverStatusControlJsonFull, SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
                if (size) {
                    S7_SetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE, size);
                }
                opcua_client_connect_server(key_conStatus.first);
            }
            else if (serverStatusControlJsonFull["statuses"][key_conStatus.first]["connect_control"] == "disconnect") {
                serverStatusControlJsonFull["statuses"][key_conStatus.first]["done"] = true;
                int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_CONN_CONTROL, serverStatusControlJsonFull, SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
                if (size) {
                    S7_SetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE, size);
                }
                opcua_client_disconnect_server(key_conStatus.first);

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

        for (const auto& key_operation : opcua_umapServerOperation) {
            if (serverStatusControlJsonFull["statuses"][key_operation.first]["done"]) {
                continue;
            }
            if (serverStatusControlJsonFull["statuses"][key_operation.first]["execute_command"] == "execute_once") {
                serverStatusControlJsonFull["statuses"][key_operation.first]["done"] = true;
                int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL, serverStatusControlJsonFull, SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE);
                if (size) {
                    S7_SetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL_SIZE, size);
                }
                opcua_umapServerOperation[key_operation.first].operation_start = 1;
                if (opcua_umapServerOperation[key_operation.first].operation_mode == MODE_REPEAT_CYCLIC) {
                    opcua_umapServerOperation[key_operation.first].current_time = std::chrono::high_resolution_clock::now();
                }
            }
            else {}

        }
    }
}


#endif
