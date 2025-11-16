#ifndef COMPLETE_MODBUS_CLIENT_TCPIP_H
#define COMPLETE_MODBUS_CLIENT_TCPIP_H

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
#include "libmodbus/modbus.h"
#include <chrono>

#include <ws2tcpip.h>

#include <fstream>
#include "../Dependencies/nlohmann/json.hpp"
#include "../Dependencies/s7/s7.h"
#include <sstream>


const wchar_t* SHM_NAME;
const size_t SHM_SIZE = 1024 * 1024 * 10; // 10 MB
const size_t SHM_SIZE_CONFIG = 1024 * 1024; // 1 MB
const size_t SHM_SIZE_DIAG = 1024 * 1024; // 1 MB
const size_t MAX_JSON_ENTRY_SIZE = 1024;

const wchar_t* S7_EVENT_START;
const wchar_t* S7_EVENT_END;
const wchar_t* S7_EVENT_ACK;

#define MODBUS_DATA_TYPE_BITS               0
#define MODBUS_DATA_TYPE_REGISTERS          1
#define MODBUS_DATA_TYPE_INPUT_BITS         2
#define MODBUS_DATA_TYPE_INPUT_REGISTERS    3

// operation modes 
#define MODE_REPEAT_CONTINUOUS      0 
#define MODE_REPEAT_CYCLIC          1
#define MODE_SYNC_WITH_PARENT       2 // sync with flag in shared memory with the parent (rising edge bit flag)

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

#define PROCESS_CONTROL_START               0
#define PROCESS_CONTROL_STOP                1
#define PROCESS_CONTROL_TERMINATE           2
#define PROCESS_CONTROL_RECONFIG            3

#define MASTER_CONNECTED                    0
#define MASTER_DISCONNECTED                 1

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


using namespace std;
using json = nlohmann::json;

typedef struct {
    const char* server_name;
    const char* ip;
    int port;
    int timeout_sec;
    int timeout_usec;
    bool mandatory;
    bool auto_reconnect;
}server_config_t;
typedef struct Server_Data_Operation{
    string server_key; //(key of umapServerConfig "the same as umapServers key")
    int start_address;
    int no_of_addresses;
    int data_type;
    int operation_type; // READ WRITE READ_WRITE
    int myData_index;

    bool on_write_new_value; // 0 => always do the operation, 1 => start only if the value to be written is a new value 
    int operation_mode;         // MODE_REPEAT_CONTINUOUS - MODE_REPEAT_CYCLIC - MODE_SYNC_WITH_PARENT
    long long cyclic_time;            // at operation_mode == MODE_REPEAT_CYCLIC in ms
    int on_change_bool_index;   // at operation_mode == MODE_SYNC_WITH_PARENT ==> work in case of rising edge and the index is the index of the bit at the shared memory (ex.19 is the 3rd byte bit no.4)
    //working parameters
    std::chrono::time_point<std::chrono::high_resolution_clock> current_time = std::chrono::high_resolution_clock::now();  // at operation_mode == MODE_REPEAT_CYCLIC // to store the time point to be start from (from std::chrono::time_point<std::chrono::high_resolution_clock>)
    bool on_change_bool_value = 0;               // at operation_mode == MODE_SYNC_WITH_PARENT // to store the old flag value
    union Current_Value {
        uint16_t type_uint16_t;
        uint8_t type_uint8_t;
    }current_value[100];         // at on_write_new_value = 1 // tot store the current value to be writen
    bool operation_start = 1;                    // 1 => start, 0 => stop
    int operation_execute_count = 0;
}server_data_operation_t;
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

atomic<uint8_t> uint8_myData[1000]; // to be atomic and atomic operations for read and write fns 
atomic<uint16_t> uint16_myData[1000]; // to be atomic and atomic operations for read and write fns 
std::mutex myMutex;
bool readyToOperate = false;
byte* sharedData;
byte* sharedDataConfig;
json serJson;
json opJson;
SharedMemoryQueue* diagQueuep;
unordered_map<string, server_config_t> umapServerConfig;
unordered_map<string, server_data_operation_t> umapServerOperation;
unordered_map<string, modbus_t*> umapServers; // connected servers
unordered_map<string, int> umapServersConnectionStatus; // connected servers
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

/// @brief Clears the cmd outputs.
void clear_cmd()
{
#if defined _WIN32
    system("cls");
    //clrscr(); // including header file : conio.h
#elif defined (__LINUX__) || defined(__gnu_linux__) || defined(__linux__)
    system("clear");
    //std::cout<< u8"\033[2J\033[1;1H"; //Using ANSI Escape Sequences 
#elif defined (__APPLE__)
    system("clear");
#endif
}

/// @brief Prints the current Windows Sockets API (WSA) error.
void print_current_WSAerror(void) {
    int error = 0;
    LPSTR errorText = NULL;

    error = WSAGetLastError();
    errorText = NULL;
    FormatMessage(
        FORMAT_MESSAGE_ALLOCATE_BUFFER |
        FORMAT_MESSAGE_FROM_SYSTEM |
        FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL, error,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        // Default language
        (LPTSTR)&errorText, 0, NULL);
    fprintf(stderr, "\n%ls\n", errorText);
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

/// @brief Initializes a client connection to a server.
/// @param key The server key identifier.
/// @return Status code indicating success or failure.
int client_init_server(string key) {
    //init the server and store to umapServers
    if (!umapServerConfig.count(key)) {
        return 1;
    }
    server_config_t server = umapServerConfig.at(key);
    modbus_t* ctx = modbus_new_tcp(server.ip, server.port);
    modbus_set_response_timeout(ctx, server.timeout_sec, server.timeout_usec);
    //modbus_set_debug(ctx, TRUE);
    umapServers.insert({ key,ctx });
    umapServersConnectionStatus.insert({ key,NOT_CONNECTED });

    int size = SHM_initServersStatusControl(sharedData, key, "disconnect", false, false); // init the status control in shared memory
    //size |= SHM_updateServersStatusControl(sharedData, key, "connect", false, false); // as initial state be connect
    size |= SHM_initServersStatusControl(sharedData, key, "", umapServerConfig[key].auto_reconnect, true);
    if (!size) {
        return -1;
    }
    return 0;
}

/// @brief Initializes an operation for a client.
/// @param key The operation key identifier.
/// @return Status code indicating success or failure.
int client_init_operation(string key) {
    int size = SHM_initOperationsExecuteControl(sharedData, key, "no_change");
    size |= SHM_updateOperationsExecuteCount(sharedData, key, 0);
    if (!size) {
        return -1;
    }
}

/// @brief Initializes operations from a JSON configuration.
/// @param operations JSON object containing operation configurations.
void init_operations_json(json& operations) {
    for (json::iterator it = operations.begin(); it != operations.end(); ++it) {
        client_init_operation(it.key());  // Initialize server
    }
}

/// @brief Performs a single operation as a client.
/// @param key The operation key identifier.
/// @return Status code indicating success or failure.
int client_single_operation(string key) {
    int result = 0;

    if (!umapServerOperation.count(key)) {
        return -1;
    }
    server_data_operation_t operation = umapServerOperation[key];
    if (!umapServers.count(operation.server_key)) {
        return -1;
    }
    int rc = 0;
    uint8_t* uint8_buffer = NULL;
    uint16_t* uint16_buffer = NULL;
    switch (operation.data_type) {
    case MODBUS_DATA_TYPE_INPUT_REGISTERS:
    case MODBUS_DATA_TYPE_REGISTERS:
        uint16_buffer = new uint16_t[operation.no_of_addresses];
        break;

    case MODBUS_DATA_TYPE_INPUT_BITS:
    case MODBUS_DATA_TYPE_BITS:
        uint8_buffer = new uint8_t[operation.no_of_addresses];
        break;
    default:
        std::cerr << "Unsupported data type: " << operation.data_type << std::endl;
        // Handle the error case
        break;
    }

    switch (operation.operation_type) {
    case WRITE:
        switch (operation.data_type) {
        case MODBUS_DATA_TYPE_REGISTERS:
            for (int i = 0; i < operation.no_of_addresses; i++) {
                uint16_buffer[i] = uint16_myData[(operation.myData_index) + i].load();
            }
            rc = modbus_write_registers(umapServers.at(operation.server_key), operation.start_address, operation.no_of_addresses, uint16_buffer);
            if (rc != operation.no_of_addresses) {
                result |= -1;
                cerr << endl << "------------------- Error Message !---------------------" << endl;
                cerr << "ERROR modbus_write_registers:" << " Server Key: " << operation.server_key << " - Operation key: " << key << endl;
                diagLogJson(key,"Operation Error: ERROR modbus_write_registers:" + (string)" Server Key: " + operation.server_key + " - Operation key: " + key);
                if (rc == -1) {
                    print_current_WSAerror();
                    if (WSAGetLastError() != WSAENOTSOCK) { //WSAECONNABORTED
                        umapServersConnectionStatus[operation.server_key] = LOST_CONNECTION;
                    }
                    else if ((WSAGetLastError() == WSAENOTSOCK) && (umapServersConnectionStatus[operation.server_key] != LOST_CONNECTION)) {
                        umapServersConnectionStatus[operation.server_key] = NOT_CONNECTED;
                    }
                    else {}
                }
            }
            break;

        case MODBUS_DATA_TYPE_BITS:
            for (int i = 0; i < operation.no_of_addresses; i++) {
                uint8_buffer[i] = uint8_myData[(operation.myData_index) + i].load();
            }
            rc = modbus_write_bits(umapServers.at(operation.server_key), operation.start_address, operation.no_of_addresses, uint8_buffer);
            if (rc != operation.no_of_addresses) {
                result |= -1;
                cerr << endl << "------------------- Error Message !---------------------" << endl;
                cerr << "ERROR modbus_write_bits:" << " Server Key: " << operation.server_key << " - Operation key: " << key << endl;
                diagLogJson(key,"Operation Error: ERROR modbus_write_bits:" + (string)" Server Key: " + operation.server_key + " - Operation key: " + key);

                if (rc == -1) {
                    print_current_WSAerror();
                    if (WSAGetLastError() != WSAENOTSOCK) { //WSAECONNABORTED
                        umapServersConnectionStatus[operation.server_key] = LOST_CONNECTION;
                    }
                    else if ((WSAGetLastError() == WSAENOTSOCK) && (umapServersConnectionStatus[operation.server_key] != LOST_CONNECTION)) {
                        umapServersConnectionStatus[operation.server_key] = NOT_CONNECTED;
                    }
                    else {}
                }
            }
            break;
        default:
            std::cerr << "Write area - Unsupported data type: " << operation.data_type << std::endl;
            // Handle the error case if necessary
            break;
        }
        break;
    case READ:
        switch (operation.data_type) {
        case MODBUS_DATA_TYPE_REGISTERS:
            rc = modbus_read_registers(umapServers.at(operation.server_key), operation.start_address, operation.no_of_addresses, uint16_buffer);
            if (rc != operation.no_of_addresses) {
                result |= -1;
                cerr << endl << "------------------- Error Message !---------------------" << endl;
                cerr << "ERROR modbus_read_registers:" << " Server Key: " << operation.server_key << " - Operation key: " << key << endl;
                diagLogJson(key,"Operation Error: ERROR modbus_read_registers:" + (string)" Server Key: " + operation.server_key + " - Operation key: " + key);

                if (rc == -1) {
                    print_current_WSAerror();
                    if (WSAGetLastError() != WSAENOTSOCK) { //WSAECONNABORTED
                        umapServersConnectionStatus[operation.server_key] = LOST_CONNECTION;
                    }
                    else if ((WSAGetLastError() == WSAENOTSOCK) && (umapServersConnectionStatus[operation.server_key] != LOST_CONNECTION)) {
                        umapServersConnectionStatus[operation.server_key] = NOT_CONNECTED;
                    }
                    else {}
                }
            }
            for (int i = 0; i < operation.no_of_addresses; i++) {
                uint16_myData[(operation.myData_index) + i].store(uint16_buffer[i]);
            }
            break;
        case MODBUS_DATA_TYPE_INPUT_REGISTERS:
            rc = modbus_read_input_registers(umapServers.at(operation.server_key), operation.start_address, operation.no_of_addresses, uint16_buffer);
            if (rc != operation.no_of_addresses) {
                result |= -1;
                cerr << endl << "------------------- Error Message !---------------------" << endl;
                cerr << "ERROR modbus_read_input_registers:" << " Server Key: " << operation.server_key << " - Operation key: " << key << endl;
                diagLogJson(key, "Operation Error: ERROR modbus_read_input_registers:" + (string)" Server Key: " + operation.server_key + " - Operation key: " + key);

                if (rc == -1) {
                    print_current_WSAerror();
                    if (WSAGetLastError() != WSAENOTSOCK) { //WSAECONNABORTED
                        umapServersConnectionStatus[operation.server_key] = LOST_CONNECTION;
                    }
                    else if ((WSAGetLastError() == WSAENOTSOCK) && (umapServersConnectionStatus[operation.server_key] != LOST_CONNECTION)) {
                        umapServersConnectionStatus[operation.server_key] = NOT_CONNECTED;
                    }
                    else {}
                }
            }
            for (int i = 0; i < operation.no_of_addresses; i++) {
                uint16_myData[(operation.myData_index) + i].store(uint16_buffer[i]);
            }
            break;
        case MODBUS_DATA_TYPE_BITS:
            rc = modbus_read_bits(umapServers.at(operation.server_key), operation.start_address, operation.no_of_addresses, uint8_buffer);
            if (rc != operation.no_of_addresses) {
                result |= -1;
                cerr << endl << "------------------- Error Message !---------------------" << endl;
                cerr << "ERROR modbus_read_bits:" << " Server Key: " << operation.server_key << " - Operation key: " << key << endl;
                diagLogJson(key, "Operation Error: ERROR modbus_read_bits:" + (string)" Server Key: " + operation.server_key + " - Operation key: " + key);
                if (rc == -1) {
                    print_current_WSAerror();
                    if (WSAGetLastError() != WSAENOTSOCK) { //WSAECONNABORTED
                        umapServersConnectionStatus[operation.server_key] = LOST_CONNECTION;
                    }
                    else if ((WSAGetLastError() == WSAENOTSOCK) && (umapServersConnectionStatus[operation.server_key] != LOST_CONNECTION)) {
                        umapServersConnectionStatus[operation.server_key] = NOT_CONNECTED;
                    }
                    else {}
                }
            }
            for (int i = 0; i < operation.no_of_addresses; i++) {
                uint8_myData[(operation.myData_index) + i].store(uint8_buffer[i]);
            }
            break;
        case MODBUS_DATA_TYPE_INPUT_BITS:
            rc = modbus_read_input_bits(umapServers.at(operation.server_key), operation.start_address, operation.no_of_addresses, uint8_buffer);
            if (rc != operation.no_of_addresses) {
                result |= -1;
                cerr << endl << "------------------- Error Message !---------------------" << endl;
                cerr << "ERROR modbus_read_input_bits:" << " Server Key: " << operation.server_key << " - Operation key: " << key << endl;
                diagLogJson(key,"Operation Error: ERROR modbus_read_input_bits:" + (string)" Server Key: " + operation.server_key + " - Operation key: " + key);

                if (rc == -1) {
                    print_current_WSAerror();
                    if (WSAGetLastError() != WSAENOTSOCK) { //WSAECONNABORTED
                        umapServersConnectionStatus[operation.server_key] = LOST_CONNECTION;
                    }
                    else if ((WSAGetLastError() == WSAENOTSOCK) && (umapServersConnectionStatus[operation.server_key] != LOST_CONNECTION)) {
                        umapServersConnectionStatus[operation.server_key] = NOT_CONNECTED;
                    }
                    else {}
                }
            }
            for (int i = 0; i < operation.no_of_addresses; i++) {
                uint8_myData[(operation.myData_index) + i].store(uint8_buffer[i]);
            }
            break;
        default:
            std::cerr << "Read area - Unsupported data type: " << operation.data_type << std::endl;
            break;


        }
        break;
    default:
        std::cerr << "Unsupported operation type: " << operation.operation_type << std::endl;
        break;
    }

    switch (operation.data_type) {
    case MODBUS_DATA_TYPE_INPUT_REGISTERS:
    case MODBUS_DATA_TYPE_REGISTERS:
        delete[] uint16_buffer;
        break;

    case MODBUS_DATA_TYPE_INPUT_BITS:
    case MODBUS_DATA_TYPE_BITS:
        delete[] uint8_buffer;
        break;
    default:
        std::cerr << "Unsupported data type: " << operation.data_type << std::endl;
        // Handle the error case
        break;
    }
    return result;
}

/// @brief Executes all operations.
/// @param operation_type The type of operation to execute.
/// @return Status code indicating success or failure.
int client_all_operations(uint8_t operation_type) {
    int rc = 0;
    for (const auto& key_operation : umapServerOperation) {
        if (!umapServers.count(key_operation.second.server_key)) {
            return 1;
        }
        if ((key_operation.second.operation_type == WRITE) && (operation_type == WRITE || operation_type == READ_WRITE)) {
            client_single_operation(key_operation.first);
        }
        else if ((key_operation.second.operation_type == READ && (operation_type == READ || operation_type == READ_WRITE))) {
            client_single_operation(key_operation.first);
        }
    }
    return 0;
}

/// @brief Executes all operations for a single server.
/// @param server_key The server key identifier.
/// @param operation_type The type of operation to execute.
/// @return Status code indicating success or failure.
int client_all_operations_single_server(string server_key, uint8_t operation_type) {
    for (const auto& key_operation : umapServerOperation) {
        if (server_key != key_operation.second.server_key) {
            continue;
        }
        if (!umapServers.count(key_operation.second.server_key)) {
            return 1;
        }
        if ((key_operation.second.operation_type == WRITE) && (operation_type == WRITE || operation_type == READ_WRITE)) {
            client_single_operation(key_operation.first);
        }
        else if ((key_operation.second.operation_type == READ && (operation_type == READ || operation_type == READ_WRITE))) {
            client_single_operation(key_operation.first);
        }
    }
    return 0;
}

/// @brief Executes all operation modes for a single server.
/// @param server_key The server key identifier.
/// @param operation_type The type of operation to execute.
/// @return Status code indicating success or failure.
int client_all_operations_modes_single_server(string server_key, uint8_t operation_type) {
    for (const auto& key_operation : umapServerOperation) {
        if (server_key != key_operation.second.server_key) {
            continue;
        }
        if (!umapServers.count(key_operation.second.server_key)) {
            return 1;
        }
        if (!key_operation.second.operation_start) {
            continue;
        }
        if ((key_operation.second.operation_type == WRITE) && (operation_type == WRITE || operation_type == READ_WRITE)) {
            int result = 0;
            result = client_single_operation(key_operation.first);
            if (result == 0) {
                umapServerOperation[key_operation.first].operation_execute_count += 1;
                SHM_updateOperationsExecuteCount(sharedData, key_operation.first, umapServerOperation[key_operation.first].operation_execute_count);
            }
        }
        else if ((key_operation.second.operation_type == READ && (operation_type == READ || operation_type == READ_WRITE))) {
            int result = 0;
            result = client_single_operation(key_operation.first);
            if (result == 0) {
                umapServerOperation[key_operation.first].operation_execute_count += 1;
                SHM_updateOperationsExecuteCount(sharedData, key_operation.first, umapServerOperation[key_operation.first].operation_execute_count);
            }
        }
    }
    return 0;
}

/// @brief Executes all operations for multiple servers.
/// @param server_keies A vector of server keys.
/// @param operation_type The type of operation to execute.
/// @return Status code indicating success or failure.
int client_all_operations_multi_servers(vector<string> server_keies, uint8_t operation_type) {
    int rc = 0;
    for (const auto& server_key : server_keies) {
        rc += client_all_operations_single_server(server_key, operation_type);
    }
    return rc;
}

/// @brief Executes all operations asynchronously.
/// @param operation_type The type of operation to execute.
/// @return Status code indicating success or failure.
int client_all_operations_async(uint8_t operation_type) {
    int rc = 0;
    std::vector<std::future<int>> futures;
    future<int> future;
    vector<string> servers;
    vector<string>::iterator itr;

    for (const auto& key_operation : umapServerOperation) {
        if (!umapServers.count(key_operation.second.server_key)) {
            return 1;
        }
        itr = find(servers.begin(), servers.end(), key_operation.second.server_key);
        if (itr == servers.end()) {
            servers.push_back(key_operation.second.server_key);
        }
        else {
            continue;
        }
        future = std::async(std::launch::async, client_all_operations_single_server, key_operation.second.server_key, operation_type);
        futures.push_back(std::move(future));
    }

    for (auto& future : futures) {
        future.get();  // Blocks until the future has completed
    }
    return 0;
}

/// @brief Executes all operation modes asynchronously.
/// @param operation_type The type of operation to execute.
/// @return Status code indicating success or failure.
int client_all_operations_modes_async(uint8_t operation_type) {
    int rc = 0;
    std::vector<std::future<int>> futures;
    future<int> future;
    vector<string> servers;
    vector<string>::iterator itr;

    for (const auto& key_operation : umapServerOperation) {
        if (!umapServers.count(key_operation.second.server_key)) {
            return 1;
        }
        itr = find(servers.begin(), servers.end(), key_operation.second.server_key);
        if (itr == servers.end()) {
            servers.push_back(key_operation.second.server_key);
        }
        else {
            continue;
        }
        future = std::async(std::launch::async, client_all_operations_modes_single_server, key_operation.second.server_key, operation_type);
        futures.push_back(std::move(future));
    }

    for (auto& future : futures) {
        future.get();  // Blocks until the future has completed
    }
    return 0;
}

/// @brief Connects a client to a server.
/// @param key The server key identifier.
/// @return Status code indicating success or failure.
int client_connect_server(string key) {
    //connect
    if (!umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return 1;
    }
    if (modbus_connect(umapServers[key]) == -1) {
        //fprintf(stderr, "Connection failed: %s\n", errno);
        cerr << "the server key : " << key << " Connection failed: " << modbus_strerror(errno) << endl;
        if (umapServersConnectionStatus[key] != LOST_CONNECTION) {
            umapServersConnectionStatus[key] = NOT_CONNECTED;
        }
        return 1;
    }
    umapServersConnectionStatus[key] = CONNECTED;
    return 0;
}

/// @brief Initializes and connects multiple servers from a JSON configuration.
/// @param servers JSON object containing server configurations.
void modbus_init_servers_and_connect_json(json& servers) {
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        client_init_server(it.key());
        client_connect_server(it.key());
    }
}

/// @brief Disconnects a client from a server.
/// @param key The server key identifier.
/// @return Status code indicating success or failure.
int client_disconnect_server(string key) {
    //close
    if (!umapServers.count(key)) {
        return 1;
    }
    modbus_close(umapServers[key]);
    umapServersConnectionStatus[key] = NOT_CONNECTED;
    return 0;
}

/// @brief Removes a server from the client configuration.
/// @param key The server key identifier.
/// @return Status code indicating success or failure.
int client_remove_server(string key) {
    //close
    //free
    //remove the server from umapServers
    if (!umapServers.count(key)) {
        return 1;
    }
    modbus_close(umapServers[key]);
    modbus_free(umapServers[key]);
    umapServersConnectionStatus.erase(key);
    umapServers.erase(key);
    return 0;
}

/// @brief Reconnects lost connection servers based on a mandatory flag.
/// @param mandatory A flag indicating whether the reconnection is mandatory.
/// @return Status code indicating success or failure.
int client_reconnect_lost_connection_servers(int mandatory) {
    //connect
    int noOfFailReconnect = 0;

    std::string jsonStringFull;
    json serverStatusControlJsonFull;
    if (S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE) == 0) {
        for (const auto& key_conStatus : umapServersConnectionStatus) {
            // Reconnect servers with lost connection and mandatory flag
            if ((key_conStatus.second == LOST_CONNECTION) && ((mandatory == umapServerConfig[key_conStatus.first].mandatory) || (mandatory == ALL_SERVERS))) {
                noOfFailReconnect += (client_connect_server(key_conStatus.first));  // Reconnect server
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

    for (const auto& key_conStatus : umapServersConnectionStatus) {
        if (!serverStatusControlJsonFull["statuses"][key_conStatus.first]["auto_reconnect"]) {
            continue;
        }
        if ((key_conStatus.second == LOST_CONNECTION) && ((mandatory == umapServerConfig[key_conStatus.first].mandatory) || (mandatory == ALL_SERVERS))) {
            noOfFailReconnect += client_connect_server(key_conStatus.first);
        }
    }
    return noOfFailReconnect;
}

/// @brief Reconnects disconnected servers based on a mandatory flag.
/// @param mandatory A flag indicating whether the reconnection is mandatory.
/// @return Status code indicating success or failure.
int client_reconnect_disconnected_servers(int mandatory) {
    //connect
    int noOfFailReconnect = 0;

    std::string jsonStringFull;
    json serverStatusControlJsonFull;
    if (S7_GetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE) == 0) {
        for (const auto& key_conStatus : umapServersConnectionStatus) {
            // Reconnect servers with lost connection and mandatory flag
            if ((key_conStatus.second == NOT_CONNECTED) && ((mandatory == umapServerConfig[key_conStatus.first].mandatory) || (mandatory == ALL_SERVERS))) {
                noOfFailReconnect += (client_connect_server(key_conStatus.first));  // Reconnect server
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

    for (const auto& key_conStatus : umapServersConnectionStatus) {
        if (!serverStatusControlJsonFull["statuses"][key_conStatus.first]["auto_reconnect"]) {
            continue;
        }
        if ((key_conStatus.second == NOT_CONNECTED) && ((mandatory == umapServerConfig[key_conStatus.first].mandatory) || (mandatory == ALL_SERVERS))) {
            noOfFailReconnect += client_connect_server(key_conStatus.first);
        }
    }
    return noOfFailReconnect;
}

/// @brief Disconnects multiple servers using a JSON configuration.
/// @param servers JSON object containing server configurations.
void disconnect_servers_json(json& servers) {
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        client_disconnect_server(it.key());
    }
}

/// @brief Validates the server configuration map.
/// @return A vector of validation errors, if any.
vector<string> is_valid_umapServerConfig() {
    vector<string> invalidConfig_ServerKeys;
    regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
    regex pattern_port("^(?:[1-9]\\d{0,3}|[1-5]\\d{4}|6(?:[0-4]\\d{3}|5(?:[0-4]\\d{2}|5(?:[0-2]\\d|3[0-5]))))$");
    regex pattern_server_name("^[a-zA-Z0-9.-]+$");
    regex pattern_positive_no("^[0-9]\\d*$");
    regex pattern_mandatory("^(0|1)$");
    regex pattern_auto_reconnect("^(0|1)$");

    for (const auto& key_serverConfig : umapServerConfig) {
        if (!regex_match(key_serverConfig.second.ip, pattern_ip)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
        if (!regex_match(to_string(key_serverConfig.second.port), pattern_port)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
        if (!regex_match(key_serverConfig.second.server_name, pattern_server_name)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
        if (!regex_match(to_string(key_serverConfig.second.timeout_sec), pattern_positive_no)) {
            invalidConfig_ServerKeys.push_back(key_serverConfig.first);
            continue;
        }
        if (!regex_match(to_string(key_serverConfig.second.timeout_usec), pattern_positive_no)) {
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

/// @brief Validates the server operation map.
/// @return A vector of validation errors, if any.
vector<string> is_valid_umapServerOperation() {
    vector<string> invalidConfig_OperationsKeys;
    regex pattern_server_key("^[a-zA-Z0-9.-]+$");
    regex pattern_positive_no("^[0-9]\\d*$");
    regex pattern_operation_type("^(0|1|2)$");
    regex pattern_operation_mode("^(0|1|2)$");
    regex pattern_boolean_value("^(0|1)$");

    for (const auto& key_operation : umapServerOperation) {
        if (!regex_match(key_operation.second.server_key, pattern_server_key)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.operation_type), pattern_operation_type)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.data_type), pattern_positive_no)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.start_address), pattern_positive_no)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }

        if (!regex_match(to_string(key_operation.second.no_of_addresses), pattern_positive_no)) {
            invalidConfig_OperationsKeys.push_back(key_operation.first);
            continue;
        }
        if (!regex_match(to_string(key_operation.second.myData_index), pattern_positive_no)) {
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

/// @brief Initializes Modbus client mappings from JSON configurations.
/// @param servers JSON object containing server configurations.
/// @param operations JSON object containing operation configurations.
/// @param serverIpsPtr Pointer to store server IP addresses.
/// @param serverNamesPtr Pointer to store server names.
void modbus_client_init_umaps_json(json& servers, json& operations, std::string** serverIpsPtr, std::string** serverNamesPtr) {
    int index = 0;
    std::string* serverNames = *serverNamesPtr;
    std::string* serverIps = *serverIpsPtr;
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        serverNames[index] = (*it)["server_name"];
        serverIps[index] = (*it)["ip"];
        umapServerConfig[it.key()].server_name = serverNames[index].c_str();
        umapServerConfig[it.key()].ip = serverIps[index].c_str();
        umapServerConfig[it.key()].port = (*it)["port"];
        umapServerConfig[it.key()].timeout_sec = (*it)["timeout_sec"];
        umapServerConfig[it.key()].timeout_usec = (*it)["timeout_usec"];
        umapServerConfig[it.key()].mandatory = (*it)["mandatory"];
        umapServerConfig[it.key()].auto_reconnect = (*it)["auto_reconnect"];
        index++;
    }

    for (json::iterator it = operations.begin(); it != operations.end(); ++it) {
        umapServerOperation[it.key()].server_key = (*it)["server_key"];
        umapServerOperation[it.key()].start_address = (*it)["start_address"];
        umapServerOperation[it.key()].no_of_addresses = (*it)["no_of_addresses"];
        umapServerOperation[it.key()].data_type = (*it)["data_type"];
        umapServerOperation[it.key()].operation_type = (*it)["operation_type"];
        umapServerOperation[it.key()].myData_index = (*it)["myData_index"];
        umapServerOperation[it.key()].on_write_new_value = (*it)["on_write_new_value"];
        umapServerOperation[it.key()].operation_mode = (*it)["operation_mode"];
        umapServerOperation[it.key()].cyclic_time = (*it)["cyclic_time"];
        umapServerOperation[it.key()].on_change_bool_index = (*it)["on_change_bool_index"];
    }


}

/// @brief Disconnects and removes Modbus servers based on JSON configuration.
/// @param servers JSON object containing the servers to be disconnected and removed.
void modbus_disconnect_servers_and_remove_json(json& servers) {
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        client_disconnect_server(it.key());
        client_remove_server(it.key());
    }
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
                client_connect_server(key_conStatus.first);
            }
            else if (serverStatusControlJsonFull["statuses"][key_conStatus.first]["connect_control"] == "disconnect") {
                serverStatusControlJsonFull["statuses"][key_conStatus.first]["done"] = true;
                int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_CONN_CONTROL, serverStatusControlJsonFull, SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE);
                if (size) {
                    S7_SetDIntAt(sharedData, SHM_DIAG_CONN_CONTROL_SIZE, size);
                }
                client_disconnect_server(key_conStatus.first);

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

        for (const auto& key_operation : umapServerOperation) {
            if (serverStatusControlJsonFull["statuses"][key_operation.first]["done"]) {
                continue;
            }
            if (serverStatusControlJsonFull["statuses"][key_operation.first]["execute_command"] == "execute_once") {
                serverStatusControlJsonFull["statuses"][key_operation.first]["done"] = true;
                int size = storeJsonInSharedMemory(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL, serverStatusControlJsonFull, SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE);
                if (size) {
                    S7_SetDIntAt(sharedData, SHM_DIAG_OP_EXECUTE_CONTROL_SIZE, size);
                }
                umapServerOperation[key_operation.first].operation_start = 1;
                if (umapServerOperation[key_operation.first].operation_mode == MODE_REPEAT_CYCLIC) {
                    umapServerOperation[key_operation.first].current_time = std::chrono::high_resolution_clock::now();
                }
            }
            else {}

        }
    }
}


#endif