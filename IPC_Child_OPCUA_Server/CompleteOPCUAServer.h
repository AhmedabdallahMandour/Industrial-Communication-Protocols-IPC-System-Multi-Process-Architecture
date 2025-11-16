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
#include <bitset>

#include "S7/s7.h"
#include <sstream>
#include <fstream>
#include <open62541.h>
#include <algorithm>
#include "../Dependencies/nlohmann/json.hpp"
#include <Windows.h>

// a global instance of std::mutex to protect global variable
std::mutex myMutex;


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

const size_t sizeOfEachType = 100;
byte        myData_byte[sizeOfEachType];
int16_t     myData_int16[sizeOfEachType];
int32_t     myData_int32[sizeOfEachType];
long long   myData_longlong[sizeOfEachType];
float        myData_float[sizeOfEachType];
bool          myData_bit[sizeOfEachType];
uint8_t      myData_string_data[sizeOfEachType][110];
int          myData_string_len[sizeOfEachType];

// operation modes 
#define MODE_REPEAT_CONTINUOUS      0 
#define MODE_REPEAT_CYCLIC          1
#define MODE_SYNC_WITH_PARENT       2 // sync with flag in shared memory with the parent (rising edge bit flag)
#define ERROR_MASTER_LOST_CONNECTION 599878
#define ERROR_TIMEOUT_CONNECTION     599884

// Constants for server status
#define RUNNING        1
#define STOP           0

////#define S7_MY_DATA_TYPE_UINT
//#define S7_MY_DATA_TYPE_REAL
//
//#ifdef S7_MY_DATA_TYPE_UINT
//    uint16_t s7_myData[1000];
//#elif defined S7_MY_DATA_TYPE_BYTE
//    uint8_t s7_myData[1000];
//#elif defined S7_MY_DATA_TYPE_REAL
//    float s7_myData[1000];
//#endif

using namespace std;

// Structure for server settings
typedef struct {
    string server_name;            // server name
    int port;                           // server port
    int no_of_custom_nameSpaces;
    vector<string> custom_nameSpaces;
    vector<uint16_t> custom_nameSpaces_index;
    bool mandatory;                     // server mandatory
    int status;                         // server RUNNING or STOP
}server_setting_t;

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
// Structure for node settings
typedef struct {
    int ref;                             // node reference
    string server_key;
    string display_name;
    id_node_t node_id;
    id_t name_space;
    int data_type;
    int access_level_mask;  //0 read - 1 write - 2 read/write
    int myData_index;
}node_setting_t;
// Enum for server setting validation
enum class serverSettingValidation {
    valid_server,
    invalid_server_not_found,
    invalid_server_key,
    invalid_server_name,
    invalid_server_key_uniqueness,
    invalid_server_name_uniqueness,
    invalid_server_port_uniqueness,
    invalid_server_ip,
    invalid_server_port,
    invalid_server_indication_timeout_sec,
    invalid_server_indication_timeout_usec,
    invalid_server_no_of_connection,
    invalid_server_mandatory,
    invalid_server_id_uniqueness,
    invalid_server_id,
    invalid_server_start_address_bits,
    invalid_server_start_address_input_bits,
    invalid_server_start_address_registers,
    invalid_server_start_address_input_registers,
    invalid_server_no_of_bits,
    invalid_server_no_of_input_bits,
    invalid_server_no_of_registers,
    invalid_server_no_of_input_registers,
    invalid_server_status,
};

enum class nodeSettingValidation {
    valid_node,
    invalid_node_key,
    invalid_node_key_uniqueness,
    invalid_node_display_name,
    invalid_node_name_space_not_found,
    invalid_node_server_not_found,
    invalid_node_no_of_addresses,
    invalid_node_access_level_mask,
    invalid_node_data_type,
    invalid_node_ref_uniqueness,
    invalid_node_ref,
    invalid_node_id_uniqueness_per_name_space,
    invalid_node_name_space_value,
    invalid_node_id_value,
    invalid_node_status,
    invalid_node_id_enable_value,
    invalid_node_name_space_enable_value,
    invalid_node_data_index
};


unordered_map<string, server_setting_t> umapServerSetting;
unordered_map<string, node_setting_t> umapNodeSetting;
unordered_map<string, std::unique_ptr<std::mutex>> umapNodeDataMutex;

unordered_map<string, UA_Server*> umapServers;
unordered_map<string, UA_ServerConfig*> umapServersConfig;

//extra functions (parent child sync - diag - operations modes - ...etc) ===> Begin

const wchar_t* SHM_NAME;

const wchar_t* OPCUA_EVENT_START;
const wchar_t* OPCUA_EVENT_END;
const wchar_t* OPCUA_EVENT_ACK;

#define SHM_VALUE_START_INDEX                           14
#define SHM_DIAG_CONN_CLIENTS_INDEX                     4050
#define SHM_DIAG_SERVER_STATUS_INDEX                    4066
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

bool readyToOperate = false;
bool readyToStop = false;

// Define the total size needed for the buffer
//const size_t sizeOfEachType = 1000; // as in CompleteS7.h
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

SharedMemoryQueue* diagQueuep;



byte* sharedData;
byte* sharedDataConfig;

json serJson;
json nodeJson;
 

//Function to Sync with the Parent
void syncWithTheParent();
void logNewActionJson(const std::string& title, const std::string& description);
void logActionJson(const std::string& title, const std::string& description);
/**
 * @brief Prints the current Windows Sockets error.
 */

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

// Logs an action in JSON format, with a title, description, and the current timestamp.
// It increments a diagnostic count, creates a JSON entry, and pushes it to the diagnostic queue.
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

// Store JSON in shared memory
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





// Function to add an integer variable with a numerical Node ID
void addVariable_idString(string key, char* nodeId, char* name, UA_UInt16 nsIndex, int dataType, UA_UInt32 accessLevel) {
    UA_VariableAttributes attr = UA_VariableAttributes_default;

    switch (dataType) {
    case PLC_DATA_TYPE_BYTE: {
        UA_Byte varCopy = myData_byte[umapNodeSetting[key].myData_index];
        UA_Variant_setScalar(&attr.value, &varCopy, &UA_TYPES[UA_TYPES_BYTE]);
        break;
    }
    case PLC_DATA_TYPE_INT: {
        UA_Int16 varCopy = myData_int16[umapNodeSetting[key].myData_index];
        UA_Variant_setScalar(&attr.value, &varCopy, &UA_TYPES[UA_TYPES_INT16]);
        break;
    }
    case PLC_DATA_TYPE_DINT: {
        UA_Int32 varCopy = myData_int32[umapNodeSetting[key].myData_index];
        UA_Variant_setScalar(&attr.value, &varCopy, &UA_TYPES[UA_TYPES_INT32]);
        break;
    }
    case PLC_DATA_TYPE_LONGLONG: {
        UA_Int64 varCopy = myData_longlong[umapNodeSetting[key].myData_index];
        UA_Variant_setScalar(&attr.value, &varCopy, &UA_TYPES[UA_TYPES_INT64]);
        break;
    }
    case PLC_DATA_TYPE_REAL: {
        UA_Float varCopy = myData_float[umapNodeSetting[key].myData_index];
        UA_Variant_setScalar(&attr.value, &varCopy, &UA_TYPES[UA_TYPES_FLOAT]);
        break;
    }
    case PLC_DATA_TYPE_BIT: {
        UA_Boolean varCopy = myData_bit[umapNodeSetting[key].myData_index];
        UA_Variant_setScalar(&attr.value, &varCopy, &UA_TYPES[UA_TYPES_BOOLEAN]);
        break;
    }
    case PLC_DATA_TYPE_STRING: {
        size_t index = umapNodeSetting[key].myData_index;
        int strLen = myData_string_len[index];
        char strBuffer[110] = { 0 };
        for (int i = 0; i < strLen && i < 109; i++) {
            strBuffer[i] = myData_string_data[index][i];
        }
        strBuffer[strLen] = '\0';
        UA_String uaStr = UA_STRING_ALLOC(strBuffer);
        UA_Variant_setScalar(&attr.value, &uaStr, &UA_TYPES[UA_TYPES_STRING]);
        break;
    }
    default:
        std::cerr << "Unsupported data type: " << dataType << std::endl;
        return;
    }

    attr.displayName = UA_LOCALIZEDTEXT((char*)"en-US", name);
    attr.accessLevel = accessLevel;

    UA_Server_addVariableNode(umapServers[umapNodeSetting[key].server_key],
        UA_NODEID_STRING(nsIndex, nodeId),
        UA_NODEID_NUMERIC(0, UA_NS0ID_OBJECTSFOLDER), // Parent: Objects folder
        UA_NODEID_NUMERIC(0, UA_NS0ID_HASCOMPONENT),  // Relationship
        UA_QUALIFIEDNAME(nsIndex, name), // Browse name
        UA_NODEID_NUMERIC(0, UA_NS0ID_BASEDATAVARIABLETYPE),
        attr, nullptr, nullptr);
}
void addVariable_idNum(string key, UA_Int32 nodeId, char* name, UA_UInt16 nsIndex, int dataType, UA_UInt32 accessLevel) {
    UA_VariableAttributes attr = UA_VariableAttributes_default;

    switch (dataType) {
    case PLC_DATA_TYPE_BYTE: {
        UA_Byte varCopy = myData_byte[umapNodeSetting[key].myData_index];
        UA_Variant_setScalar(&attr.value, &varCopy, &UA_TYPES[UA_TYPES_BYTE]);
        break;
    }
    case PLC_DATA_TYPE_INT: {
        UA_Int16 varCopy = myData_int16[umapNodeSetting[key].myData_index];
        UA_Variant_setScalar(&attr.value, &varCopy, &UA_TYPES[UA_TYPES_INT16]);
        break;
    }
    case PLC_DATA_TYPE_DINT: {
        UA_Int32 varCopy = myData_int32[umapNodeSetting[key].myData_index];
        UA_Variant_setScalar(&attr.value, &varCopy, &UA_TYPES[UA_TYPES_INT32]);
        break;
    }
    case PLC_DATA_TYPE_LONGLONG: {
        UA_Int64 varCopy = myData_longlong[umapNodeSetting[key].myData_index];
        UA_Variant_setScalar(&attr.value, &varCopy, &UA_TYPES[UA_TYPES_INT64]);
        break;
    }
    case PLC_DATA_TYPE_REAL: {
        UA_Float varCopy = myData_float[umapNodeSetting[key].myData_index];
        UA_Variant_setScalar(&attr.value, &varCopy, &UA_TYPES[UA_TYPES_FLOAT]);
        break;
    }
    case PLC_DATA_TYPE_BIT: {
        UA_Boolean varCopy = myData_bit[umapNodeSetting[key].myData_index];
        UA_Variant_setScalar(&attr.value, &varCopy, &UA_TYPES[UA_TYPES_BOOLEAN]);
        break;
    }
    case PLC_DATA_TYPE_STRING: {
        size_t index = umapNodeSetting[key].myData_index;
        int strLen = myData_string_len[index];
        char strBuffer[110] = { 0 };
        for (int i = 0; i < strLen && i < 109; i++) {
            strBuffer[i] = myData_string_data[index][i];
        }
        strBuffer[strLen] = '\0';
        UA_String uaStr = UA_STRING_ALLOC(strBuffer);
        UA_Variant_setScalar(&attr.value, &uaStr, &UA_TYPES[UA_TYPES_STRING]);
        break;
    }
    default:
        std::cerr << "Unsupported data type: " << dataType << std::endl;
        return;
    }

    attr.displayName = UA_LOCALIZEDTEXT((char*)"en-US", name);
    attr.accessLevel = accessLevel;

    UA_Server_addVariableNode(umapServers[umapNodeSetting[key].server_key],
        UA_NODEID_NUMERIC(nsIndex, nodeId),
        UA_NODEID_NUMERIC(0, UA_NS0ID_OBJECTSFOLDER), // Parent: Objects folder
        UA_NODEID_NUMERIC(0, UA_NS0ID_HASCOMPONENT),  // Relationship
        UA_QUALIFIEDNAME(nsIndex, name), // Browse name
        UA_NODEID_NUMERIC(0, UA_NS0ID_BASEDATAVARIABLETYPE),
        attr, nullptr, nullptr);
}


















/**
 * @brief Configures a server with the specified key.
 *
 * @param key The unique key of the server configuration to be applied.
 *
 * @return 0 if successful, 1 if the server is already configured or if there was an error during configuration.
 */
int server_configure(string key) {
    //init the server and store to umapServerSetting
    if (!umapServerSetting.count(key)) {
        return 1;
    }
    if (umapServers.count(key) && umapServersConfig.count(key)) {
        cerr << endl << "Server key:" << key << " is already configured !!" << endl;
        return 1;
    }
    umapServers[key] = UA_Server_new();
    umapServersConfig[key] = UA_Server_getConfig(umapServers[key]);
    umapServersConfig[key]->logging->log = nullptr; // disable looging messages in terminal
    UA_ServerConfig_setMinimal(umapServersConfig[key], umapServerSetting[key].port, nullptr);
    UA_UInt16 nsIndex = 0;
    for (size_t i = 0; i < umapServerSetting[key].no_of_custom_nameSpaces; i++)
    {
        nsIndex = UA_Server_addNamespace(umapServers[key], umapServerSetting[key].custom_nameSpaces[i].c_str());
        umapServerSetting[key].custom_nameSpaces_index.push_back(nsIndex);
    }

    for (const auto& key_nodeSetting : umapNodeSetting) {
        if (key_nodeSetting.second.server_key == key) {
            
            if (key_nodeSetting.second.name_space.typeString.enable) {
                bool found = false;
                for (size_t i = 0; i < umapServerSetting[key].no_of_custom_nameSpaces; i++)
                {
                    if (umapServerSetting[key].custom_nameSpaces[i] == key_nodeSetting.second.name_space.typeString.value) {
                        //  add the node umapServerSetting[key].custom_nameSpaces_index[i]
                        if (key_nodeSetting.second.node_id.typeString.enable) {
                            addVariable_idString(key_nodeSetting.first,
                                (char*) key_nodeSetting.second.node_id.typeString.value.c_str(),
                                (char*) key_nodeSetting.second.display_name.c_str(),
                                umapServerSetting[key].custom_nameSpaces_index[i],
                                key_nodeSetting.second.data_type,
                                key_nodeSetting.second.access_level_mask == 0? UA_ACCESSLEVELMASK_READ:
                                    key_nodeSetting.second.access_level_mask == 1? UA_ACCESSLEVELMASK_WRITE:
                                    (UA_ACCESSLEVELMASK_READ | UA_ACCESSLEVELMASK_WRITE));
                        }
                        else {
                            addVariable_idNum(key_nodeSetting.first,
                                key_nodeSetting.second.node_id.typeNum,
                                (char*)key_nodeSetting.second.display_name.c_str(),
                                umapServerSetting[key].custom_nameSpaces_index[i],
                                key_nodeSetting.second.data_type,
                                key_nodeSetting.second.access_level_mask == 0 ? UA_ACCESSLEVELMASK_READ :
                                key_nodeSetting.second.access_level_mask == 1 ? UA_ACCESSLEVELMASK_WRITE :
                                (UA_ACCESSLEVELMASK_READ | UA_ACCESSLEVELMASK_WRITE));
                        }
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    diagLogJson(key_nodeSetting.first, "The Node Custom Name Space not found in the server key: " + key);
                }
            }
            else {
                if (key_nodeSetting.second.name_space.typeNum > umapServerSetting[key].no_of_custom_nameSpaces+1) {
                    diagLogJson(key_nodeSetting.first, "The Node Custom Name Space Number not found in the server key: " + key);
                }
                else if(key_nodeSetting.second.name_space.typeNum <= 0) {
                    diagLogJson(key_nodeSetting.first, "The Node Custom Name Space Number is invalid in the server key: " + key);
                }
                else {
                    //  add the node with key_nodeSetting.second.name_space.typeNum
                    if (key_nodeSetting.second.node_id.typeString.enable) {
                        addVariable_idString(key_nodeSetting.first,
                            (char*)key_nodeSetting.second.node_id.typeString.value.c_str(),
                            (char*)key_nodeSetting.second.display_name.c_str(),
                            key_nodeSetting.second.name_space.typeNum,
                            key_nodeSetting.second.data_type,
                            key_nodeSetting.second.access_level_mask == 0 ? UA_ACCESSLEVELMASK_READ :
                            key_nodeSetting.second.access_level_mask == 1 ? UA_ACCESSLEVELMASK_WRITE :
                            (UA_ACCESSLEVELMASK_READ | UA_ACCESSLEVELMASK_WRITE));
                    }
                    else {
                        addVariable_idNum(key_nodeSetting.first,
                            key_nodeSetting.second.node_id.typeNum,
                            (char*)key_nodeSetting.second.display_name.c_str(),
                            key_nodeSetting.second.name_space.typeNum,
                            key_nodeSetting.second.data_type,
                            key_nodeSetting.second.access_level_mask == 0 ? UA_ACCESSLEVELMASK_READ :
                            key_nodeSetting.second.access_level_mask == 1 ? UA_ACCESSLEVELMASK_WRITE :
                            (UA_ACCESSLEVELMASK_READ | UA_ACCESSLEVELMASK_WRITE));
                    }
                }
            }
        }
    }
    return 0;
}


/**
 * @brief Starts the server specified by key.
 *
 * @param key The unique key of the server configuration.
 *
 * @return 0 if successful, 1 if the server is already running or if there was an error starting the server.
 */
int server_start(string key) {
    if (umapServerSetting[key].status == RUNNING) {
        cerr << "Server key: " << key << " is already running !!" << endl;
        return 1;
    }

    if (!umapServers.count(key) && umapServerSetting[key].status == RUNNING) {
        cerr << "server key: " << key << " socket not exist or closed" << endl;
        return 1;
    }


    umapServerSetting[key].status = RUNNING;
    UA_Boolean running = UA_TRUE;
    UA_Server_run_startup(umapServers[key]);
    while (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] != PROCESS_CONTROL_TERMINATE) {
        if (sharedData[SHM_DIAG_PROCESS_CONTROL_INDEX] == PROCESS_CONTROL_START) {
            UA_Server_run_iterate(umapServers[key], &running);
            Sleep(100);
        }
        else {
            break;
        }
    }
    //UA_Server_run_shutdown(umapServers[key]);
    //UA_Server_delete(umapServers[key]);
    return 0;
}

/**
 * @brief Stops and removes the server specified by key.
 *
 * @param key The unique key of the server configuration.
 *
 * @return 0 if successful, 1 if the server is already stopped and removed or if there was an error stopping or removing the server.
 */
int server_stop_remove(string key) {
    if ((umapServerSetting[key].status == STOP) && !umapServers.count(key)) {
        cerr << "Server key: " << key << " is already stopped and removed !!" << endl;
        return 1;
    }
    if (umapServers.count(key)) {
        UA_Server_run_shutdown(umapServers[key]);
        UA_Server_delete(umapServers[key]);
        umapServerSetting[key].status = STOP;
        umapServers.erase(key);
        umapServersConfig.erase(key);
    }

    return 0;
}

/**
 * @brief Stops and removes all servers.
 *
 * @return 0 if successful, 1 if there are no servers configured.
 */
int all_servers_stop_remove() {
    if (umapServerSetting.empty()) {
        cerr << "There's no server. Please insert one by using \"server_add_configuration\" function" << endl;
        return 1;
    }
    for (const auto& key_serverSetting : umapServerSetting) {
        server_stop_remove(key_serverSetting.first);
    }
    return 0;
}

/**
 * @brief Starts the server specified by key in a non-blocking manner.
 *
 * @param key The unique key of the server configuration.
 *
 * @return 0 if successful, 1 if the server is already running or if there was an error starting the server.
 */
int server_start_nonblocking(string key) {
    if (umapServerSetting[key].status == RUNNING) {
        cerr << "Server key: " << key << " is already running !!" << endl;
        return 1;
    }
    std::thread server(server_start, key);
    server.detach();
    return 0;
}

/**
 * @brief Starts the server specified by key in a blocking manner.
 *
 * @param key The unique key of the server configuration.
 *
 * @return 0 if successful, 1 if the server is already running or if there was an error starting the server.
 */
int server_start_blocking(string key) {
    if (umapServerSetting[key].status == RUNNING) {
        cerr << "Server key: " << key << " is already running !!" << endl;
        return 1;
    }
    std::thread server(server_start, key);
    server.join();
    return 0;
}

/**
 * @brief Configures and starts the server specified by key.
 *
 * @param key The unique key of the server configuration.
 *
 * @return 0 if successful, 1 if there was an error configuring or starting the server.
 */
int server_configure_start(string key) {
    server_configure(key);
    server_start(key);
    return 0;
}

/**
 * @brief Configures and starts the server specified by key in a non-blocking manner.
 *
 * @param key The unique key of the server configuration.
 *
 * @return 0 if successful, 1 if there was an error configuring or starting the server.
 */
int server_configure_start_nonblocking(string key) {
    server_configure(key);
    std::thread server(server_start, key);
    server.detach();
    return 0;
}

/**
 * @brief Configures and starts the server specified by key in a blocking manner.
 *
 * @param key The unique key of the server configuration.
 *
 * @return 0 if successful, 1 if there was an error configuring or starting the server.
 */
int server_configure_start_blocking(string key) {
    server_configure(key);
    std::thread server(server_start, key);
    server.join();
    return 0;
}

/**
 * @brief Configures all servers to start in non-blocking mode.
 *
 * @return 0 if successful, 1 if there are no servers configured.
 */
int all_servers_configure_start_nonblocking() {
    if (umapServerSetting.empty()) {
        cerr << "There's no server. Please insert one by using \"server_add_configuration\" function" << endl;
        return 1;
    }
    for (const auto& key_serverSetting : umapServerSetting) {
        server_configure_start_nonblocking(key_serverSetting.first);
    }
    return 0;
}

/**
 * @brief Retrieves the status of the server specified by key.
 *
 * @param key The unique key of the server configuration.
 *
 * @return The status of the server (RUNNING or STOP) if successful, -1 if the server key doesn't exist.
 */
int get_server_status(string key) {
    if (!umapServerSetting.count(key)) {
        cerr << "Server key: " << key << " doesn't exist !!" << endl;
        return -1;
    }
    return umapServerSetting[key].status;
}


/**
 * @brief Adds a new server configuration from JSON.
 *
 * @param key The unique key for the server configuration.
 * @param server_name The name of the server.
 * @param ip The IP address of the server.
 * @param port The port number of the server.
 * @param indication_timeout_sec The timeout value in seconds.
 * @param indication_timeout_usec The timeout value in microseconds.
 * @param no_of_connection The number of connections.
 * @param mandatory Whether the server is mandatory or not.
 * @param start_address_bits The starting address for bits.
 * @param start_address_input_bits The starting address for input bits.
 * @param start_address_registers The starting address for registers.
 * @param start_address_input_registers The starting address for input registers.
 * @param no_of_bits The number of bits.
 * @param no_of_input_bits The number of input bits.
 * @param no_of_registers The number of registers.
 * @param no_of_input_registers The number of input registers.
 *
 * @return The validation result.
 */
serverSettingValidation server_add_configuration_json(json& servers)
{

    serverSettingValidation validationResult = serverSettingValidation::valid_server;
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        string key = it.key();
        string server_name = (*it)["server_name"];
        int port = (*it)["port"];
        int no_of_custom_nameSpaces = ((*it)["custom_nameSpaces"]).size();
        vector<string> custom_nameSpaces;
        for (int i = 0; i < no_of_custom_nameSpaces; i++) {
            custom_nameSpaces.push_back((*it)["custom_nameSpaces"][i]);
        }
        bool mandatory = (*it)["mandatory"];
        
        //validation and insert
        if (umapServerSetting.count(key)) {
            cerr << "Server key: " << key << " is already exists !!" << endl;
            return serverSettingValidation::invalid_server_not_found;
        }
        validationResult = serverSettingValidation::valid_server;
        regex pattern_port("^(?:[1-9]\\d{0,3}|[1-5]\\d{4}|6(?:[0-4]\\d{3}|5(?:[0-4]\\d{2}|5(?:[0-2]\\d|3[0-5]))))$");
        regex pattern_server_name("^[a-zA-Z0-9.-]+$");
        regex pattern_positive_no("^[0-9]\\d*$");
        regex pattern_positive_no_nonzero("^[1-9]\\d*$");
        regex pattern_mandatory("^(0|1)$");
        regex pattern_server_status("^(0|1)$");

        for (const auto& key_serverSetting : umapServerSetting) {
            if (key_serverSetting.first == key) {
                validationResult = serverSettingValidation::invalid_server_key_uniqueness;
            }
            if (key_serverSetting.second.server_name == server_name) {
                validationResult = serverSettingValidation::invalid_server_name_uniqueness;
            }
            if ( key_serverSetting.second.port == port ) {
                validationResult = serverSettingValidation::invalid_server_port_uniqueness;
            }
        }
        if (!regex_match(server_name, pattern_server_name)) {

            validationResult = serverSettingValidation::invalid_server_name;
        }
        if (!regex_match(to_string(port), pattern_port)) {
            validationResult = serverSettingValidation::invalid_server_port;
        }
        if (!regex_match(to_string(INT(mandatory)), pattern_mandatory)) {
            validationResult = serverSettingValidation::invalid_server_mandatory;
        }
        if (!regex_match(to_string(no_of_custom_nameSpaces), pattern_positive_no)) {
            validationResult = serverSettingValidation::invalid_server_no_of_input_registers;
        }
        vector<uint16_t> custom_nameSpaces_index;
        if (validationResult == serverSettingValidation::valid_server) {
            umapServerSetting[key] = {
                                server_name,
                                port,
                                no_of_custom_nameSpaces,
                                custom_nameSpaces,
                                custom_nameSpaces_index,
                                mandatory,
                                STOP };
        }
        else {
            cerr << "Validation Error Code (" << INT(validationResult) << ") - server Key : " << key << endl;
        }
    }
    return validationResult;

}

nodeSettingValidation node_add_configuration_json(json& nodes)
{

    nodeSettingValidation validationResult = nodeSettingValidation::valid_node;
    for (json::iterator it = nodes.begin(); it != nodes.end(); ++it) {
        string key = it.key();
        int ref = (*it)["ref"];
        string server_key = (*it)["server_key"];
        string display_name = (*it)["display_name"];
        bool name_space_typeString_enable = (*it)["name_space"]["typeString"]["enable"];
        string name_space_typeString_value = (*it)["name_space"]["typeString"]["value"];
        int name_space_typeNum = (*it)["name_space"]["typeNum"];

        bool node_id_typeString_enable = (*it)["node_id"]["typeString"]["enable"];
        string node_id_typeString_value = (*it)["node_id"]["typeString"]["value"];
        int node_id_typeNum = (*it)["node_id"]["typeNum"];
        int node_id_no_of_addresses = (*it)["node_id"]["no_of_addresses"];
        int data_type = (*it)["data_type"];
        int access_level_mask = (*it)["access_level_mask"];
        int myData_index = (*it)["myData_index"];

        //validation and insert
                //validation and insert
        if (umapNodeSetting.count(key)) {
            cerr << "Node key: " << key << " is already exists !!" << endl;
            return nodeSettingValidation::invalid_node_key;
        }

        if (!umapServerSetting.count(server_key)) {
            cerr << "Server key: " << server_key << " is not exists !!" << endl;
            return nodeSettingValidation::invalid_node_server_not_found;
        }
        validationResult = nodeSettingValidation::valid_node;
        regex pattern_port("^(?:[1-9]\\d{0,3}|[1-5]\\d{4}|6(?:[0-4]\\d{3}|5(?:[0-4]\\d{2}|5(?:[0-2]\\d|3[0-5]))))$");
        regex pattern_string("^[a-zA-Z0-9.-]+$");
        regex pattern_positive_no("^[0-9]\\d*$");
        regex pattern_positive_no_nonzero("^[1-9]\\d*$");
        regex pattern_data_type("^(1|2|3|4|5|6|7)$");
        regex pattern_access_level_mask("^(0|1|2)$");
        regex pattern_boolean("^(0|1)$");

        for (const auto& key_nodeSetting : umapNodeSetting) {
            if (key_nodeSetting.first == key) {
                validationResult = nodeSettingValidation::invalid_node_key_uniqueness;
            }
            if (key_nodeSetting.second.ref == ref) {
                validationResult = nodeSettingValidation::invalid_node_ref_uniqueness;
            }
            if (node_id_typeString_enable) {
                if ((key_nodeSetting.second.node_id.typeString.value == node_id_typeString_value)
                    && (    (key_nodeSetting.second.name_space.typeNum == name_space_typeNum)
                            || (key_nodeSetting.second.name_space.typeString.value == name_space_typeString_value)
                       )
                   ) {
                    validationResult = nodeSettingValidation::invalid_node_id_uniqueness_per_name_space;
                }
            }
            else {
                if ((key_nodeSetting.second.node_id.typeNum == node_id_typeNum)
                    && ((key_nodeSetting.second.name_space.typeNum == name_space_typeNum)
                        || (key_nodeSetting.second.name_space.typeString.value == name_space_typeString_value)
                        )
                    ) {
                    validationResult = nodeSettingValidation::invalid_node_id_uniqueness_per_name_space;
                }
            }
        }

        if (!regex_match(display_name, pattern_string)) {

            validationResult = nodeSettingValidation::invalid_node_display_name;
        }
        if (!regex_match(to_string(node_id_no_of_addresses), pattern_positive_no_nonzero)) {
            validationResult = nodeSettingValidation::invalid_node_no_of_addresses;
        }
        if (!regex_match(to_string(access_level_mask), pattern_access_level_mask)) {
            validationResult = nodeSettingValidation::invalid_node_access_level_mask;
        }
        if (!regex_match(to_string(data_type), pattern_data_type)) {
            validationResult = nodeSettingValidation::invalid_node_data_type;
        }
        if (!regex_match(to_string(myData_index), pattern_positive_no)) {
            validationResult = nodeSettingValidation::invalid_node_data_index;
        }
        if (!regex_match(to_string(INT(node_id_typeString_enable)), pattern_boolean)) {
            validationResult = nodeSettingValidation::invalid_node_id_enable_value;
        }
        if (!regex_match(to_string(INT(name_space_typeString_enable)), pattern_boolean)) {
            validationResult = nodeSettingValidation::invalid_node_name_space_enable_value;
        }

        if (node_id_typeString_enable) {
            if (!regex_match(node_id_typeString_value, pattern_string)) {
                validationResult = nodeSettingValidation::invalid_node_id_value;
            }
        }
        else {
            if (!regex_match(to_string(node_id_typeNum), pattern_positive_no)) {
                validationResult = nodeSettingValidation::invalid_node_id_value;
            }
        }

        if (name_space_typeString_enable) {
            if (!regex_match(name_space_typeString_value, pattern_string)) {
                validationResult = nodeSettingValidation::invalid_node_name_space_value;
            }
        }
        else {
            if (!regex_match(to_string(name_space_typeNum), pattern_positive_no)) {
                validationResult = nodeSettingValidation::invalid_node_name_space_value;
            }
        }

        if (validationResult == nodeSettingValidation::valid_node) {
            umapNodeSetting[key].ref = ref;
            umapNodeSetting[key].server_key = server_key;
            umapNodeSetting[key].display_name = display_name;
            umapNodeSetting[key].name_space.typeNum = name_space_typeNum;
            umapNodeSetting[key].name_space.typeString.enable = name_space_typeString_enable;
            umapNodeSetting[key].name_space.typeString.value = name_space_typeString_value;
            umapNodeSetting[key].node_id.typeNum = node_id_typeNum;
            umapNodeSetting[key].node_id.no_of_addresses = node_id_no_of_addresses;
            umapNodeSetting[key].node_id.typeString.enable = node_id_typeString_enable;
            umapNodeSetting[key].node_id.typeString.value = node_id_typeString_value;
            umapNodeSetting[key].data_type = data_type;
            umapNodeSetting[key].access_level_mask = access_level_mask;
            umapNodeSetting[key].myData_index = myData_index;
        }
        else {
            cerr << "Validation Error Code (" << INT(validationResult) << ") - node Key : " << key << endl;
        }
    }
    return validationResult;

}

/**
 * @brief Retrieves a server configuration.
 *
 * @param key The unique key of the server configuration to be retrieved.
 *
 * @return The server configuration.
 */
server_setting_t get_server_configuration(string key) {
    if (!umapServerSetting.count(key)) {
        cerr << "Server key: " << key << " doesn't exist !!" << endl;
        return server_setting_t();
    }
    return umapServerSetting[key];
}

std::string getCurrentDateTime() {
    char text[30];
    chrono::system_clock::time_point currentTime = std::chrono::system_clock::now(); // you can use auto instead of chrono::system_clock::time_point
    time_t currentTime_t = std::chrono::system_clock::to_time_t(currentTime);
    ctime_s(text, sizeof(text), &currentTime_t);
    text[strlen(text) - 1] = 0;
    return std::string(text);
}

void logNewActionJson(const std::string& title, const std::string& description) {
    long tempCount = 0;
    S7_SetDIntAt(sharedData, SHM_DIAG_COUNT_INDEX, tempCount);

    json logEntry;
    logEntry["no"] = tempCount;
    logEntry["title"] = title;
    logEntry["description"] = description;
    logEntry["date_and_time"] = getCurrentDateTime();


    int result = 0;
    result = diagQueuep->push(logEntry);
    if (result != 0) {
        cerr << "Error Pushing Diagnostic Entry to Shared Memory (Diag) !";
        return;
    }
}
string getNodeKeyByRef(long ref) {
    string key = "";
    for (const auto& key_nodeSetting : umapNodeSetting) {
        if (ref == key_nodeSetting.second.ref) {
            key = key_nodeSetting.first;
            break;
        }
    }
    return key;
}
void logActionJson(const std::string& title, const std::string& description) {

    long tempCount = S7_GetDIntAt(sharedData, SHM_DIAG_COUNT_INDEX);
    S7_SetDIntAt(sharedData, SHM_DIAG_COUNT_INDEX, ++tempCount);

    json logEntry;
    logEntry["no"] = tempCount;
    logEntry["title"] = title;
    logEntry["description"] = description;
    logEntry["date_and_time"] = getCurrentDateTime();

    int result = 0;
    result = diagQueuep->push(logEntry);
    if (result != 0) {
        cerr << "Error Pushing Diagnostic Entry to Shared Memory (Diag) !";
        S7_SetDIntAt(sharedData, SHM_DIAG_COUNT_INDEX, --tempCount);
        return;
    }
}



#endif
