#pragma once
//Includes
#include <iostream>
#include <cstring>
#include <bitset>
#include <chrono>
#include <thread>
#include <mutex>
#include <fstream>
#include "../Dependencies/s7/s7.h"
#include "../Dependencies/nlohmann/json.hpp"
#include "resource.h"
#include <regex>
#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <boost/json.hpp>
#include <boost/lockfree/queue.hpp>
#include <windows.h>
#pragma comment(lib, "winmm.lib")
#define DLL_FILENAME L"plctag.dll"  // Name to save the extracted DLL

namespace asio = boost::asio;
namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;
using tcp = asio::ip::tcp;
using namespace std;
using json = nlohmann::json;
enum TagDataType {
    BOOL_TYPE = 1,
    BYTE_TYPE = 2,
    WORD_TYPE = 3,
    UINT_TYPE = 4,
    LONG_LONG_TYPE = 5,
    INT8_TYPE = 6,
    INT16_TYPE = 7,
    INT32_TYPE = 8,
    INT64_TYPE = 9,
    FLOAT_TYPE = 10,
    DOUBLE_TYPE = 11,
    LONG_DOUBLE_TYPE = 12,
    CHAR_TYPE = 13,
    WIDE_CHAR_TYPE = 14,
    STRING_TYPE = 15,
    WIDE_STRING_TYPE = 16,
    DURATION_TYPE = 17,
    TIME_POINT_TYPE = 18,
    STEADY_DURATION_TYPE = 19,
    HIGH_RES_TIME_POINT_TYPE = 20,
    MAT_TYPE = 21,
    POINT_TYPE = 22,
    RECT_TYPE = 23,
    SCALAR_TYPE = 24,
    SIZE_TYPE = 25,
    CIRCLE_TYPE = 26,
    ELLIPSE_TYPE = 27,
    LINE_TYPE = 28,
    PERSPECTIVE_TYPE = 29,
    POLIGON_TYPE = 30,
    INT_TYPE = 31,
    CONTOUR_TYPE = 32,
    MAT_GPU_TYPE = 33,

    //custom for commuinaction 
    SINT_TYPE = 34,

    VEC_BOOL_TYPE = 51,
    VEC_BYTE_TYPE = 52,
    VEC_WORD_TYPE = 53,
    VEC_UINT_TYPE = 54,
    VEC_LONG_LONG_TYPE = 55,
    VEC_INT8_TYPE = 56,
    VEC_INT16_TYPE = 57,
    VEC_INT32_TYPE = 58,
    VEC_INT64_TYPE = 59,
    VEC_FLOAT_TYPE = 60,
    VEC_DOUBLE_TYPE = 61,
    VEC_LONG_DOUBLE_TYPE = 62,
    VEC_CHAR_TYPE = 63,
    VEC_WIDE_CHAR_TYPE = 64,
    VEC_STRING_TYPE = 65,
    VEC_WIDE_STRING_TYPE = 66,
    VEC_DURATION_TYPE = 67,
    VEC_TIME_POINT_TYPE = 68,
    VEC_STEADY_DURATION_TYPE = 69,
    VEC_HIGH_RES_TIME_POINT_TYPE = 70,
    VEC_MAT_TYPE = 71,
    VEC_POINT_TYPE = 72,
    VEC_RECT_TYPE = 73,
    VEC_SCALAR_TYPE = 74,
    VEC_SIZE_TYPE = 75,
    VEC_CIRCLE_TYPE = 76,
    VEC_ELLIPSE_TYPE = 77,
    VEC_LINE_TYPE = 78,
    VEC_PERSPECTIVE_TYPE = 79,
    VEC_POLIGON_TYPE = 80,
    VEC_INT_TYPE = 81,

    UNKNOWN_TYPE = 100
};

/***************************************** Defines *****************************************/
/***************** General *****************/
#define READ       0
#define WRITE      1
/***************** ABPLC *****************/
#define ABPLC_DATA_TYPE_BIT               1
#define ABPLC_DATA_TYPE_INT               2
#define ABPLC_DATA_TYPE_STRING            114

#define ABPLC_DATA_TYPE_DINT              4

#define ABPLC_DATA_TYPE_SINT              1 //byte
#define ABPLC_DATA_TYPE_REAL              4
#define ABPLC_DATA_TYPE_LONGLONG          8 //LONG

#define ABPLC_PLC_DATA_TYPE_BYTE       1 //myData_byte
#define ABPLC_PLC_DATA_TYPE_INT        2 //myData_int16
#define ABPLC_PLC_DATA_TYPE_DINT       3 //myData_int32
#define ABPLC_PLC_DATA_TYPE_LONGLONG   4 //myData_longlong
#define ABPLC_PLC_DATA_TYPE_REAL       5 //myData_float
#define ABPLC_PLC_DATA_TYPE_BIT        6 //myData_bit
#define ABPLC_PLC_DATA_TYPE_STRING     7 //myData_string

#define ABPLC_SHM_INDEX_START_INDEX                           0
#define ABPLC_SHM_DATA_TYPE_START_INDEX                       4
#define ABPLC_SHM_RW_START_INDEX                              5
#define ABPLC_SHM_NO_OF_VALUES_START_INDEX                    6
#define ABPLC_SHM_VALUE_START_INDEX                           10

#define ABPLC_SHM_DIAG_ALL_SERVERS_INDEX                      4050
#define ABPLC_SHM_DIAG_CONN_SERVERS_INDEX                     4054
#define ABPLC_SHM_DIAG_DISCONN_SERVERS_INDEX                  4058
#define ABPLC_SHM_DIAG_LOSTCONN_SERVERS_INDEX                 4062
#define ABPLC_SHM_DIAG_MASTER_CONN_STATUS_INDEX               4066
#define ABPLC_SHM_DIAG_ABPLC_PROCESS_CONTROL_INDEX            4067
#define ABPLC_SHM_DIAG_COUNT_INDEX                            4068

#define ABPLC_SHM_DIAG_CONN_STATUS_SIZE                       5000
#define ABPLC_SHM_DIAG_CONN_STATUS                            5004

#define ABPLC_SHM_DIAG_CONN_CONTROL_SIZE                      10000
#define ABPLC_SHM_DIAG_CONN_CONTROL                           10004
#define ABPLC_SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE           4996

#define ABPLC_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE                15000
#define ABPLC_SHM_DIAG_OP_EXECUTE_CONTROL                     15004
#define ABPLC_SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE            4996

#define ABPLC_SHM_DIAG_OP_EXECUTE_COUNT_SIZE                  20000
#define ABPLC_SHM_DIAG_OP_EXECUTE_COUNT                       20004
#define ABPLC_SHM_DIAG_OP_EXECUTE_COUNT_MAX_SIZE              4996

#define ABPLC_MASTER_CONNECTED                    0
#define ABPLC_MASTER_DISCONNECTED                 1

#define ABPLC_PROCESS_CONTROL_START               0
#define ABPLC_PROCESS_CONTROL_STOP                1
#define ABPLC_PROCESS_CONTROL_TERMINATE           2
#define ABPLC_PROCESS_CONTROL_RECONFIG            3

#define ABPLC_PROCESS_SIGNAL_NO_CHANGE     0
#define ABPLC_PROCESS_SIGNAL_BEGIN         1
#define ABPLC_PROCESS_SIGNAL_TERMINATE     2
#define ABPLC_PROCESS_SIGNAL_START         3
#define ABPLC_PROCESS_SIGNAL_STOP          4
#define ABPLC_PROCESS_SIGNAL_RECONFIG      5

/***************** S7 *****************/
#define S7_PLC_DATA_TYPE_BOOLEAN    0 //s7_uint8_myData
#define S7_PLC_DATA_TYPE_BYTE       1 //s7_uint8_myData
#define S7_PLC_DATA_TYPE_INT        2 //s7_int16_myData
#define S7_PLC_DATA_TYPE_DINT       3 //s7_uint32_myData
#define S7_PLC_DATA_TYPE_UINT       4 //s7_uint16_myData
#define S7_PLC_DATA_TYPE_REAL       5 //s7_float_myData

//s7_server_area_type values
#define Q          0
#define I          1
#define M          2
#define DB         3

#define S7_SHM_INDEX_START_INDEX                           0
#define S7_SHM_DATA_TYPE_START_INDEX                       4
#define S7_SHM_RW_START_INDEX                              5
#define S7_SHM_NO_OF_VALUES_START_INDEX                    6
#define S7_SHM_VALUE_START_INDEX                           10


#define S7_SHM_DIAG_ALL_SERVERS_INDEX                      4050
#define S7_SHM_DIAG_CONN_SERVERS_INDEX                     4054
#define S7_SHM_DIAG_DISCONN_SERVERS_INDEX                  4058
#define S7_SHM_DIAG_LOSTCONN_SERVERS_INDEX                 4062
#define S7_SHM_DIAG_MASTER_CONN_STATUS_INDEX               4066
#define S7_SHM_DIAG_S7_PROCESS_CONTROL_INDEX               4067
#define S7_SHM_DIAG_COUNT_INDEX                            4068

#define S7_SHM_DIAG_CONN_STATUS_SIZE                       5000
#define S7_SHM_DIAG_CONN_STATUS                            5004

#define S7_SHM_DIAG_CONN_CONTROL_SIZE                      10000
#define S7_SHM_DIAG_CONN_CONTROL                           10004
#define S7_SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE           4996

#define S7_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE                15000
#define S7_SHM_DIAG_OP_EXECUTE_CONTROL                     15004
#define S7_SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE            4996

#define S7_SHM_DIAG_OP_EXECUTE_COUNT_SIZE                  20000
#define S7_SHM_DIAG_OP_EXECUTE_COUNT                       20004
#define S7_SHM_DIAG_OP_EXECUTE_COUNT_MAX_SIZE              4996

#define S7_MASTER_CONNECTED                    0
#define S7_MASTER_DISCONNECTED                 1

#define S7_PROCESS_CONTROL_START               0
#define S7_PROCESS_CONTROL_STOP                1
#define S7_PROCESS_CONTROL_TERMINATE           2
#define S7_PROCESS_CONTROL_RECONFIG            3

#define S7_PROCESS_SIGNAL_NO_CHANGE     0
#define S7_PROCESS_SIGNAL_BEGIN         1
#define S7_PROCESS_SIGNAL_TERMINATE     2
#define S7_PROCESS_SIGNAL_START         3
#define S7_PROCESS_SIGNAL_STOP          4
#define S7_PROCESS_SIGNAL_RECONFIG      5

/***************** Modbus TCP Client *****************/

#define MBTCPC_DATA_TYPE_BITS               0
#define MBTCPC_DATA_TYPE_REGISTERS          1
#define MBTCPC_DATA_TYPE_INPUT_BITS         2
#define MBTCPC_DATA_TYPE_INPUT_REGISTERS    3

#define MBTCPC_SHM_INDEX_START_INDEX                           0
#define MBTCPC_SHM_DATA_TYPE_START_INDEX                       4
#define MBTCPC_SHM_RW_START_INDEX                              5
#define MBTCPC_SHM_NO_OF_VALUES_START_INDEX                    6
#define MBTCPC_SHM_VALUE_START_INDEX                           10


#define MBTCPC_SHM_DIAG_ALL_SERVERS_INDEX                      4050
#define MBTCPC_SHM_DIAG_CONN_SERVERS_INDEX                     4054
#define MBTCPC_SHM_DIAG_DISCONN_SERVERS_INDEX                  4058
#define MBTCPC_SHM_DIAG_LOSTCONN_SERVERS_INDEX                 4062
#define MBTCPC_SHM_DIAG_MASTER_CONN_STATUS_INDEX               4066
#define MBTCPC_SHM_DIAG_MBTCPC_PROCESS_CONTROL_INDEX               4067
#define MBTCPC_SHM_DIAG_COUNT_INDEX                            4068

#define MBTCPC_SHM_DIAG_CONN_STATUS_SIZE                       5000
#define MBTCPC_SHM_DIAG_CONN_STATUS                            5004

#define MBTCPC_SHM_DIAG_CONN_CONTROL_SIZE                      10000
#define MBTCPC_SHM_DIAG_CONN_CONTROL                           10004
#define MBTCPC_SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE           4996

#define MBTCPC_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE                15000
#define MBTCPC_SHM_DIAG_OP_EXECUTE_CONTROL                     15004
#define MBTCPC_SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE            4996

#define MBTCPC_SHM_DIAG_OP_EXECUTE_COUNT_SIZE                  20000
#define MBTCPC_SHM_DIAG_OP_EXECUTE_COUNT                       20004
#define MBTCPC_SHM_DIAG_OP_EXECUTE_COUNT_MAX_SIZE              4996

#define MBTCPC_MASTER_CONNECTED                    0
#define MBTCPC_MASTER_DISCONNECTED                 1

#define MBTCPC_PROCESS_CONTROL_START               0
#define MBTCPC_PROCESS_CONTROL_STOP                1
#define MBTCPC_PROCESS_CONTROL_TERMINATE           2
#define MBTCPC_PROCESS_CONTROL_RECONFIG            3

#define MBTCPC_PROCESS_SIGNAL_NO_CHANGE     0
#define MBTCPC_PROCESS_SIGNAL_BEGIN         1
#define MBTCPC_PROCESS_SIGNAL_TERMINATE     2
#define MBTCPC_PROCESS_SIGNAL_START         3
#define MBTCPC_PROCESS_SIGNAL_STOP          4
#define MBTCPC_PROCESS_SIGNAL_RECONFIG      5

/***************** OPCUA *****************/
#define OPCUA_PLC_DATA_TYPE_BYTE       1 //myData_byte
#define OPCUA_PLC_DATA_TYPE_INT        2 //myData_int16
#define OPCUA_PLC_DATA_TYPE_DINT       3 //myData_int32
#define OPCUA_PLC_DATA_TYPE_LONGLONG   4 //myData_longlong ==> UA_TYPES_INT64
#define OPCUA_PLC_DATA_TYPE_REAL       5 //myData_float
#define OPCUA_PLC_DATA_TYPE_BIT        6 //myData_bit
#define OPCUA_PLC_DATA_TYPE_STRING     7 //myData_string

#define OPCUA_SHM_INDEX_START_INDEX                           0
#define OPCUA_SHM_DATA_TYPE_START_INDEX                       4
#define OPCUA_SHM_RW_START_INDEX                              5
#define OPCUA_SHM_NO_OF_VALUES_START_INDEX                    6
#define OPCUA_SHM_VALUE_START_INDEX                           10


#define OPCUA_SHM_DIAG_ALL_SERVERS_INDEX                      4050
#define OPCUA_SHM_DIAG_CONN_SERVERS_INDEX                     4054
#define OPCUA_SHM_DIAG_DISCONN_SERVERS_INDEX                  4058
#define OPCUA_SHM_DIAG_LOSTCONN_SERVERS_INDEX                 4062
#define OPCUA_SHM_DIAG_MASTER_CONN_STATUS_INDEX               4066
#define OPCUA_SHM_DIAG_OPCUA_PROCESS_CONTROL_INDEX               4067
#define OPCUA_SHM_DIAG_COUNT_INDEX                            4068

#define OPCUA_SHM_DIAG_CONN_STATUS_SIZE                       5000
#define OPCUA_SHM_DIAG_CONN_STATUS                            5004

#define OPCUA_SHM_DIAG_CONN_CONTROL_SIZE                      10000
#define OPCUA_SHM_DIAG_CONN_CONTROL                           10004
#define OPCUA_SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE           4996

#define OPCUA_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE                15000
#define OPCUA_SHM_DIAG_OP_EXECUTE_CONTROL                     15004
#define OPCUA_SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE            4996

#define OPCUA_SHM_DIAG_OP_EXECUTE_COUNT_SIZE                  20000
#define OPCUA_SHM_DIAG_OP_EXECUTE_COUNT                       20004
#define OPCUA_SHM_DIAG_OP_EXECUTE_COUNT_MAX_SIZE              4996

#define OPCUA_MASTER_CONNECTED                    0
#define OPCUA_MASTER_DISCONNECTED                 1

#define OPCUA_PROCESS_CONTROL_START               0
#define OPCUA_PROCESS_CONTROL_STOP                1
#define OPCUA_PROCESS_CONTROL_TERMINATE           2
#define OPCUA_PROCESS_CONTROL_RECONFIG            3

#define OPCUA_PROCESS_SIGNAL_NO_CHANGE     0
#define OPCUA_PROCESS_SIGNAL_BEGIN         1
#define OPCUA_PROCESS_SIGNAL_TERMINATE     2
#define OPCUA_PROCESS_SIGNAL_START         3
#define OPCUA_PROCESS_SIGNAL_STOP          4
#define OPCUA_PROCESS_SIGNAL_RECONFIG      5

/***************** TCP Client *****************/
#define TCPC_SHM_INDEX_START_INDEX                           0
#define TCPC_SHM_DATA_SIZE_START_INDEX                       4
#define TCPC_SHM_RW_START_INDEX                              8
#define TCPC_SHM_NO_OF_VALUES_START_INDEX                    9
#define TCPC_SHM_VALUE_START_INDEX                          13

#define TCPC_SHM_DIAG_ALL_SERVERS_INDEX                      4050
#define TCPC_SHM_DIAG_CONN_SERVERS_INDEX                     4054
#define TCPC_SHM_DIAG_DISCONN_SERVERS_INDEX                  4058
#define TCPC_SHM_DIAG_LOSTCONN_SERVERS_INDEX                 4062
#define TCPC_SHM_DIAG_MASTER_CONN_STATUS_INDEX               4066
#define TCPC_SHM_DIAG_TCPC_PROCESS_CONTROL_INDEX             4067
#define TCPC_SHM_DIAG_COUNT_INDEX                            4068

#define TCPC_SHM_DIAG_CONN_STATUS_SIZE                       5000
#define TCPC_SHM_DIAG_CONN_STATUS                            5004

#define TCPC_SHM_DIAG_CONN_CONTROL_SIZE                      10000
#define TCPC_SHM_DIAG_CONN_CONTROL                           10004
#define TCPC_SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE           4996

#define TCPC_SHM_DIAG_OP_EXECUTE_CONTROL_SIZE                15000
#define TCPC_SHM_DIAG_OP_EXECUTE_CONTROL                     15004
#define TCPC_SHM_DIAG_OP_EXECUTE_CONTROL_MAX_SIZE            4996

#define TCPC_SHM_DIAG_OP_EXECUTE_COUNT_SIZE                  20000
#define TCPC_SHM_DIAG_OP_EXECUTE_COUNT                       20004
#define TCPC_SHM_DIAG_OP_EXECUTE_COUNT_MAX_SIZE              4996

#define TCPC_MASTER_CONNECTED                    0
#define TCPC_MASTER_DISCONNECTED                 1

#define TCPC_PROCESS_CONTROL_START               0
#define TCPC_PROCESS_CONTROL_STOP                1
#define TCPC_PROCESS_CONTROL_TERMINATE           2
#define TCPC_PROCESS_CONTROL_RECONFIG            3

#define TCPC_PROCESS_SIGNAL_NO_CHANGE     0
#define TCPC_PROCESS_SIGNAL_BEGIN         1
#define TCPC_PROCESS_SIGNAL_TERMINATE     2
#define TCPC_PROCESS_SIGNAL_START         3
#define TCPC_PROCESS_SIGNAL_STOP          4
#define TCPC_PROCESS_SIGNAL_RECONFIG      5

/***************** Modbus TCP Server *****************/

#define MBTCPS_DATA_TYPE_BITS               0
#define MBTCPS_DATA_TYPE_REGISTERS          1
#define MBTCPS_DATA_TYPE_INPUT_BITS         2
#define MBTCPS_DATA_TYPE_INPUT_REGISTERS    3

#define MBTCPS_SHM_INDEX_START_INDEX                           0
#define MBTCPS_SHM_DATA_TYPE_START_INDEX                       4
#define MBTCPS_SHM_RW_START_INDEX                              5
#define MBTCPS_SHM_NO_OF_VALUES_START_INDEX                    6
#define MBTCPS_SHM_SERVER_ID_INDEX                             10
#define MBTCPS_SHM_VALUE_START_INDEX                           14

#define MBTCPS_SHM_DIAG_CONN_CLIENTS_INDEX                     4050 ///////
#define MBTCPS_SHM_DIAG_SERVER_STATUS_INDEX                    4066 ///////
#define MBTCPS_SHM_DIAG_MBTCPS_PROCESS_CONTROL_INDEX                  4067
#define MBTCPS_SHM_DIAG_COUNT_INDEX                            4068


#define MBTCPS_SHM_DIAG_CONN_STATUS_SIZE                       5000
#define MBTCPS_SHM_DIAG_CONN_STATUS                            5004

#define MBTCPS_SHM_DIAG_CONN_CONTROL_SIZE                      10000
#define MBTCPS_SHM_DIAG_CONN_CONTROL                           10004
#define MBTCPS_SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE           4996

#define MBTCPS_SHM_DIAG_CONN_CLIENTS_COUNT_SIZE                15000
#define MBTCPS_SHM_DIAG_CONN_CLIENTS_COUNT                     15004
#define MBTCPS_SHM_DIAG_CONN_CLIENTS_COUNT_MAX_SIZE            4996

#define MBTCPS_SHM_DIAG_OP_EXECUTE_COUNT_SIZE                  20000
#define MBTCPS_SHM_DIAG_OP_EXECUTE_COUNT                       20004
#define MBTCPS_SHM_DIAG_OP_EXECUTE_COUNT_MAX_SIZE              4996



#define MBTCPS_PROCESS_CONTROL_START               0
#define MBTCPS_PROCESS_CONTROL_STOP                1
#define MBTCPS_PROCESS_CONTROL_TERMINATE           2
#define MBTCPS_PROCESS_CONTROL_RECONFIG            3

#define MBTCPS_RUNNING        0
#define MBTCPS_STOP           1

#define MBTCPS_PROCESS_SIGNAL_NO_CHANGE     0
#define MBTCPS_PROCESS_SIGNAL_BEGIN         1
#define MBTCPS_PROCESS_SIGNAL_TERMINATE     2
#define MBTCPS_PROCESS_SIGNAL_START         3
#define MBTCPS_PROCESS_SIGNAL_STOP          4
#define MBTCPS_PROCESS_SIGNAL_RECONFIG      5

/***************** OPCUA Server *****************/
#define OPCUAS_PLC_DATA_TYPE_BYTE       1 //myData_byte
#define OPCUAS_PLC_DATA_TYPE_INT        2 //myData_int16
#define OPCUAS_PLC_DATA_TYPE_DINT       3 //myData_int32
#define OPCUAS_PLC_DATA_TYPE_LONGLONG   4 //myData_longlong ==> UA_TYPES_INT64
#define OPCUAS_PLC_DATA_TYPE_REAL       5 //myData_float
#define OPCUAS_PLC_DATA_TYPE_BIT        6 //myData_bit
#define OPCUAS_PLC_DATA_TYPE_STRING     7 //myData_string

#define OPCUAS_SHM_INDEX_START_INDEX                           0
#define OPCUAS_SHM_DATA_TYPE_START_INDEX                       4
#define OPCUAS_SHM_RW_START_INDEX                              5
#define OPCUAS_SHM_NO_OF_VALUES_START_INDEX                    6
#define OPCUAS_SHM_NODE_REF_INDEX                             10
#define OPCUAS_SHM_VALUE_START_INDEX                           14

#define OPCUAS_SHM_DIAG_CONN_CLIENTS_INDEX                     4050 ///////
#define OPCUAS_SHM_DIAG_SERVER_STATUS_INDEX                    4066 ///////
#define OPCUAS_SHM_DIAG_OPCUAS_PROCESS_CONTROL_INDEX                  4067
#define OPCUAS_SHM_DIAG_COUNT_INDEX                            4068


#define OPCUAS_SHM_DIAG_CONN_STATUS_SIZE                       5000
#define OPCUAS_SHM_DIAG_CONN_STATUS                            5004

#define OPCUAS_SHM_DIAG_CONN_CONTROL_SIZE                      10000
#define OPCUAS_SHM_DIAG_CONN_CONTROL                           10004
#define OPCUAS_SHM_DIAG_CONN_STATUS_CONTROL_MAX_SIZE           4996

#define OPCUAS_SHM_DIAG_CONN_CLIENTS_COUNT_SIZE                15000
#define OPCUAS_SHM_DIAG_CONN_CLIENTS_COUNT                     15004
#define OPCUAS_SHM_DIAG_CONN_CLIENTS_COUNT_MAX_SIZE            4996

#define OPCUAS_SHM_DIAG_OP_EXECUTE_COUNT_SIZE                  20000
#define OPCUAS_SHM_DIAG_OP_EXECUTE_COUNT                       20004
#define OPCUAS_SHM_DIAG_OP_EXECUTE_COUNT_MAX_SIZE              4996



#define OPCUAS_PROCESS_CONTROL_START               0
#define OPCUAS_PROCESS_CONTROL_STOP                1
#define OPCUAS_PROCESS_CONTROL_TERMINATE           2
#define OPCUAS_PROCESS_CONTROL_RECONFIG            3

#define OPCUAS_RUNNING        0
#define OPCUAS_STOP           1

#define OPCUAS_PROCESS_SIGNAL_NO_CHANGE     0
#define OPCUAS_PROCESS_SIGNAL_BEGIN         1
#define OPCUAS_PROCESS_SIGNAL_TERMINATE     2
#define OPCUAS_PROCESS_SIGNAL_START         3
#define OPCUAS_PROCESS_SIGNAL_STOP          4
#define OPCUAS_PROCESS_SIGNAL_RECONFIG      5

/***************************************** Global Variables for IPC *****************************************/

/***************** ABPLC *****************/
const wchar_t* ABPLC_SHM_NAME_CONFIG = L"Global\\MySharedMemoryABPLCConfig1";
const wchar_t* ABPLC_SHM_NAME_DIAG = L"Global\\MySharedMemoryABPLCDiag1";
const size_t ABPLC_SHM_SIZE = 1024 * 1024 * 10; // 10 MB
const size_t ABPLC_SHM_SIZE_CONFIG = 1024 * 1024; // 1 MB
const size_t ABPLC_SHM_SIZE_DIAG = 1024 * 1024; // 1 MB
const size_t ABPLC_MAX_JSON_ENTRY_SIZE = 1024;

const wchar_t* ABPLC_SHM_NAME = L"Global\\MySharedMemoryABPLC1";
const wchar_t* ABPLC_EVENT_START = L"Global\\MyEventStartABPLC1";
const wchar_t* ABPLC_EVENT_END = L"Global\\MyEventEndABPLC1";
const wchar_t* ABPLC_EVENT_ACK = L"Global\\MyEventAckABPLC1";

/***************** S7 *****************/
const wchar_t* S7_SHM_NAME_CONFIG = L"Global\\MySharedMemoryS7Config1";
const wchar_t* S7_SHM_NAME_DIAG = L"Global\\MySharedMemoryS7Diag1";
const size_t S7_SHM_SIZE = 1024 * 1024 * 10; // 10 MB
const size_t S7_SHM_SIZE_CONFIG = 1024 * 1024; // 1 MB
const size_t S7_SHM_SIZE_DIAG = 1024 * 1024; // 1 MB
const size_t S7_MAX_JSON_ENTRY_SIZE = 1024;

const wchar_t* S7_SHM_NAME = L"Global\\MySharedMemoryS71";
const wchar_t* S7_EVENT_START = L"Global\\MyEventStartS71";
const wchar_t* S7_EVENT_END = L"Global\\MyEventEndS71";
const wchar_t* S7_EVENT_ACK = L"Global\\MyEventAckS71";

/***************** Modbus TCP Client *****************/
const wchar_t* MBTCPC_SHM_NAME_CONFIG = L"Global\\MySharedMemoryMBTCPCConfig1";
const wchar_t* MBTCPC_SHM_NAME_DIAG = L"Global\\MySharedMemoryMBTCPCDiag1";
const size_t MBTCPC_SHM_SIZE = 1024 * 1024 * 10; // 10 MB
const size_t MBTCPC_SHM_SIZE_CONFIG = 1024 * 1024; // 1 MB
const size_t MBTCPC_SHM_SIZE_DIAG = 1024 * 1024; // 1 MB
const size_t MBTCPC_MAX_JSON_ENTRY_SIZE = 1024;

const wchar_t* MBTCPC_SHM_NAME = L"Global\\MySharedMemoryMBTCPC1";
const wchar_t* MBTCPC_EVENT_START = L"Global\\MyEventStartMBTCPC1";
const wchar_t* MBTCPC_EVENT_END = L"Global\\MyEventEndMBTCPC1";
const wchar_t* MBTCPC_EVENT_ACK = L"Global\\MyEventAckMBTCPC1";

/***************** OPCUA *****************/
const wchar_t* OPCUA_SHM_NAME_CONFIG = L"Global\\MySharedMemoryOPCUAConfig1";
const wchar_t* OPCUA_SHM_NAME_DIAG = L"Global\\MySharedMemoryOPCUADiag1";
const size_t OPCUA_SHM_SIZE = 1024 * 1024 * 10; // 10 MB
const size_t OPCUA_SHM_SIZE_CONFIG = 1024 * 1024; // 1 MB
const size_t OPCUA_SHM_SIZE_DIAG = 1024 * 1024; // 1 MB
const size_t OPCUA_MAX_JSON_ENTRY_SIZE = 1024;

const wchar_t* OPCUA_SHM_NAME = L"Global\\MySharedMemoryOPCUA1";
const wchar_t* OPCUA_EVENT_START = L"Global\\MyEventStartOPCUA1";
const wchar_t* OPCUA_EVENT_END = L"Global\\MyEventEndOPCUA1";
const wchar_t* OPCUA_EVENT_ACK = L"Global\\MyEventAckOPCUA1";

/***************** TCP Client *****************/
const wchar_t* TCPC_SHM_NAME_CONFIG = L"Global\\MySharedMemoryTCPCConfig1";
const wchar_t* TCPC_SHM_NAME_DIAG = L"Global\\MySharedMemoryTCPCDiag1";
const size_t TCPC_SHM_SIZE = 1024 * 1024 * 10; // 10 MB
const size_t TCPC_SHM_SIZE_CONFIG = 1024 * 1024; // 1 MB
const size_t TCPC_SHM_SIZE_DIAG = 1024 * 1024; // 1 MB
const size_t TCPC_MAX_JSON_ENTRY_SIZE = 1024;

const wchar_t* TCPC_SHM_NAME = L"Global\\MySharedMemoryTCPC1";
const wchar_t* TCPC_EVENT_START = L"Global\\MyEventStartTCPC1";
const wchar_t* TCPC_EVENT_END = L"Global\\MyEventEndTCPC1";
const wchar_t* TCPC_EVENT_ACK = L"Global\\MyEventAckTCPC1";

/***************** Modbus TCP Server *****************/
const wchar_t* MBTCPS_SHM_NAME_CONFIG = L"Global\\MySharedMemoryMBTCPSConfig1";
const wchar_t* MBTCPS_SHM_NAME_DIAG = L"Global\\MySharedMemoryMBTCPSDiag1";
const size_t MBTCPS_SHM_SIZE = 1024 * 1024 * 10; // 10 MB
const size_t MBTCPS_SHM_SIZE_CONFIG = 1024 * 1024; // 1 MB
const size_t MBTCPS_SHM_SIZE_DIAG = 1024 * 1024; // 1 MB
const size_t MBTCPS_MAX_JSON_ENTRY_SIZE = 1024;

const wchar_t* MBTCPS_SHM_NAME = L"Global\\MySharedMemoryMBTCPS1";
const wchar_t* MBTCPS_EVENT_START = L"Global\\MyEventStartMBTCPS1";
const wchar_t* MBTCPS_EVENT_END = L"Global\\MyEventEndMBTCPS1";
const wchar_t* MBTCPS_EVENT_ACK = L"Global\\MyEventAckMBTCPS1";

/***************** OPCUA Server *****************/
const wchar_t* OPCUAS_SHM_NAME_CONFIG = L"Global\\MySharedMemoryOPCUASConfig1";
const wchar_t* OPCUAS_SHM_NAME_DIAG = L"Global\\MySharedMemoryOPCUASDiag1";
const size_t OPCUAS_SHM_SIZE = 1024 * 1024 * 10; // 10 MB
const size_t OPCUAS_SHM_SIZE_CONFIG = 1024 * 1024; // 1 MB
const size_t OPCUAS_SHM_SIZE_DIAG = 1024 * 1024; // 1 MB
const size_t OPCUAS_MAX_JSON_ENTRY_SIZE = 1024;

const wchar_t* OPCUAS_SHM_NAME = L"Global\\MySharedMemoryOPCUAS1";
const wchar_t* OPCUAS_EVENT_START = L"Global\\MyEventStartOPCUAS1";
const wchar_t* OPCUAS_EVENT_END = L"Global\\MyEventEndOPCUAS1";
const wchar_t* OPCUAS_EVENT_ACK = L"Global\\MyEventAckOPCUAS1";

/***************************************** Structs and Classes *****************************************/

/***************** ABPLC *****************/
typedef struct {
    string id;
    string operation_key;
    int index;
    int byte_offset;
    int bit_offset;
    string tag_key;
    float offset;
    TagDataType TagDataType;
}abplc_op_datamapping_t;

typedef struct operations {
    string id;
    string tag_name;
    int operation_type;
    int operation_mode;
    int myData_index = 0;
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
    int operation_execute_count = 0;
    operations() { current_value = new current_value_t[100]; } // Construct std::string
    ~operations() { delete[] current_value; }      // Explicitly destroy std::string
}abplc_opeartion_t;

typedef struct {
    int32_t tag;
    string path;
    int creating_timout_ms;
    bool mandatory;
    bool auto_reconnect;
}abplc_tag_t;

typedef struct {
    string server_name;
    string protocol;
    string ip;
    typedef struct {
        int backplane;
        int slot;
    }cpu_path_t;
    cpu_path_t cpu_path;
    string cpu_type;
}abplc_server_config_t;

typedef struct {
    string id;
    string server_name;
    typedef struct {
        typedef struct {
            bool enable;
            string tag_name;
        }full_tag_name_t;
        full_tag_name_t full_tag_name;
        string location;
        unsigned int slot;
        string type;
        string array_name;
        unsigned int array_index;
    }tag_details_t;
    tag_details_t tag;
    string type;
    unsigned int element_size;
    unsigned int element_count;
    unsigned int creating_timout_ms;
    bool mandatory;
    bool auto_reconnect;
}abplc_tag_config_t;

struct abplc_JsonQueueHeader {
    size_t writeIndex;
    size_t readIndex;
    size_t entryCount;
    size_t maxEntries;
};

struct abplc_JsonQueue {
    abplc_JsonQueueHeader header;
    char data[ABPLC_SHM_SIZE_DIAG - sizeof(abplc_JsonQueueHeader)];
};

class abplc_SharedMemoryQueue {
public:
    abplc_SharedMemoryQueue(const std::wstring& name, bool create) : isCreator(create), memoryName(name) {
        if (isCreator) {
            // Create shared memory
            abplc_hMapFile = CreateFileMapping(
                INVALID_HANDLE_VALUE,    // Use paging file
                NULL,                    // Default security
                PAGE_READWRITE,          // Read/write access
                0,                      // Maximum object size (high-order DWORD)
                ABPLC_SHM_SIZE_DIAG,     // Size of shared memory
                (LPCWSTR)memoryName.c_str()       // Name of mapping object
            );

            if (abplc_hMapFile == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not create shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            pSharedMemory = (abplc_JsonQueue*)MapViewOfFile(
                abplc_hMapFile,              // Handle to map object
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                0, 0, ABPLC_SHM_SIZE_DIAG);

            if (pSharedMemory == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not map shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            // Initialize queue header
            memset(pSharedMemory, 0, sizeof(abplc_JsonQueue));
            pSharedMemory->header.writeIndex = 0;
            pSharedMemory->header.readIndex = 0;
            pSharedMemory->header.entryCount = 0;
            pSharedMemory->header.maxEntries = (sizeof(pSharedMemory->data) / ABPLC_MAX_JSON_ENTRY_SIZE);
        }
        else {
            // Open existing shared memory
            abplc_hMapFile = OpenFileMapping(
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                FALSE,                 // Do not inherit handle
                memoryName.c_str());

            if (abplc_hMapFile == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not open shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            pSharedMemory = (abplc_JsonQueue*)MapViewOfFile(
                abplc_hMapFile,              // Handle to map object
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                0, 0, ABPLC_SHM_SIZE_DIAG);

            if (pSharedMemory == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not map shared memory. Code: " << GetLastError() << std::endl;
                return;
            }
        }
    }

    ~abplc_SharedMemoryQueue() {
        if (pSharedMemory) UnmapViewOfFile(pSharedMemory);
        if (abplc_hMapFile) CloseHandle(abplc_hMapFile);
    }

    int push(const json& entry) {
        if (errorFlag == -1) return -1; // Shared memory error

        if (pSharedMemory->header.entryCount >= pSharedMemory->header.maxEntries) {
            std::cerr << "Queue is full!" << std::endl;
            return -1;
        }

        size_t writeIndex = pSharedMemory->header.writeIndex;
        std::string serializedEntry = entry.dump();

        if (serializedEntry.size() >= ABPLC_MAX_JSON_ENTRY_SIZE) {
            std::cerr << "JSON entry too large (max 256 bytes)." << std::endl;
            return -1;
        }

        memcpy(&pSharedMemory->data[writeIndex * ABPLC_MAX_JSON_ENTRY_SIZE], serializedEntry.c_str(), serializedEntry.size() + 1);
        pSharedMemory->header.writeIndex = (writeIndex + 1) % pSharedMemory->header.maxEntries;
        pSharedMemory->header.entryCount++;
        return 0; // Success
    }

    int pop(json& result) {
        if (errorFlag == -1) return -1; // Shared memory error

        if (pSharedMemory->header.entryCount == 0) {
            //std::cerr << "Queue is empty." << std::endl;
            return -1;
        }

        size_t readIndex = pSharedMemory->header.readIndex;
        char buffer[ABPLC_MAX_JSON_ENTRY_SIZE];
        memcpy(buffer, &pSharedMemory->data[readIndex * ABPLC_MAX_JSON_ENTRY_SIZE], ABPLC_MAX_JSON_ENTRY_SIZE);

        pSharedMemory->header.readIndex = (readIndex + 1) % pSharedMemory->header.maxEntries;
        pSharedMemory->header.entryCount--;

        result = json::parse(buffer);
        return 0; // Success
    }

    int hasError() const { return errorFlag; }

private:
    HANDLE abplc_hMapFile = NULL;
    abplc_JsonQueue* pSharedMemory = nullptr;
    std::wstring memoryName;
    bool isCreator;
    int errorFlag = 0;
};

/***************** S7 *****************/
typedef struct {
    string id;
    string operation_key;
    int index;
    int byte_offset;
    int bit_offset;
    string tag_key;
    float offset;
    TagDataType TagDataType;
}s7_op_datamapping_t;

typedef struct s7_server_config {
    const char* server_name;
    const char* ip;
    int rack;
    int slot;
    bool mandatory;
    bool auto_reconnect;
}s7_server_config_t;

typedef struct s7_server_data_operation {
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
}s7_operation_t;

struct s7_JsonQueueHeader {
    size_t writeIndex;
    size_t readIndex;
    size_t entryCount;
    size_t maxEntries;
};

struct s7_JsonQueue {
    s7_JsonQueueHeader header;
    char data[S7_SHM_SIZE_DIAG - sizeof(s7_JsonQueueHeader)];
};

class s7_SharedMemoryQueue {
public:
    s7_SharedMemoryQueue(const std::wstring& name, bool create) : isCreator(create), memoryName(name) {
        if (isCreator) {
            // Create shared memory
            s7_hMapFile = CreateFileMapping(
                INVALID_HANDLE_VALUE,    // Use paging file
                NULL,                    // Default security
                PAGE_READWRITE,          // Read/write access
                0,                      // Maximum object size (high-order DWORD)
                S7_SHM_SIZE_DIAG,     // Size of shared memory
                (LPCWSTR)memoryName.c_str()       // Name of mapping object
            );

            if (s7_hMapFile == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not create shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            pSharedMemory = (s7_JsonQueue*)MapViewOfFile(
                s7_hMapFile,              // Handle to map object
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                0, 0, S7_SHM_SIZE_DIAG);

            if (pSharedMemory == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not map shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            // Initialize queue header
            memset(pSharedMemory, 0, sizeof(s7_JsonQueue));
            pSharedMemory->header.writeIndex = 0;
            pSharedMemory->header.readIndex = 0;
            pSharedMemory->header.entryCount = 0;
            pSharedMemory->header.maxEntries = (sizeof(pSharedMemory->data) / S7_MAX_JSON_ENTRY_SIZE);
        }
        else {
            // Open existing shared memory
            s7_hMapFile = OpenFileMapping(
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                FALSE,                 // Do not inherit handle
                memoryName.c_str());

            if (s7_hMapFile == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not open shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            pSharedMemory = (s7_JsonQueue*)MapViewOfFile(
                s7_hMapFile,              // Handle to map object
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                0, 0, S7_SHM_SIZE_DIAG);

            if (pSharedMemory == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not map shared memory. Code: " << GetLastError() << std::endl;
                return;
            }
        }
    }

    ~s7_SharedMemoryQueue() {
        if (pSharedMemory) UnmapViewOfFile(pSharedMemory);
        if (s7_hMapFile) CloseHandle(s7_hMapFile);
    }

    int push(const json& entry) {
        if (errorFlag == -1) return -1; // Shared memory error

        if (pSharedMemory->header.entryCount >= pSharedMemory->header.maxEntries) {
            std::cerr << "Queue is full!" << std::endl;
            return -1;
        }

        size_t writeIndex = pSharedMemory->header.writeIndex;
        std::string serializedEntry = entry.dump();

        if (serializedEntry.size() >= S7_MAX_JSON_ENTRY_SIZE) {
            std::cerr << "JSON entry too large (max 256 bytes)." << std::endl;
            return -1;
        }

        memcpy(&pSharedMemory->data[writeIndex * S7_MAX_JSON_ENTRY_SIZE], serializedEntry.c_str(), serializedEntry.size() + 1);
        pSharedMemory->header.writeIndex = (writeIndex + 1) % pSharedMemory->header.maxEntries;
        pSharedMemory->header.entryCount++;
        return 0; // Success
    }

    int pop(json& result) {
        if (errorFlag == -1) return -1; // Shared memory error

        if (pSharedMemory->header.entryCount == 0) {
            //std::cerr << "Queue is empty." << std::endl;
            return -1;
        }

        size_t readIndex = pSharedMemory->header.readIndex;
        char buffer[S7_MAX_JSON_ENTRY_SIZE];
        memcpy(buffer, &pSharedMemory->data[readIndex * S7_MAX_JSON_ENTRY_SIZE], S7_MAX_JSON_ENTRY_SIZE);

        pSharedMemory->header.readIndex = (readIndex + 1) % pSharedMemory->header.maxEntries;
        pSharedMemory->header.entryCount--;

        result = json::parse(buffer);
        return 0; // Success
    }

    int hasError() const { return errorFlag; }

private:
    HANDLE s7_hMapFile = NULL;
    s7_JsonQueue* pSharedMemory = nullptr;
    std::wstring memoryName;
    bool isCreator;
    int errorFlag = 0;
};

/***************** Modbus TCP Client *****************/

typedef struct {
    string id;
    string operation_key;
    int index;
    int byte_offset;
    int bit_offset;
    string tag_key;
    float offset;
    TagDataType TagDataType;
}mbtcpc_op_datamapping_t;

typedef struct {
    const char* server_name;
    const char* ip;
    int port;
    int timeout_sec;
    int timeout_usec;
    bool mandatory;
    bool auto_reconnect;
}mbtcpc_server_config_t;

typedef struct mbtcpc_Server_Data_Operation {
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
}mbtcpc_operation_t;

struct mbtcpc_JsonQueueHeader {
    size_t writeIndex;
    size_t readIndex;
    size_t entryCount;
    size_t maxEntries;
};

struct mbtcpc_JsonQueue {
    mbtcpc_JsonQueueHeader header;
    char data[MBTCPC_SHM_SIZE_DIAG - sizeof(mbtcpc_JsonQueueHeader)];
};

class mbtcpc_SharedMemoryQueue {
public:
    mbtcpc_SharedMemoryQueue(const std::wstring& name, bool create) : isCreator(create), memoryName(name) {
        if (isCreator) {
            // Create shared memory
            mbtcpc_hMapFile = CreateFileMapping(
                INVALID_HANDLE_VALUE,    // Use paging file
                NULL,                    // Default security
                PAGE_READWRITE,          // Read/write access
                0,                      // Maximum object size (high-order DWORD)
                MBTCPC_SHM_SIZE_DIAG,     // Size of shared memory
                (LPCWSTR)memoryName.c_str()       // Name of mapping object
            );

            if (mbtcpc_hMapFile == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not create shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            pSharedMemory = (mbtcpc_JsonQueue*)MapViewOfFile(
                mbtcpc_hMapFile,              // Handle to map object
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                0, 0, MBTCPC_SHM_SIZE_DIAG);

            if (pSharedMemory == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not map shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            // Initialize queue header
            memset(pSharedMemory, 0, sizeof(mbtcpc_JsonQueue));
            pSharedMemory->header.writeIndex = 0;
            pSharedMemory->header.readIndex = 0;
            pSharedMemory->header.entryCount = 0;
            pSharedMemory->header.maxEntries = (sizeof(pSharedMemory->data) / MBTCPC_MAX_JSON_ENTRY_SIZE);
        }
        else {
            // Open existing shared memory
            mbtcpc_hMapFile = OpenFileMapping(
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                FALSE,                 // Do not inherit handle
                memoryName.c_str());

            if (mbtcpc_hMapFile == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not open shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            pSharedMemory = (mbtcpc_JsonQueue*)MapViewOfFile(
                mbtcpc_hMapFile,              // Handle to map object
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                0, 0, MBTCPC_SHM_SIZE_DIAG);

            if (pSharedMemory == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not map shared memory. Code: " << GetLastError() << std::endl;
                return;
            }
        }
    }

    ~mbtcpc_SharedMemoryQueue() {
        if (pSharedMemory) UnmapViewOfFile(pSharedMemory);
        if (mbtcpc_hMapFile) CloseHandle(mbtcpc_hMapFile);
    }

    int push(const json& entry) {
        if (errorFlag == -1) return -1; // Shared memory error

        if (pSharedMemory->header.entryCount >= pSharedMemory->header.maxEntries) {
            std::cerr << "Queue is full!" << std::endl;
            return -1;
        }

        size_t writeIndex = pSharedMemory->header.writeIndex;
        std::string serializedEntry = entry.dump();

        if (serializedEntry.size() >= MBTCPC_MAX_JSON_ENTRY_SIZE) {
            std::cerr << "JSON entry too large (max 256 bytes)." << std::endl;
            return -1;
        }

        memcpy(&pSharedMemory->data[writeIndex * MBTCPC_MAX_JSON_ENTRY_SIZE], serializedEntry.c_str(), serializedEntry.size() + 1);
        pSharedMemory->header.writeIndex = (writeIndex + 1) % pSharedMemory->header.maxEntries;
        pSharedMemory->header.entryCount++;
        return 0; // Success
    }

    int pop(json& result) {
        if (errorFlag == -1) return -1; // Shared memory error

        if (pSharedMemory->header.entryCount == 0) {
            //std::cerr << "Queue is empty." << std::endl;
            return -1;
        }

        size_t readIndex = pSharedMemory->header.readIndex;
        char buffer[MBTCPC_MAX_JSON_ENTRY_SIZE];
        memcpy(buffer, &pSharedMemory->data[readIndex * MBTCPC_MAX_JSON_ENTRY_SIZE], MBTCPC_MAX_JSON_ENTRY_SIZE);

        pSharedMemory->header.readIndex = (readIndex + 1) % pSharedMemory->header.maxEntries;
        pSharedMemory->header.entryCount--;

        result = json::parse(buffer);
        return 0; // Success
    }

    int hasError() const { return errorFlag; }

private:
    HANDLE mbtcpc_hMapFile = NULL;
    mbtcpc_JsonQueue* pSharedMemory = nullptr;
    std::wstring memoryName;
    bool isCreator;
    int errorFlag = 0;
};

/***************** OPCUA *****************/
typedef struct {
    string id;
    string operation_key;
    int index;
    int byte_offset;
    int bit_offset;
    string tag_key;
    float offset;
    TagDataType TagDataType;
}opcua_op_datamapping_t;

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
}opcua_typeString_t;
typedef struct id {
    int typeNum;
    opcua_typeString_t typeString;
}opcua_id_t;
typedef struct id_node :opcua_id_t {
    int no_of_addresses;
}opcua_id_node_t;

typedef struct opcua_client_server_data_operation {
    //user parameters
    string server_key; //(key of umapServerConfig "the same as umapServers key")
    opcua_id_node_t node_id;
    opcua_id_t name_space;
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
    opcua_client_server_data_operation() { current_value = new current_value_t[100]; } // Construct std::string
    ~opcua_client_server_data_operation() { delete[] current_value; }                     // 1 => start, 0 => stop
}opcua_operation_t;

struct opcua_JsonQueueHeader {
    size_t writeIndex;
    size_t readIndex;
    size_t entryCount;
    size_t maxEntries;
};

struct opcua_JsonQueue {
    opcua_JsonQueueHeader header;
    char data[OPCUA_SHM_SIZE_DIAG - sizeof(opcua_JsonQueueHeader)];
};

class opcua_SharedMemoryQueue {
public:
    opcua_SharedMemoryQueue(const std::wstring& name, bool create) : isCreator(create), memoryName(name) {
        if (isCreator) {
            // Create shared memory
            opcua_hMapFile = CreateFileMapping(
                INVALID_HANDLE_VALUE,    // Use paging file
                NULL,                    // Default security
                PAGE_READWRITE,          // Read/write access
                0,                      // Maximum object size (high-order DWORD)
                OPCUA_SHM_SIZE_DIAG,     // Size of shared memory
                (LPCWSTR)memoryName.c_str()       // Name of mapping object
            );

            if (opcua_hMapFile == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not create shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            pSharedMemory = (opcua_JsonQueue*)MapViewOfFile(
                opcua_hMapFile,              // Handle to map object
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                0, 0, OPCUA_SHM_SIZE_DIAG);

            if (pSharedMemory == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not map shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            // Initialize queue header
            memset(pSharedMemory, 0, sizeof(opcua_JsonQueue));
            pSharedMemory->header.writeIndex = 0;
            pSharedMemory->header.readIndex = 0;
            pSharedMemory->header.entryCount = 0;
            pSharedMemory->header.maxEntries = (sizeof(pSharedMemory->data) / OPCUA_MAX_JSON_ENTRY_SIZE);
        }
        else {
            // Open existing shared memory
            opcua_hMapFile = OpenFileMapping(
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                FALSE,                 // Do not inherit handle
                memoryName.c_str());

            if (opcua_hMapFile == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not open shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            pSharedMemory = (opcua_JsonQueue*)MapViewOfFile(
                opcua_hMapFile,              // Handle to map object
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                0, 0, OPCUA_SHM_SIZE_DIAG);

            if (pSharedMemory == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not map shared memory. Code: " << GetLastError() << std::endl;
                return;
            }
        }
    }

    ~opcua_SharedMemoryQueue() {
        if (pSharedMemory) UnmapViewOfFile(pSharedMemory);
        if (opcua_hMapFile) CloseHandle(opcua_hMapFile);
    }

    int push(const json& entry) {
        if (errorFlag == -1) return -1; // Shared memory error

        if (pSharedMemory->header.entryCount >= pSharedMemory->header.maxEntries) {
            std::cerr << "Queue is full!" << std::endl;
            return -1;
        }

        size_t writeIndex = pSharedMemory->header.writeIndex;
        std::string serializedEntry = entry.dump();

        if (serializedEntry.size() >= OPCUA_MAX_JSON_ENTRY_SIZE) {
            std::cerr << "JSON entry too large (max 256 bytes)." << std::endl;
            return -1;
        }

        memcpy(&pSharedMemory->data[writeIndex * OPCUA_MAX_JSON_ENTRY_SIZE], serializedEntry.c_str(), serializedEntry.size() + 1);
        pSharedMemory->header.writeIndex = (writeIndex + 1) % pSharedMemory->header.maxEntries;
        pSharedMemory->header.entryCount++;
        return 0; // Success
    }

    int pop(json& result) {
        if (errorFlag == -1) return -1; // Shared memory error

        if (pSharedMemory->header.entryCount == 0) {
            //std::cerr << "Queue is empty." << std::endl;
            return -1;
        }

        size_t readIndex = pSharedMemory->header.readIndex;
        char buffer[OPCUA_MAX_JSON_ENTRY_SIZE];
        memcpy(buffer, &pSharedMemory->data[readIndex * OPCUA_MAX_JSON_ENTRY_SIZE], OPCUA_MAX_JSON_ENTRY_SIZE);

        pSharedMemory->header.readIndex = (readIndex + 1) % pSharedMemory->header.maxEntries;
        pSharedMemory->header.entryCount--;

        result = json::parse(buffer);
        return 0; // Success
    }

    int hasError() const { return errorFlag; }

private:
    HANDLE opcua_hMapFile = NULL;
    opcua_JsonQueue* pSharedMemory = nullptr;
    std::wstring memoryName;
    bool isCreator;
    int errorFlag = 0;
};

/***************** TCP Client *****************/
typedef struct {
    string id;
    string operation_key;
    int index;
    int byte_offset;
    int bit_offset;
    string tag_key;
    float offset;
    TagDataType TagDataType;
}tcpc_op_datamapping_t;

typedef struct {
    const char* server_name;
    const char* ip;
    int port;
    bool mandatory;
    bool auto_reconnect;
}tcpc_server_config_t;

typedef struct TCPC_Server_Data_Operation {
    string server_key; //(key of umapServerConfig "the same as umapServers key")
    int data_size;
    int no_of_data;
    int myData_index;
    int operation_type; // READ WRITE READ_WRITE
    int read_timeout_ms; // READ WRITE READ_WRITE

    bool on_write_new_value; // 0 => always do the operation, 1 => start only if the value to be written is a new value 
    int operation_mode;         // MODE_REPEAT_CONTINUOUS - MODE_REPEAT_CYCLIC - MODE_SYNC_WITH_PARENT
    long long cyclic_time;            // at operation_mode == MODE_REPEAT_CYCLIC in ms
    int on_change_bool_index;   // at operation_mode == MODE_SYNC_WITH_PARENT ==> work in case of rising edge and the index is the index of the bit at the shared memory (ex.19 is the 3rd byte bit no.4)
    //working parameters
    std::chrono::time_point<std::chrono::high_resolution_clock> current_time = std::chrono::high_resolution_clock::now();  // at operation_mode == MODE_REPEAT_CYCLIC // to store the time point to be start from (from std::chrono::time_point<std::chrono::high_resolution_clock>)
    bool on_change_bool_value = 0;               // at operation_mode == MODE_SYNC_WITH_PARENT // to store the old flag value
    uint8_t current_value[1000];         // at on_write_new_value = 1 // tot store the current value to be writen
    bool operation_start = 1;                    // 1 => start, 0 => stop
}tcpc_operation_t;

struct tcpc_JsonQueueHeader {
    size_t writeIndex;
    size_t readIndex;
    size_t entryCount;
    size_t maxEntries;
};

struct tcpc_JsonQueue {
    tcpc_JsonQueueHeader header;
    char data[TCPC_SHM_SIZE_DIAG - sizeof(tcpc_JsonQueueHeader)];
};

class tcpc_SharedMemoryQueue {
public:
    tcpc_SharedMemoryQueue(const std::wstring& name, bool create) : isCreator(create), memoryName(name) {
        if (isCreator) {
            // Create shared memory
            tcpc_hMapFile = CreateFileMapping(
                INVALID_HANDLE_VALUE,    // Use paging file
                NULL,                    // Default security
                PAGE_READWRITE,          // Read/write access
                0,                      // Maximum object size (high-order DWORD)
                TCPC_SHM_SIZE_DIAG,     // Size of shared memory
                (LPCWSTR)memoryName.c_str()       // Name of mapping object
            );

            if (tcpc_hMapFile == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not create shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            pSharedMemory = (tcpc_JsonQueue*)MapViewOfFile(
                tcpc_hMapFile,              // Handle to map object
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                0, 0, TCPC_SHM_SIZE_DIAG);

            if (pSharedMemory == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not map shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            // Initialize queue header
            memset(pSharedMemory, 0, sizeof(tcpc_JsonQueue));
            pSharedMemory->header.writeIndex = 0;
            pSharedMemory->header.readIndex = 0;
            pSharedMemory->header.entryCount = 0;
            pSharedMemory->header.maxEntries = (sizeof(pSharedMemory->data) / TCPC_MAX_JSON_ENTRY_SIZE);
        }
        else {
            // Open existing shared memory
            tcpc_hMapFile = OpenFileMapping(
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                FALSE,                 // Do not inherit handle
                memoryName.c_str());

            if (tcpc_hMapFile == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not open shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            pSharedMemory = (tcpc_JsonQueue*)MapViewOfFile(
                tcpc_hMapFile,              // Handle to map object
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                0, 0, TCPC_SHM_SIZE_DIAG);

            if (pSharedMemory == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not map shared memory. Code: " << GetLastError() << std::endl;
                return;
            }
        }
    }

    ~tcpc_SharedMemoryQueue() {
        if (pSharedMemory) UnmapViewOfFile(pSharedMemory);
        if (tcpc_hMapFile) CloseHandle(tcpc_hMapFile);
    }

    int push(const json& entry) {
        if (errorFlag == -1) return -1; // Shared memory error

        if (pSharedMemory->header.entryCount >= pSharedMemory->header.maxEntries) {
            std::cerr << "Queue is full!" << std::endl;
            return -1;
        }

        size_t writeIndex = pSharedMemory->header.writeIndex;
        std::string serializedEntry = entry.dump();

        if (serializedEntry.size() >= TCPC_MAX_JSON_ENTRY_SIZE) {
            std::cerr << "JSON entry too large (max 256 bytes)." << std::endl;
            return -1;
        }

        memcpy(&pSharedMemory->data[writeIndex * TCPC_MAX_JSON_ENTRY_SIZE], serializedEntry.c_str(), serializedEntry.size() + 1);
        pSharedMemory->header.writeIndex = (writeIndex + 1) % pSharedMemory->header.maxEntries;
        pSharedMemory->header.entryCount++;
        return 0; // Success
    }

    int pop(json& result) {
        if (errorFlag == -1) return -1; // Shared memory error

        if (pSharedMemory->header.entryCount == 0) {
            //std::cerr << "Queue is empty." << std::endl;
            return -1;
        }

        size_t readIndex = pSharedMemory->header.readIndex;
        char buffer[TCPC_MAX_JSON_ENTRY_SIZE];
        memcpy(buffer, &pSharedMemory->data[readIndex * TCPC_MAX_JSON_ENTRY_SIZE], TCPC_MAX_JSON_ENTRY_SIZE);

        pSharedMemory->header.readIndex = (readIndex + 1) % pSharedMemory->header.maxEntries;
        pSharedMemory->header.entryCount--;

        result = json::parse(buffer);
        return 0; // Success
    }

    int hasError() const { return errorFlag; }

private:
    HANDLE tcpc_hMapFile = NULL;
    tcpc_JsonQueue* pSharedMemory = nullptr;
    std::wstring memoryName;
    bool isCreator;
    int errorFlag = 0;
};

/***************** Modbus TCP Server *****************/

typedef struct {
    string id;
    string operation_key;
    int index;
    int byte_offset;
    int bit_offset;
    string tag_key;
    float offset;
    TagDataType TagDataType;
}mbtcps_op_datamapping_t;

typedef struct {
    string id;                             // server id
    int serverId;                             // server_id number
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
}mbtcps_server_config_t;

typedef struct mbtcps_Server_Data_Operation {
    //user parameters
    string server_key; //(key of umapServerConfig "the same as umapServers key")
    int serverId;
    int start_address;
    int no_of_addresses;
    int data_type;
    int operation_type;
    int operation_execute_count = 0;
}mbtcps_operation_t;

struct mbtcps_JsonQueueHeader {
    size_t writeIndex;
    size_t readIndex;
    size_t entryCount;
    size_t maxEntries;
};

struct mbtcps_JsonQueue {
    mbtcps_JsonQueueHeader header;
    char data[MBTCPS_SHM_SIZE_DIAG - sizeof(mbtcps_JsonQueueHeader)];
};

class mbtcps_SharedMemoryQueue {
public:
    mbtcps_SharedMemoryQueue(const std::wstring& name, bool create) : isCreator(create), memoryName(name) {
        if (isCreator) {
            // Create shared memory
            mbtcps_hMapFile = CreateFileMapping(
                INVALID_HANDLE_VALUE,    // Use paging file
                NULL,                    // Default security
                PAGE_READWRITE,          // Read/write access
                0,                      // Maximum object size (high-order DWORD)
                MBTCPS_SHM_SIZE_DIAG,     // Size of shared memory
                (LPCWSTR)memoryName.c_str()       // Name of mapping object
            );

            if (mbtcps_hMapFile == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not create shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            pSharedMemory = (mbtcps_JsonQueue*)MapViewOfFile(
                mbtcps_hMapFile,              // Handle to map object
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                0, 0, MBTCPS_SHM_SIZE_DIAG);

            if (pSharedMemory == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not map shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            // Initialize queue header
            memset(pSharedMemory, 0, sizeof(mbtcps_JsonQueue));
            pSharedMemory->header.writeIndex = 0;
            pSharedMemory->header.readIndex = 0;
            pSharedMemory->header.entryCount = 0;
            pSharedMemory->header.maxEntries = (sizeof(pSharedMemory->data) / MBTCPS_MAX_JSON_ENTRY_SIZE);
        }
        else {
            // Open existing shared memory
            mbtcps_hMapFile = OpenFileMapping(
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                FALSE,                 // Do not inherit handle
                memoryName.c_str());

            if (mbtcps_hMapFile == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not open shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            pSharedMemory = (mbtcps_JsonQueue*)MapViewOfFile(
                mbtcps_hMapFile,              // Handle to map object
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                0, 0, MBTCPS_SHM_SIZE_DIAG);

            if (pSharedMemory == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not map shared memory. Code: " << GetLastError() << std::endl;
                return;
            }
        }
    }

    ~mbtcps_SharedMemoryQueue() {
        if (pSharedMemory) UnmapViewOfFile(pSharedMemory);
        if (mbtcps_hMapFile) CloseHandle(mbtcps_hMapFile);
    }

    int push(const json& entry) {
        if (errorFlag == -1) return -1; // Shared memory error

        if (pSharedMemory->header.entryCount >= pSharedMemory->header.maxEntries) {
            std::cerr << "Queue is full!" << std::endl;
            return -1;
        }

        size_t writeIndex = pSharedMemory->header.writeIndex;
        std::string serializedEntry = entry.dump();

        if (serializedEntry.size() >= MBTCPS_MAX_JSON_ENTRY_SIZE) {
            std::cerr << "JSON entry too large (max 256 bytes)." << std::endl;
            return -1;
        }

        memcpy(&pSharedMemory->data[writeIndex * MBTCPS_MAX_JSON_ENTRY_SIZE], serializedEntry.c_str(), serializedEntry.size() + 1);
        pSharedMemory->header.writeIndex = (writeIndex + 1) % pSharedMemory->header.maxEntries;
        pSharedMemory->header.entryCount++;
        return 0; // Success
    }

    int pop(json& result) {
        if (errorFlag == -1) return -1; // Shared memory error

        if (pSharedMemory->header.entryCount == 0) {
            //std::cerr << "Queue is empty." << std::endl;
            return -1;
        }

        size_t readIndex = pSharedMemory->header.readIndex;
        char buffer[MBTCPS_MAX_JSON_ENTRY_SIZE];
        memcpy(buffer, &pSharedMemory->data[readIndex * MBTCPS_MAX_JSON_ENTRY_SIZE], MBTCPS_MAX_JSON_ENTRY_SIZE);

        pSharedMemory->header.readIndex = (readIndex + 1) % pSharedMemory->header.maxEntries;
        pSharedMemory->header.entryCount--;

        result = json::parse(buffer);
        return 0; // Success
    }

    int hasError() const { return errorFlag; }

private:
    HANDLE mbtcps_hMapFile = NULL;
    mbtcps_JsonQueue* pSharedMemory = nullptr;
    std::wstring memoryName;
    bool isCreator;
    int errorFlag = 0;
};

/***************** OPCUA Server *****************/
typedef struct {
    string id;
    string operation_key;
    int index;
    int byte_offset;
    int bit_offset;
    string tag_key;
    float offset;
    TagDataType TagDataType;
}opcuas_op_datamapping_t;

typedef struct opcuas_client_server_config {
    string server_name;            // server name
    int port;                           // server port
    int no_of_custom_nameSpaces;
    vector<string> custom_nameSpaces;
    bool mandatory;                     // server mandatory
    int status;                         // server RUNNING or STOP
}opcuas_server_config_t;


typedef struct opcuas_typeString {
    bool enable;
    string value;
    opcuas_typeString() { new (&value) string(); }
    ~opcuas_typeString() { value.~string(); }
}opcuas_typeString_t;
typedef struct opcuas_id {
    int typeNum;
    opcuas_typeString_t typeString;
}opcuas_id_t;
typedef struct opcuas_id_node :opcuas_id_t {
    int no_of_addresses;
}opcuas_id_node_t;

// Structure for node settings
typedef struct {
    int ref;                             // node reference
    string server_key;
    string display_name;
    opcuas_id_node_t node_id;
    opcuas_id_t name_space;
    int data_type;
    int access_level_mask;  //0 read - 1 write - 2 read/write
    int myData_index;
}opcuas_node_config_t;

typedef struct opcuas_client_server_data_operation {
    //user parameters
    string node_key; //(key of umapNodeConfig "the same as umapServers key")
    int nodeId;
    int no_of_addresses;
    int operation_type;
    int operation_execute_count = 0;
}opcuas_operation_t;

struct opcuas_JsonQueueHeader {
    size_t writeIndex;
    size_t readIndex;
    size_t entryCount;
    size_t maxEntries;
};

struct opcuas_JsonQueue {
    opcuas_JsonQueueHeader header;
    char data[OPCUAS_SHM_SIZE_DIAG - sizeof(opcuas_JsonQueueHeader)];
};

class opcuas_SharedMemoryQueue {
public:
    opcuas_SharedMemoryQueue(const std::wstring& name, bool create) : isCreator(create), memoryName(name) {
        if (isCreator) {
            // Create shared memory
            opcuas_hMapFile = CreateFileMapping(
                INVALID_HANDLE_VALUE,    // Use paging file
                NULL,                    // Default security
                PAGE_READWRITE,          // Read/write access
                0,                      // Maximum object size (high-order DWORD)
                OPCUAS_SHM_SIZE_DIAG,     // Size of shared memory
                (LPCWSTR)memoryName.c_str()       // Name of mapping object
            );

            if (opcuas_hMapFile == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not create shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            pSharedMemory = (opcuas_JsonQueue*)MapViewOfFile(
                opcuas_hMapFile,              // Handle to map object
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                0, 0, OPCUAS_SHM_SIZE_DIAG);

            if (pSharedMemory == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not map shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            // Initialize queue header
            memset(pSharedMemory, 0, sizeof(opcuas_JsonQueue));
            pSharedMemory->header.writeIndex = 0;
            pSharedMemory->header.readIndex = 0;
            pSharedMemory->header.entryCount = 0;
            pSharedMemory->header.maxEntries = (sizeof(pSharedMemory->data) / OPCUAS_MAX_JSON_ENTRY_SIZE);
        }
        else {
            // Open existing shared memory
            opcuas_hMapFile = OpenFileMapping(
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                FALSE,                 // Do not inherit handle
                memoryName.c_str());

            if (opcuas_hMapFile == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not open shared memory. Code: " << GetLastError() << std::endl;
                return;
            }

            pSharedMemory = (opcuas_JsonQueue*)MapViewOfFile(
                opcuas_hMapFile,              // Handle to map object
                FILE_MAP_ALL_ACCESS,   // Read/write permission
                0, 0, OPCUAS_SHM_SIZE_DIAG);

            if (pSharedMemory == NULL) {
                errorFlag = -1;
                std::cerr << "Error: Could not map shared memory. Code: " << GetLastError() << std::endl;
                return;
            }
        }
    }

    ~opcuas_SharedMemoryQueue() {
        if (pSharedMemory) UnmapViewOfFile(pSharedMemory);
        if (opcuas_hMapFile) CloseHandle(opcuas_hMapFile);
    }

    int push(const json& entry) {
        if (errorFlag == -1) return -1; // Shared memory error

        if (pSharedMemory->header.entryCount >= pSharedMemory->header.maxEntries) {
            std::cerr << "Queue is full!" << std::endl;
            return -1;
        }

        size_t writeIndex = pSharedMemory->header.writeIndex;
        std::string serializedEntry = entry.dump();

        if (serializedEntry.size() >= OPCUAS_MAX_JSON_ENTRY_SIZE) {
            std::cerr << "JSON entry too large (max 256 bytes)." << std::endl;
            return -1;
        }

        memcpy(&pSharedMemory->data[writeIndex * OPCUAS_MAX_JSON_ENTRY_SIZE], serializedEntry.c_str(), serializedEntry.size() + 1);
        pSharedMemory->header.writeIndex = (writeIndex + 1) % pSharedMemory->header.maxEntries;
        pSharedMemory->header.entryCount++;
        return 0; // Success
    }

    int pop(json& result) {
        if (errorFlag == -1) return -1; // Shared memory error

        if (pSharedMemory->header.entryCount == 0) {
            //std::cerr << "Queue is empty." << std::endl;
            return -1;
        }

        size_t readIndex = pSharedMemory->header.readIndex;
        char buffer[OPCUAS_MAX_JSON_ENTRY_SIZE];
        memcpy(buffer, &pSharedMemory->data[readIndex * OPCUAS_MAX_JSON_ENTRY_SIZE], OPCUAS_MAX_JSON_ENTRY_SIZE);

        pSharedMemory->header.readIndex = (readIndex + 1) % pSharedMemory->header.maxEntries;
        pSharedMemory->header.entryCount--;

        result = json::parse(buffer);
        return 0; // Success
    }

    int hasError() const { return errorFlag; }

private:
    HANDLE opcuas_hMapFile = NULL;
    opcuas_JsonQueue* pSharedMemory = nullptr;
    std::wstring memoryName;
    bool isCreator;
    int errorFlag = 0;
};


/***************************************** Global Variables *****************************************/

json industrial_comm_config;
/***************** ABPLC *****************/
HANDLE abplc_hMapFile;
HANDLE abplc_hMapFileConfig;
HANDLE abplc_startEvent;
HANDLE abplc_endEvent;
HANDLE abplc_ackEvent;
byte* abplc_sharedData;
byte* abplc_sharedDataConfig;
byte* abplc_sharedDataDiag;
DWORD abplc_dwWaitResult;
abplc_SharedMemoryQueue* abplc_diagQueuep;
atomic<int>abplc_socketOperation;

/***************** S7 *****************/
std::string* s7_serverNames, * s7_serverIps;
HANDLE s7_hMapFile;
HANDLE s7_hMapFileConfig;
HANDLE s7_startEvent;
HANDLE s7_endEvent;
HANDLE s7_ackEvent;
byte* s7_sharedData;
byte* s7_sharedDataConfig;
byte* s7_sharedDataDiag;
DWORD s7_dwWaitResult;
s7_SharedMemoryQueue* s7_diagQueuep;
atomic<int>s7_socketOperation;

/***************** Modbus TCP Client *****************/
std::string* mbtcpc_serverNames, * mbtcpc_serverIps;
HANDLE mbtcpc_hMapFile;
HANDLE mbtcpc_hMapFileConfig;
HANDLE mbtcpc_startEvent;
HANDLE mbtcpc_endEvent;
HANDLE mbtcpc_ackEvent;
byte* mbtcpc_sharedData;
byte* mbtcpc_sharedDataConfig;
byte* mbtcpc_sharedDataDiag;
DWORD mbtcpc_dwWaitResult;
mbtcpc_SharedMemoryQueue* mbtcpc_diagQueuep;
atomic<int>mbtcpc_socketOperation;

/***************** OPCUA *****************/
HANDLE opcua_hMapFile;
HANDLE opcua_hMapFileConfig;
HANDLE opcua_startEvent;
HANDLE opcua_endEvent;
HANDLE opcua_ackEvent;
byte* opcua_sharedData;
byte* opcua_sharedDataConfig;
byte* opcua_sharedDataDiag;
DWORD opcua_dwWaitResult;
opcua_SharedMemoryQueue* opcua_diagQueuep;
atomic<int>opcua_socketOperation;

/***************** TCP Client *****************/
std::string* tcpc_serverNames, * tcpc_serverIps;
HANDLE tcpc_hMapFile;
HANDLE tcpc_hMapFileConfig;
HANDLE tcpc_startEvent;
HANDLE tcpc_endEvent;
HANDLE tcpc_ackEvent;
byte* tcpc_sharedData;
byte* tcpc_sharedDataConfig;
byte* tcpc_sharedDataDiag;
DWORD tcpc_dwWaitResult;
tcpc_SharedMemoryQueue* tcpc_diagQueuep;
atomic<int>tcpc_socketOperation;

/***************** Modbus TCP Server *****************/
std::string* mbtcps_serverNames, * mbtcps_serverIps;
HANDLE mbtcps_hMapFile;
HANDLE mbtcps_hMapFileConfig;
HANDLE mbtcps_startEvent;
HANDLE mbtcps_endEvent;
HANDLE mbtcps_ackEvent;
byte* mbtcps_sharedData;
byte* mbtcps_sharedDataConfig;
byte* mbtcps_sharedDataDiag;
DWORD mbtcps_dwWaitResult;
mbtcps_SharedMemoryQueue* mbtcps_diagQueuep;
atomic<int>mbtcps_socketOperation;

std::unordered_map<string, uint16_t> mbtcps_clientOldWrittenValue_word;

/***************** OPCUA Server *****************/
//std::string* opcuas_serverNames, * opcuas_serverIps;
HANDLE opcuas_hMapFile;
HANDLE opcuas_hMapFileConfig;
HANDLE opcuas_startEvent;
HANDLE opcuas_endEvent;
HANDLE opcuas_ackEvent;
byte* opcuas_sharedData;
byte* opcuas_sharedDataConfig;
byte* opcuas_sharedDataDiag;
DWORD opcuas_dwWaitResult;
opcuas_SharedMemoryQueue* opcuas_diagQueuep;
atomic<int>opcuas_socketOperation;

std::unordered_map<string, int32_t> opcuas_clientOldWrittenValue_dint;

/***************************************** Global Maps *****************************************/

/***************** ABPLC *****************/
//a copy of maps like last sent to the child 
unordered_map<string, abplc_opeartion_t> abplc_umap_operations;                                 // holding a full operation config that will pass to the child process
unordered_map<string, abplc_tag_t> abplc_umap_tags;                                             // holding a full tag config that will pass to the child process
unordered_map<string, abplc_op_datamapping_t> abplc_umap_datamapping;

// meta data of maps that will be stored with json files and edited with web app
unordered_map<string, json> abplc_umap_server_config_metadata;          // a part of tag config that related to server
unordered_map<string, json> abplc_umap_tag_config_metadata;             // a part of tag config   
unordered_map<string, json> abplc_umap_operation_config_metadata;             // full opeartion config   
unordered_map<string, json> abplc_umap_operation_datamapping_config_metadata; // operation data mapping config

/***************** S7 *****************/
//a copy of maps like last sent to the child 
unordered_map<string, s7_server_config_t> s7_umapServerConfig;
unordered_map<string, s7_operation_t> s7_umapServerOperation;
unordered_map<string, s7_op_datamapping_t> s7_umap_datamapping;

// meta data of maps that will be stored with json files and edited with web app
unordered_map<string, json> s7_umap_server_config_metadata;          // a part of tag config that related to server
unordered_map<string, json> s7_umap_operation_config_metadata;             // full opeartion config   
unordered_map<string, json> s7_umap_operation_datamapping_config_metadata; // operation data mapping config

/***************** Modbus TCP Client *****************/
//a copy of maps like last sent to the child 
unordered_map<string, mbtcpc_server_config_t> mbtcpc_umapServerConfig;
unordered_map<string, mbtcpc_operation_t> mbtcpc_umapServerOperation;
unordered_map<string, mbtcpc_op_datamapping_t> mbtcpc_umap_datamapping;

// meta data of maps that will be stored with json files and edited with web app
unordered_map<string, json> mbtcpc_umap_server_config_metadata;          // a part of tag config that related to server
unordered_map<string, json> mbtcpc_umap_operation_config_metadata;             // full opeartion config   
unordered_map<string, json> mbtcpc_umap_operation_datamapping_config_metadata; // operation data mapping config

/***************** opcua *****************/
//a copy of maps like last sent to the child 
unordered_map<string, opcua_server_config_t> opcua_umapServerConfig;
unordered_map<string, opcua_operation_t> opcua_umapServerOperation;
unordered_map<string, opcua_op_datamapping_t> opcua_umap_datamapping;

// meta data of maps that will be stored with json files and edited with web app
unordered_map<string, json> opcua_umap_server_config_metadata;          // a part of tag config that related to server
unordered_map<string, json> opcua_umap_operation_config_metadata;             // full opeartion config   
unordered_map<string, json> opcua_umap_operation_datamapping_config_metadata; // operation data mapping config

/***************** TCP Client *****************/
//a copy of maps like last sent to the child 
unordered_map<string, tcpc_server_config_t> tcpc_umapServerConfig;
unordered_map<string, tcpc_operation_t> tcpc_umapServerOperation;
unordered_map<string, tcpc_op_datamapping_t> tcpc_umap_datamapping;

// meta data of maps that will be stored with json files and edited with web app
unordered_map<string, json> tcpc_umap_server_config_metadata;          // a part of tag config that related to server
unordered_map<string, json> tcpc_umap_operation_config_metadata;             // full opeartion config   
unordered_map<string, json> tcpc_umap_operation_datamapping_config_metadata; // operation data mapping config

/***************** Modbus TCP Server *****************/
//a copy of maps like last sent to the child 
unordered_map<string, mbtcps_server_config_t> mbtcps_umapServerConfig;
unordered_map<string, mbtcps_operation_t> mbtcps_umapServerOperation;
unordered_map<string, mbtcps_op_datamapping_t> mbtcps_umap_datamapping;

// meta data of maps that will be stored with json files and edited with web app
unordered_map<string, json> mbtcps_umap_server_config_metadata;          // a part of tag config that related to server
unordered_map<string, json> mbtcps_umap_operation_config_metadata;             // full opeartion config   
unordered_map<string, json> mbtcps_umap_operation_datamapping_config_metadata; // operation data mapping config

/***************** OPCUA Server *****************/
//a copy of maps like last sent to the child 
unordered_map<string, opcuas_server_config_t> opcuas_umapServerConfig;
unordered_map<string, opcuas_node_config_t> opcuas_umapNodeConfig;
unordered_map<string, opcuas_operation_t> opcuas_umapServerOperation;
unordered_map<string, opcuas_op_datamapping_t> opcuas_umap_datamapping;

// meta data of maps that will be stored with json files and edited with web app
unordered_map<string, json> opcuas_umap_server_config_metadata;          // a part of tag config that related to server
unordered_map<string, json> opcuas_umap_node_config_metadata;          // a part of tag config that related to server
unordered_map<string, json> opcuas_umap_operation_config_metadata;             // full opeartion config   
unordered_map<string, json> opcuas_umap_operation_datamapping_config_metadata; // operation data mapping config

/******************************************************************************************************************************/
// not needed for Manduor
std::unordered_map<std::string, std::function<json(const json&)>> actions;
std::unordered_map<std::string, std::function<json(const json&)>> request_type;


std::unordered_map<string, bool             > globalBoolTags;                                             //bool
std::unordered_map<string, uint8_t          > globalByteTags; 		                                      //byte
std::unordered_map<string, uint16_t         > globalWordTags; 		                                      //word
std::unordered_map<string, uint32_t         > globalUIntTags;	                                          //unsigned int
std::unordered_map<string, uint64_t         > globalLongLongTags;	                                      //long long
std::unordered_map<string, int8_t           > globalInt8Tags;		                                      //signed int8
std::unordered_map<string, int16_t          > globalInt16Tags;		                                      //signed int16
std::unordered_map<string, int32_t          > globalInt32Tags;		                                      //signed int32
std::unordered_map<string, int64_t          > globalInt64Tags;		                                      //signed int64
std::unordered_map<string, float            > globalFloatTags;		                                      //float
std::unordered_map<string, double           > globalDoubleTags;		                                      //double
std::unordered_map<string, long double      > globalLongDoubleTags;                                       //long double
std::unordered_map<string, char             > globalCharTags;		                                      //char
std::unordered_map<std::string, wchar_t     > globalWideCharTags; 	                                      //wide char
std::unordered_map<string, string           > globalStringTags;		                                      //string
std::unordered_map<std::string, std::wstring> globalWideStringTags;                                       //wide string
std::unordered_map<string, int              > globalIntTags;		                                      //signed INT  
std::unordered_map<string, int8_t             > globalSIntTags;                                           // small int
