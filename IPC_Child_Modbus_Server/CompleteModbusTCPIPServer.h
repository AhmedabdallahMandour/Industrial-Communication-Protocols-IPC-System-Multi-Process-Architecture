#ifndef COMPLETE_MODBUS_SERVER_TCPIP_H
#define COMPLETE_MODBUS_SERVER_TCPIP_H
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
#include <signal.h>
#include "s7.h"

#include <fstream>
#include "../Dependencies/nlohmann/json.hpp"

#include <sstream>
#include <iostream>
#include <ws2tcpip.h>
mutex myMutex;


#define READ       0
#define WRITE      1
#define READ_WRITE 2

#define MODBUS_DATA_TYPE_BITS               0
#define MODBUS_DATA_TYPE_REGISTERS          1
#define MODBUS_DATA_TYPE_INPUT_BITS         2
#define MODBUS_DATA_TYPE_INPUT_REGISTERS    3

#define SHM_SERVER_ID_INDEX                             10
#define SHM_VALUE_START_INDEX                           14
#define SHM_DIAG_CONN_CLIENTS_INDEX                     4050 ///////
#define SHM_DIAG_SERVER_STATUS_INDEX                    4066 ///////
#define SHM_DIAG_PROCESS_CONTROL_INDEX                  4067
#define SHM_DIAG_COUNT_INDEX                            4068


#define SHM_DIAG_CONN_STATUS_SIZE                       5000
#define SHM_DIAG_CONN_STATUS                            5004

#define SHM_DIAG_CONN_CONTROL_SIZE                      10000
#define SHM_DIAG_CONN_CONTROL                           10004
#define SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE           4996

#define SHM_DIAG_CONN_CLIENTS_COUNT_SIZE                15000
#define SHM_DIAG_CONN_CLIENTS_COUNT                     15004
#define SHM_DIAG_CONN_CLIENTS_COUNT_MAX_SIZE            4996

#define SHM_DIAG_OP_EXECUTE_COUNT_SIZE                  20000
#define SHM_DIAG_OP_EXECUTE_COUNT                       20004
#define SHM_DIAG_OP_EXECUTE_COUNT_MAX_SIZE              4996



#define PROCESS_CONTROL_START               0
#define PROCESS_CONTROL_STOP                1
#define PROCESS_CONTROL_TERMINATE           2
#define PROCESS_CONTROL_RECONFIG            3

bool readyToOperate = false;
bool readyToStop = false;


const size_t SHM_SIZE = 1024 * 1024 * 10; // 10 MB
const size_t SHM_SIZE_CONFIG = 1024 * 1024; // 1 MB
const size_t SHM_SIZE_DIAG = 1024 * 1024; // 1 MB
const size_t MAX_JSON_ENTRY_SIZE = 1024;

const wchar_t* SHM_NAME;

const wchar_t* MBTCPS_EVENT_START;
const wchar_t* MBTCPS_EVENT_END;
const wchar_t* MBTCPS_EVENT_ACK;


using namespace std;

using json = nlohmann::json;

// Constants for server status
#define RUNNING        1
#define STOP           0

// Enum for server setting validation
enum class serverSettingValidation {
    valid_server,
    invalid_server_not_found,
    invalid_server_key,
    invalid_server_name,
    invalid_server_key_uniqueness,
    invalid_server_name_uniqueness,
    invalid_server_port_per_ip_uniqueness,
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
} ;

// Structure for server settings
typedef struct {
    int id;                             // server id
    const char* server_name;            // server name
    const char* ip;                     // server ip
    int port;                           // server port
    int indication_timeout_sec;         // 0 forever waiting
    int indication_timeout_usec;        // 0 forever waiting
    int no_of_connection;               // no of clients allowed to connect to the server
    bool mandatory;                     // server mandatory
    int start_address_bits;             // server start address for bits
    int start_address_input_bits;       // server start address for input bits (read-only)
    int start_address_registers;        // server start address for registers
    int start_address_input_registers;  // server start address for input registers (read-only)
    int no_of_bits;                     // server no of bits
    int no_of_input_bits;               // server no of input bits (read-only)
    int no_of_registers;                // server no of registers
    int no_of_input_registers;          // server no of input registers (read-only)
    int status;                         // server RUNNING or STOP
}server_setting_t;

// Structure for server socket
typedef struct {
    int server_socket;                  // server socket
    int no_of_connected_client;         // no of connected client sockets to server socket
}server_socket_t;

// Structure for client socket
typedef struct {
    int client_socket;                  // client socket
    struct sockaddr_in client_address;  // client address (ip + port)
}client_socket_t;


typedef struct {
    fd_set refset;                      //reference files descriptors
    int fdmax;                          //Maximum file descriptor number
}server_fd_t;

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


json serJson;
byte* sharedData;
byte* sharedDataConfig;

// Global unordered maps for server settings, data mappings, servers, server sockets, and client sockets
unordered_map<string, server_setting_t> umapServerSetting; //An unordered map storing server settings indexed by server name.
unordered_map<string, modbus_mapping_t*> umapServerDataMap; //An unordered map storing server data mappings indexed by server name.
unordered_map<string, std::unique_ptr<std::mutex>> umapServerDataMapMutex; //An unordered map storing server data mappings indexed by server name.

unordered_map<string, modbus_t*> umapServers; //An unordered map storing modbus contexts indexed by server name.
unordered_map<string, server_fd_t> umapServersfds; //An unordered map storing server file descriptor sets indexed by server name.
unordered_map<string, server_socket_t> umapServerSocket; //An unordered map storing server sockets indexed by server name.
unordered_map<string, vector<client_socket_t>> umapClientSockets; //An unordered map storing vectors of client sockets indexed by server name.


//Function to Sync with the Parent
void syncWithTheParent();
//Function to monitor the server's clients connection
void updateServersConnctionStatus();
void logNewActionJson(const std::string& title, const std::string& description);
//void logActionJson(const std::string& title, const std::string& description);
/**
 * @brief Prints the current Windows Sockets error.
 */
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



/**
 * @brief Closes all server and client sockets and exits the program.
 *
 * @param dummy Dummy parameter for signal handling.
 */
static void close_sigint(int dummy)
{
    for (const auto& key_serverSocket : umapServerSocket) {
        closesocket(key_serverSocket.second.server_socket);
    }
    for (const auto& key_clientSockets : umapClientSockets) {
        for (int i = 0; i < key_clientSockets.second.size(); i++) {
            closesocket(key_clientSockets.second[i].client_socket);
        }
        umapClientSockets[key_clientSockets.first].clear();
    }
    for (const auto& key_server : umapServers) {
        modbus_free(key_server.second);
    }
    for (const auto& key_serverData : umapServerDataMap) {
        modbus_mapping_free(key_serverData.second);
    }
    umapServerSocket.clear();
    umapClientSockets.clear();
    umapServers.clear();
    umapServerDataMap.clear();
    umapServerDataMapMutex.clear();

    //exit the program
    exit(dummy);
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
    if (umapServers.count(key) && umapServerDataMap.count(key)) {
        cerr << endl << "Server key:" << key << " is already configured !!" << endl;
        return 1;
    }

    //umapServers
    server_setting_t server = umapServerSetting.at(key);
    modbus_t* ctx = modbus_new_tcp(server.ip, server.port);
    modbus_set_indication_timeout(ctx, server.indication_timeout_sec, server.indication_timeout_usec);
    modbus_mapping_t* map = modbus_mapping_new_start_address(server.start_address_bits, server.no_of_bits,
                                     server.start_address_input_bits, server.no_of_input_bits,
                                     server.start_address_registers, server.no_of_registers,
                                     server.start_address_input_registers, server.no_of_input_registers
                                    );
    if (map == NULL) {
        cerr << "Failed to allocate the mapping" << endl;
        print_current_WSAerror();
        modbus_free(ctx);
        cerr << "Server key:"<< key <<" (Removed) !!" << endl;
        return 1;
    }

    umapServers.insert({ key,ctx });
    umapServerDataMap.insert({ key,map });
    umapServerDataMapMutex.insert({ key, std::make_unique<std::mutex>() });
    umapServersfds.insert({ key, {fd_set(),0}});
    return 0;  
}

/**
 * @brief Closes the socket of the server specified by key.
 *
 * @param key The unique key of the server configuration.
 *
 * @return 0 if successful, 1 if the server is already stopped or if there was an error closing the socket.
 */
int server_close_socket(string key) {
    if ((umapServerSetting[key].status == STOP) && umapServers.count(key)) {
        cerr << "Server key: " << key << " is already stopped !!" << endl;
        return 1;
    }
    if (umapServerSocket.count(key)) {
        for (int i = 0; i < umapClientSockets[key].size(); i++) {
            closesocket(umapClientSockets[key][i].client_socket);
        }
        umapClientSockets[key].clear();
        if (umapServerSetting[key].status == RUNNING) {
            closesocket(umapServerSocket[key].server_socket);
        }
    }
    umapServerSetting[key].status = STOP;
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
    if (umapServerSocket.count(key)) {
        server_close_socket(key);
        umapServerSocket.erase(key);
        //umapClientSockets.erase(key);
    }
    if (umapServers.count(key)) {
        modbus_free(umapServers[key]);
        umapServers.erase(key);
    }
    if (umapServerDataMap.count(key)) {
        modbus_mapping_free(umapServerDataMap[key]);
        umapServerDataMap.erase(key);
    }
    if (umapServerDataMapMutex.count(key)) {
        umapServerDataMapMutex.erase(key);
    }
    if (umapServersfds.count(key)) {
        umapServersfds.erase(key);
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
    uint8_t query[MODBUS_TCP_MAX_ADU_LENGTH];
    int master_socket;
    int rc;
    fd_set rdset;

    if (!umapServerSocket.count(key) && umapServerSetting[key].status == RUNNING) {
        cerr << "server key: " << key << " socket not exist or closed" << endl;
        return 1;
    }
    bool listenSuccessFlag = false;
    for (int i = 0; i < 5; i++) {
        umapServerSocket[key].server_socket = modbus_tcp_listen(umapServers[key], umapServerSetting[key].no_of_connection);
        if (umapServerSocket[key].server_socket == -1) {
            cerr << "server key:" << key << " - Unable to listen TCP connection" << endl;
            //return 1;
            continue;
        }
        else {
            listenSuccessFlag = true;
            break;
        }
    }
    if (!listenSuccessFlag) {
        return 1;
    }

    umapServerSetting[key].status = RUNNING;

    signal(SIGINT, close_sigint);

    /* Clear the reference set of socket */
    FD_ZERO(&umapServersfds[key].refset);
    /* Add the server socket */
    FD_SET(umapServerSocket[key].server_socket, &umapServersfds[key].refset);

    /* Keep track of the max file descriptor */
    umapServersfds[key].fdmax = umapServerSocket[key].server_socket;
    char ip_str[INET_ADDRSTRLEN];
    client_socket_t client;
    for (;;) {
        //if (umapServerSetting[key].status == STOP) {
        //    cerr << "server key: " << key << " socket closed" << endl;
        //    return 1;
        //}
        rdset = umapServersfds[key].refset;
        if (select(umapServersfds[key].fdmax + 1, &rdset, NULL, NULL, NULL) == -1) {
            if (umapServers.count(key)) {
                cerr << "server key:" << key << " - Server select() failure." << endl;
                cerr << "stop server key:" << key << endl;
                server_close_socket(key);
            }
            else {
                cerr << "server key:" << key << " - Server select() failure." << endl;
                cerr << "stop and removing server key:" << key << endl;
                server_stop_remove(key);
            }
            return 1;
        }
        /* Run through the existing connections looking for data to be
         * read */
        for (master_socket = 0; master_socket <= umapServersfds[key].fdmax; master_socket++) {

            if (!FD_ISSET(master_socket, &rdset)) {
                continue;
            }

            if (master_socket == umapServerSocket[key].server_socket) {
                /* A client is asking a new connection */
                socklen_t addrlen;
                struct sockaddr_in clientaddr;
                int newfd;

                /* Handle new connections */
                addrlen = sizeof(clientaddr);
                memset(&clientaddr, 0, sizeof(clientaddr));
                newfd = accept(umapServerSocket[key].server_socket, (struct sockaddr*)&clientaddr, &addrlen);
                if (newfd == -1) {
                    cerr << "Server accept() error" << endl;
                }
                else {
                    FD_SET(newfd, &umapServersfds[key].refset);
                    //add client socket
                    client.client_address = clientaddr;
                    client.client_socket = newfd;
                    umapClientSockets[key].push_back(client);
                    umapServerSocket[key].no_of_connected_client++;
                    if (newfd > umapServersfds[key].fdmax) {
                        /* Keep track of the maximum */
                        umapServersfds[key].fdmax = newfd;
                    }
                    printf("New connection from %s:%d on socket %d\n",
                        inet_ntop(AF_INET, &(clientaddr.sin_addr), ip_str, INET_ADDRSTRLEN),
                        ntohs(clientaddr.sin_port),
                        newfd);
                    //logActionJson("Server Clients Connections Status", "New connection from " + (string)inet_ntop(AF_INET, &(clientaddr.sin_addr), ip_str, INET_ADDRSTRLEN) + ":" + to_string(ntohs(clientaddr.sin_port)) + " on socket " + to_string(newfd));
                    diagLogJson(key,"Server Clients Connections Status: New connection from " + (string)inet_ntop(AF_INET, &(clientaddr.sin_addr), ip_str, INET_ADDRSTRLEN) + ":" + to_string(ntohs(clientaddr.sin_port)) + " on socket " + to_string(newfd));
                }
            }
            else {
                modbus_set_socket(umapServers[key], master_socket);
                rc = modbus_receive(umapServers[key], query);
                if (rc > 0) {
                    std::lock_guard<std::mutex> lock(*umapServerDataMapMutex[key]);
                    modbus_reply(umapServers[key], query, rc, umapServerDataMap[key]);
                }
                else if (rc == -1) {
                    /* This example server in ended on connection closing or
                     * any errors. */
                    cout << "Server key: " << key << " - Connection closed on socket: " << master_socket << endl;
                    //logActionJson("Server Clients Connections Status", "Server key: " + key + ":" + " - Connection closed on socket:  " + to_string(master_socket));
                    diagLogJson(key,"Server Clients Connections Status: Server key: " + key + ":" + " - Connection closed on socket:  " + to_string(master_socket));

                    for (int i = 0; i < umapClientSockets[key].size(); i++) {
                        if (umapClientSockets[key][i].client_socket == master_socket) {
                            umapClientSockets[key].erase(umapClientSockets[key].begin() + i);
                            umapServerSocket[key].no_of_connected_client--;
                            closesocket(master_socket);
                            /* Remove from reference set */
                            FD_CLR(master_socket, &umapServersfds[key].refset);

                            if (master_socket == umapServersfds[key].fdmax) {
                                umapServersfds[key].fdmax--;
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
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
serverSettingValidation server_add_configuration_json(json& servers, std::string** serverIpsPtr, std::string** serverNamesPtr)
{
    int index = 0;
    std::string* serverNames = *serverNamesPtr;
    std::string* serverIps = *serverIpsPtr;
    serverSettingValidation validationResult = serverSettingValidation::valid_server;
    for (json::iterator it = servers.begin(); it != servers.end(); ++it) {
        serverNames[index] = (*it)["server_name"];
        serverIps[index] = (*it)["ip"];
        string key = it.key();
        const char* server_name = serverNames[index].c_str();
        const char* ip = serverIps[index].c_str();
        int id = (*it)["id"];
        int port = (*it)["port"];
        int indication_timeout_sec = (*it)["indication_timeout_sec"];
        int indication_timeout_usec = (*it)["indication_timeout_usec"];
        int no_of_connection = (*it)["no_of_connection"];
        bool mandatory = (*it)["mandatory"];
        int start_address_bits = (*it)["start_address_bits"];
        int start_address_input_bits = (*it)["start_address_input_bits"];
        int start_address_registers = (*it)["start_address_registers"];
        int start_address_input_registers = (*it)["start_address_input_registers"];
        int no_of_bits = (*it)["no_of_bits"];
        int no_of_input_bits = (*it)["no_of_input_bits"];
        int no_of_registers = (*it)["no_of_registers"];
        int no_of_input_registers = (*it)["no_of_input_registers"];
        //validation and insert
        if (umapServerSetting.count(key)) {
            cerr << "Server key: " << key << " is already exists !!" << endl;
            return serverSettingValidation::invalid_server_not_found;
        }
        validationResult = serverSettingValidation::valid_server;
        regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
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
            if ((key_serverSetting.second.ip == ip) && (key_serverSetting.second.port == port)) {
                validationResult = serverSettingValidation::invalid_server_port_per_ip_uniqueness;
            }
            if ((key_serverSetting.second.id == id)) {
                validationResult = serverSettingValidation::invalid_server_id_uniqueness;
            }
        }
        if (!regex_match(server_name, pattern_server_name)) {

            validationResult = serverSettingValidation::invalid_server_name;
        }
        if (!regex_match(ip, pattern_ip)) {
            validationResult = serverSettingValidation::invalid_server_ip;
        }
        if (!regex_match(to_string(port), pattern_port)) {
            validationResult = serverSettingValidation::invalid_server_port;
        }
        if (!regex_match(to_string(indication_timeout_sec), pattern_positive_no)) {
            validationResult = serverSettingValidation::invalid_server_indication_timeout_sec;
        }
        if (!regex_match(to_string(id), pattern_positive_no)) {
            validationResult = serverSettingValidation::invalid_server_id;
        }
        if (!regex_match(to_string(indication_timeout_usec), pattern_positive_no)) {
            validationResult = serverSettingValidation::invalid_server_indication_timeout_usec;
        }
        if (!regex_match(to_string(no_of_connection), pattern_positive_no_nonzero)) {
            validationResult = serverSettingValidation::invalid_server_no_of_connection;
        }
        if (!regex_match(to_string(mandatory), pattern_mandatory)) {
            validationResult = serverSettingValidation::invalid_server_mandatory;
        }
        if (!regex_match(to_string(start_address_bits), pattern_positive_no)) {
            validationResult = serverSettingValidation::invalid_server_start_address_bits;
        }
        if (!regex_match(to_string(start_address_input_bits), pattern_positive_no)) {
            validationResult = serverSettingValidation::invalid_server_start_address_input_bits;
        }
        if (!regex_match(to_string(start_address_registers), pattern_positive_no)) {
            validationResult = serverSettingValidation::invalid_server_start_address_registers;
        }
        if (!regex_match(to_string(start_address_input_registers), pattern_positive_no)) {
            validationResult = serverSettingValidation::invalid_server_start_address_input_registers;
        }
        if (!regex_match(to_string(no_of_bits), pattern_positive_no)) {
            validationResult = serverSettingValidation::invalid_server_no_of_bits;
        }
        if (!regex_match(to_string(no_of_input_bits), pattern_positive_no)) {
            validationResult = serverSettingValidation::invalid_server_no_of_input_bits;
        }
        if (!regex_match(to_string(no_of_registers), pattern_positive_no)) {
            validationResult = serverSettingValidation::invalid_server_no_of_registers;
        }
        if (!regex_match(to_string(no_of_input_registers), pattern_positive_no)) {
            validationResult = serverSettingValidation::invalid_server_no_of_input_registers;
        }

        if (validationResult == serverSettingValidation::valid_server) {
            umapServerSetting[key] = {
                                id,
                            server_name,
                                 ip,
                                port,
                                indication_timeout_sec,
                                indication_timeout_usec,
                                no_of_connection,
                                mandatory,
                                start_address_bits,
                                start_address_input_bits,
                                start_address_registers,
                                start_address_input_registers,
                                no_of_bits,
                                no_of_input_bits,
                                no_of_registers,
                                no_of_input_registers,
                                STOP };
        }else{
            cerr << "Validation Error Code (" << INT(validationResult) << ") - server Key : " << key << endl;
        }
        index++;
    }
    return validationResult;

}
                        
/**
 * @brief Adds a new server configuration.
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
serverSettingValidation server_add_configuration(string key,
                        int id,
                        const char* server_name,
                        const char* ip,
                        int port,
                        int indication_timeout_sec,
                        int indication_timeout_usec,
                        int no_of_connection,
                        bool mandatory,
                        int start_address_bits,
                        int start_address_input_bits,
                        int start_address_registers,
                        int start_address_input_registers,
                        int no_of_bits,
                        int no_of_input_bits,
                        int no_of_registers,
                        int no_of_input_registers)
{
    //validation and insert
    if (umapServerSetting.count(key)) {
        cerr << "Server key: " << key << " is already exists !!" << endl;
        return serverSettingValidation::invalid_server_not_found;
    }
    serverSettingValidation validationResult = serverSettingValidation::valid_server;
    regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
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
        if ((key_serverSetting.second.ip == ip) && (key_serverSetting.second.port == port)) {
            validationResult = serverSettingValidation::invalid_server_port_per_ip_uniqueness;
        }
        if ((key_serverSetting.second.id == id)) {
            validationResult = serverSettingValidation::invalid_server_id_uniqueness;
        }
    }
    if (!regex_match(server_name, pattern_server_name)) {

        validationResult = serverSettingValidation::invalid_server_name;
    }
    if (!regex_match(ip, pattern_ip)) {
        validationResult = serverSettingValidation::invalid_server_ip;
    }
    if (!regex_match(to_string(port), pattern_port)) {
        validationResult = serverSettingValidation::invalid_server_port;
    }
    if (!regex_match(to_string(indication_timeout_sec), pattern_positive_no)) {
        validationResult = serverSettingValidation::invalid_server_indication_timeout_sec;
    }
    if (!regex_match(to_string(id), pattern_positive_no)) {
        validationResult = serverSettingValidation::invalid_server_id;
    }
    if (!regex_match(to_string(indication_timeout_usec), pattern_positive_no)) {
        validationResult = serverSettingValidation::invalid_server_indication_timeout_usec;
    }
    if (!regex_match(to_string(no_of_connection), pattern_positive_no_nonzero)) {
        validationResult = serverSettingValidation::invalid_server_no_of_connection;
    }
    if (!regex_match(to_string(mandatory), pattern_mandatory)) {
        validationResult = serverSettingValidation::invalid_server_mandatory;
    }
    if (!regex_match(to_string(start_address_bits), pattern_positive_no)) {
        validationResult = serverSettingValidation::invalid_server_start_address_bits;
    }
    if (!regex_match(to_string(start_address_input_bits), pattern_positive_no)) {
        validationResult = serverSettingValidation::invalid_server_start_address_input_bits;
    }
    if (!regex_match(to_string(start_address_registers), pattern_positive_no)) {
        validationResult = serverSettingValidation::invalid_server_start_address_registers;
    }
    if (!regex_match(to_string(start_address_input_registers), pattern_positive_no)) {
        validationResult = serverSettingValidation::invalid_server_start_address_input_registers;
    }
    if (!regex_match(to_string(no_of_bits), pattern_positive_no)) {
        validationResult = serverSettingValidation::invalid_server_no_of_bits;
    }
    if (!regex_match(to_string(no_of_input_bits), pattern_positive_no)) {
        validationResult = serverSettingValidation::invalid_server_no_of_input_bits;
    }
    if (!regex_match(to_string(no_of_registers), pattern_positive_no)) {
        validationResult = serverSettingValidation::invalid_server_no_of_registers;
    }
    if (!regex_match(to_string(no_of_input_registers), pattern_positive_no)) {
        validationResult = serverSettingValidation::invalid_server_no_of_input_registers;
    }

    if (validationResult == serverSettingValidation::valid_server) {
        umapServerSetting[key] = {
                            id,
                            server_name,
                             ip,
                            port,
                            indication_timeout_sec,
                            indication_timeout_usec,
                            no_of_connection,
                            mandatory,
                            start_address_bits,
                            start_address_input_bits,
                            start_address_registers,
                            start_address_input_registers,
                            no_of_bits,
                            no_of_input_bits,
                            no_of_registers,
                            no_of_input_registers,
                            STOP};
    }

    return validationResult;

}

/**
* @brief Updates an existing server configuration.
*
* @param key The unique key for the server configuration to be updated.
* @param server_name The new name of the server.
* @param ip The new IP address of the server.
* @param port The new port number of the server.
* @param indication_timeout_sec The new timeout value in seconds.
* @param indication_timeout_usec The new timeout value in microseconds.
* @param no_of_connection The new number of connections.
* @param mandatory Whether the server is mandatory or not.
* @param start_address_bits The new starting address for bits.
* @param start_address_input_bits The new starting address for input bits.
* @param start_address_registers The new starting address for registers.
* @param start_address_input_registers The new starting address for input registers.
* @param no_of_bits The new number of bits.
* @param no_of_input_bits The new number of input bits.
* @param no_of_registers The new number of registers.
* @param no_of_input_registers The new number of input registers.
*
* @return The validation result.
*/
serverSettingValidation server_update_configuration(string key,
                            int id,
                            const char* server_name,
                            const char* ip,
                            int port,
                            int indication_timeout_sec,
                            int indication_timeout_usec,
                            int no_of_connection,
                            bool mandatory,
                            int start_address_bits,
                            int start_address_input_bits,
                            int start_address_registers,
                            int start_address_input_registers,
                            int no_of_bits,
                            int no_of_input_bits,
                            int no_of_registers,
                            int no_of_input_registers)
{
                            //validation and insert
                            if (!umapServerSetting.count(key)) {
                                cerr << "Server key: " << key << " doesn't exist !!" << endl;
                                return serverSettingValidation::invalid_server_not_found;
                            }
                            serverSettingValidation validationResult = serverSettingValidation::valid_server;
                            regex pattern_ip("^\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}$");
                            regex pattern_port("^(?:[1-9]\\d{0,3}|[1-5]\\d{4}|6(?:[0-4]\\d{3}|5(?:[0-4]\\d{2}|5(?:[0-2]\\d|3[0-5]))))$");
                            regex pattern_server_name("^[a-zA-Z0-9.-]+$");
                            regex pattern_positive_no("^[0-9]\\d*$");
                            regex pattern_positive_no_nonzero("^[1-9]\\d*$");
                            regex pattern_mandatory("^(0|1)$");
                            regex pattern_server_status("^(0|1)$");

                            for (const auto& key_serverSetting : umapServerSetting) {
                                if (key_serverSetting.second.server_name == server_name) {
                                    validationResult = serverSettingValidation::invalid_server_name_uniqueness;
                                }
                                if ((key_serverSetting.second.ip == ip) && (key_serverSetting.second.port == port)) {
                                    validationResult = serverSettingValidation::invalid_server_port_per_ip_uniqueness;
                                }
                                if ((key_serverSetting.second.id == id)) {
                                    validationResult = serverSettingValidation::invalid_server_id_uniqueness;
                                }
                            }
                            if (!regex_match(server_name, pattern_server_name)) {

                                validationResult = serverSettingValidation::invalid_server_name;
                            }
                            if (!regex_match(ip, pattern_ip)) {
                                validationResult = serverSettingValidation::invalid_server_ip;
                            }
                            if (!regex_match(to_string(id), pattern_positive_no)) {
                                validationResult = serverSettingValidation::invalid_server_id;
                            }
                            if (!regex_match(to_string(port), pattern_port)) {
                                validationResult = serverSettingValidation::invalid_server_port;
                            }
                            if (!regex_match(to_string(indication_timeout_sec), pattern_positive_no)) {
                                validationResult = serverSettingValidation::invalid_server_indication_timeout_sec;
                            }
                            if (!regex_match(to_string(indication_timeout_usec), pattern_positive_no)) {
                                validationResult = serverSettingValidation::invalid_server_indication_timeout_usec;
                            }
                            if (!regex_match(to_string(no_of_connection), pattern_positive_no_nonzero)) {
                                validationResult = serverSettingValidation::invalid_server_no_of_connection;
                            }
                            if (!regex_match(to_string(mandatory), pattern_mandatory)) {
                                validationResult = serverSettingValidation::invalid_server_mandatory;
                            }
                            if (!regex_match(to_string(start_address_bits), pattern_positive_no)) {
                                validationResult = serverSettingValidation::invalid_server_start_address_bits;
                            }
                            if (!regex_match(to_string(start_address_input_bits), pattern_positive_no)) {
                                validationResult = serverSettingValidation::invalid_server_start_address_input_bits;
                            }
                            if (!regex_match(to_string(start_address_registers), pattern_positive_no)) {
                                validationResult = serverSettingValidation::invalid_server_start_address_registers;
                            }
                            if (!regex_match(to_string(start_address_input_registers), pattern_positive_no)) {
                                validationResult = serverSettingValidation::invalid_server_start_address_input_registers;
                            }
                            if (!regex_match(to_string(no_of_bits), pattern_positive_no)) {
                                validationResult = serverSettingValidation::invalid_server_no_of_bits;
                            }
                            if (!regex_match(to_string(no_of_input_bits), pattern_positive_no)) {
                                validationResult = serverSettingValidation::invalid_server_no_of_input_bits;
                            }
                            if (!regex_match(to_string(no_of_registers), pattern_positive_no)) {
                                validationResult = serverSettingValidation::invalid_server_no_of_registers;
                            }
                            if (!regex_match(to_string(no_of_input_registers), pattern_positive_no)) {
                                validationResult = serverSettingValidation::invalid_server_no_of_input_registers;
                            }
                            if (validationResult == serverSettingValidation::valid_server) {
                                    umapServerSetting[key] = {
                                                    id,
                                                server_name,
                                                     ip,
                                                    port,
                                                    indication_timeout_sec,
                                                    indication_timeout_usec,
                                                    no_of_connection,
                                                    mandatory,
                                                    start_address_bits,
                                                    start_address_input_bits,
                                                    start_address_registers,
                                                    start_address_input_registers,
                                                    no_of_bits,
                                                    no_of_input_bits,
                                                    no_of_registers,
                                                    no_of_input_registers,
                                                    STOP };
                            }

return validationResult;

}

/**
* @brief Deletes a server configuration.
*
* @param key The unique key of the server configuration to be deleted.
*
* @return 0 if successful, 1 if the server key doesn't exist.
*/
int server_delete_configuration(string key) {
    if (!umapServerSetting.count(key)) {
        cerr << "Server key: " << key << " doesn't exist !!" << endl;
        return 1;
    }
    umapServerSetting.erase(key);
    return 0;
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

/**
 * @brief Retrieves the list of connected clients for a server.
 *
 * @param key The unique key of the server.
 *
 * @return The list of connected clients.
 */
vector<client_socket_t> connected_clients_data_per_server(string key) {
    if (!umapServerSetting.count(key)) {
        cerr << "Server key: " << key << " doesn't exist !!" << endl;
        return vector<client_socket_t>();
    }
    return umapClientSockets[key];
}

/**
 * @brief Retrieves the count of connected clients for a server.
 *
 * @param key The unique key of the server.
 *
 * @return The count of connected clients.
 */
int get_server_connected_clients_count(string key) {
    if (!umapServerSetting.count(key)) {
        cerr << "Server key: " << key << " doesn't exist !!" << endl;
        return -1;
    }
    return umapServerSocket[key].no_of_connected_client;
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
 * @brief Closes the socket for all servers.
 *
 * @return 0 if successful, 1 if there are no servers configured.
 */
int all_servers_close_socket() {
    if (umapServerSetting.empty()) {
        cerr << "There's no server. Please insert one by using \"server_add_configuration\" function" << endl;
        return 1;
    }
    for (const auto& key_serverSetting : umapServerSetting) {
        server_close_socket(key_serverSetting.first);
    }
    return 0;
}

/**
 * @brief Retrieves the list of all connected clients across all servers.
 *
 * @return The list of all connected clients.
 */
vector<client_socket_t> get_all_connected_clients() {
    vector<client_socket_t> allConnectedClients , ConnectedClientsPerServer;
    if (umapServerSetting.empty()) {
        cerr << "There's no server. Please insert one by using \"server_add_configuration\" function" << endl;
        return vector<client_socket_t>();
    }
    for (const auto& key_serverSetting : umapServerSetting) {
        ConnectedClientsPerServer = connected_clients_data_per_server(key_serverSetting.first);
        allConnectedClients.insert(allConnectedClients.end(), ConnectedClientsPerServer.begin(), ConnectedClientsPerServer.end());
    }
    return allConnectedClients;
}

/**
 * @brief Closes the socket for a specific client of a server.
 *
 * @param key The unique key of the server.
 * @param client_socket The socket of the client to be closed.
 *
 * @return 0 if successful, 1 if the server key doesn't exist.
 */
int server_close_client_socket(string key, int client_socket) {
    vector<client_socket_t>::iterator it;
    if (!umapServerSetting.count(key)) {
        cerr << "Server key: " << key << " doesn't exist !!" << endl;
        return 1;
    }
    for (int i = 0; i < umapClientSockets[key].size(); i++) {
        if (umapClientSockets[key][i].client_socket == client_socket) {
            it = umapClientSockets[key].begin() + i;
            closesocket(umapClientSockets[key][i].client_socket);
            umapClientSockets[key].erase(it);
            umapServerSocket[key].no_of_connected_client--;
            /* Remove from reference set */
            FD_CLR(umapClientSockets[key][i].client_socket, &umapServersfds[key].refset);

            if (umapClientSockets[key][i].client_socket == umapServersfds[key].fdmax) {
                umapServersfds[key].fdmax--;
            }
            break;
        }
    }
}

/**
 * @brief Closes the socket for multiple clients of a server.
 *
 * @param key The unique key of the server.
 * @param clients_sockets The sockets of the clients to be closed.
 *
 * @return 0 if successful, 1 if the server key doesn't exist.
 */
int server_close_multiple_clients_sockets(string key, vector<int> clients_sockets) {
    vector<client_socket_t>::iterator it;
    if (!umapServerSetting.count(key)) {
        cerr << "Server key: " << key << " doesn't exist !!" << endl;
        return 1;
    }
    int size = umapClientSockets[key].size();
    for (int j = 0; j < clients_sockets.size(); j++) {
        for (int i = 0; i < size; i++) {
            if (umapClientSockets[key][i].client_socket == clients_sockets[j]) {
                it = umapClientSockets[key].begin() + i;
                closesocket(umapClientSockets[key][i].client_socket);
                umapClientSockets[key].erase(it);
                umapServerSocket[key].no_of_connected_client--;
                /* Remove from reference set */
                FD_CLR(umapClientSockets[key][i].client_socket, &umapServersfds[key].refset);

                if (umapClientSockets[key][i].client_socket == umapServersfds[key].fdmax) {
                    umapServersfds[key].fdmax--;
                }
                break;
            }
        }
    }
    return 0;
}

/**
 * @brief Closes the socket for all clients of all servers.
 *
 * @return 0 if successful, 1 if there are no servers configured.
 */
int servers_close_all_clients_sockets() {
    if (umapServerSetting.empty()) {
        cerr << "There's no server. Please insert one by using \"server_add_configuration\" function" << endl;
        return 1;
    }   


    for (const auto& key_serverSetting : umapServerSetting) {
        for (int i = 0; i < umapClientSockets[key_serverSetting.first].size(); i++) {
            closesocket(umapClientSockets[key_serverSetting.first][i].client_socket);
            /* Remove from reference set */
            FD_CLR(umapClientSockets[key_serverSetting.first][i].client_socket, &umapServersfds[key_serverSetting.first].refset);

            if (umapClientSockets[key_serverSetting.first][i].client_socket == umapServersfds[key_serverSetting.first].fdmax) {
                umapServersfds[key_serverSetting.first].fdmax--;
            }
        }
        umapClientSockets[key_serverSetting.first].clear();
        umapServerSocket[key_serverSetting.first].no_of_connected_client = 0;
    }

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




//void logActionJson(const std::string& title, const std::string& description) {
//
//    long tempCount = S7_GetDIntAt(sharedData, SHM_DIAG_COUNT_INDEX);
//    S7_SetDIntAt(sharedData, SHM_DIAG_COUNT_INDEX, ++tempCount);
//
//    json logEntry;
//    logEntry["no"] = tempCount;
//    logEntry["title"] = title;
//    logEntry["description"] = description;
//    logEntry["date_and_time"] = getCurrentDateTime();
//
//    int result = 0;
//    result = diagQueuep->push(logEntry);
//    if (result != 0) {
//        cerr << "Error Pushing Diagnostic Entry to Shared Memory (Diag) !";
//        S7_SetDIntAt(sharedData, SHM_DIAG_COUNT_INDEX, --tempCount);
//        return;
//    }
//}


#endif


