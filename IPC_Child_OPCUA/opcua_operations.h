#ifndef COMPLETE_OPCUA_OPERATIONS_H
#define COMPLETE_OPCUA_OPERATIONS_H

int readValue_idNum_int32( string opKey, int nsIndex, int nodeId, int32_t* readValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);

    UA_StatusCode status = UA_Client_readValueAttribute(client, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_INT32])) {
        *readValue = *(int32_t*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + opKey + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Read Operation Error - " + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));

        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idNum_int16( string opKey, int nsIndex, int nodeId, int16_t* readValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Client_readValueAttribute(client, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_INT16])) {
        *readValue = *(int16_t*)value.data;
    }
    else {

        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + opKey + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Read Operation Error - " + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idNum_byte( string opKey, int nsIndex, int nodeId, byte* readValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Client_readValueAttribute(client, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_BYTE])) {
        *readValue = *(byte*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + opKey + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Read Operation Error - " + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idNum_int64( string opKey, int nsIndex, int nodeId, int64_t* readValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Client_readValueAttribute(client, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_INT64])) {
        *readValue = *(int64_t*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + opKey + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Read Operation Error - " + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idNum_float( string opKey, int nsIndex, int nodeId, float* readValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Client_readValueAttribute(client, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_FLOAT])) {
        *readValue = *(float*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + opKey + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Read Operation Error - " + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idNum_bit( string opKey, int nsIndex, int nodeId, bool* readValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Client_readValueAttribute(client, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_BOOLEAN])) {
        *readValue = *(bool*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + opKey + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Read Operation Error - " + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idNum_string( string opKey, int nsIndex, int nodeId, string* readValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Client_readValueAttribute(client, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_STRING])) {
        *readValue = *(string*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + opKey + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Read Operation Error - " + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}

int readValue_idStr_int32( string opKey, int nsIndex, char* nodeId, int32_t* readValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);

    UA_StatusCode status = UA_Client_readValueAttribute(client, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_INT32])) {
        *readValue = *(int32_t*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + opKey + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Read Operation Error - " + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idStr_int16( string opKey, int nsIndex, char* nodeId, int16_t* readValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Client_readValueAttribute(client, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_INT16])) {
        *readValue = *(int16_t*)value.data;
    }
    else {

        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + opKey + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Read Operation Error - " + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idStr_byte( string opKey, int nsIndex, char* nodeId, byte* readValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Client_readValueAttribute(client, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_BYTE])) {
        *readValue = *(byte*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + opKey + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Read Operation Error - " + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idStr_int64( string opKey, int nsIndex, char* nodeId, int64_t* readValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Client_readValueAttribute(client, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_INT64])) {
        *readValue = *(int64_t*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + opKey + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Read Operation Error - " + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idStr_float( string opKey, int nsIndex, char* nodeId, float* readValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Client_readValueAttribute(client, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_FLOAT])) {
        *readValue = *(float*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + opKey + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Read Operation Error - " + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idStr_bit( string opKey, int nsIndex, char* nodeId, bool* readValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Client_readValueAttribute(client, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_BOOLEAN])) {
        *readValue = *(bool*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + opKey + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Read Operation Error - " + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idStr_string( string opKey, int nsIndex, char* nodeId, string* readValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Client_readValueAttribute(client, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_STRING])) {
        *readValue = *(string*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + opKey + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Read Operation Error - " + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}


int writeValue_idNum_int32( string opKey, int nsIndex, int nodeId, int32_t newValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_INT32]);

    UA_StatusCode status = UA_Client_writeValueAttribute(client, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + opKey + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Write Operation Error - " + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idNum_int16(string opKey, int nsIndex, int nodeId, int16_t newValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_INT16]);

    UA_StatusCode status = UA_Client_writeValueAttribute(client, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + opKey + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Write Operation Error - " + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idNum_byte(string opKey, int nsIndex, int nodeId, byte newValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_BYTE]);

    UA_StatusCode status = UA_Client_writeValueAttribute(client, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + opKey + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Write Operation Error - " + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idNum_int64(string opKey, int nsIndex, int nodeId, int64_t newValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_INT64]);

    UA_StatusCode status = UA_Client_writeValueAttribute(client, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + opKey + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Write Operation Error - " + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idNum_float(string opKey, int nsIndex, int nodeId, float newValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_FLOAT]);

    UA_StatusCode status = UA_Client_writeValueAttribute(client, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + opKey + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Write Operation Error - " + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idNum_bit(string opKey, int nsIndex, int nodeId, bool newValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_BOOLEAN]);

    UA_StatusCode status = UA_Client_writeValueAttribute(client, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + opKey + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Write Operation Error - " + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idNum_string(string opKey, int nsIndex, int nodeId, string newValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_STRING]);

    UA_StatusCode status = UA_Client_writeValueAttribute(client, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + opKey + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Write Operation Error - " + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}

int writeValue_idStr_int32( string opKey, int nsIndex, char* nodeId, int32_t newValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_INT32]);

    UA_StatusCode status = UA_Client_writeValueAttribute(client, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + opKey + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Write Operation Error - " + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idStr_int16( string opKey, int nsIndex, char* nodeId, int16_t newValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_INT16]);

    UA_StatusCode status = UA_Client_writeValueAttribute(client, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + opKey + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Write Operation Error - " + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idStr_byte(string opKey, int nsIndex, char* nodeId, byte newValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_BYTE]);

    UA_StatusCode status = UA_Client_writeValueAttribute(client, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + opKey + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Write Operation Error - " + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idStr_int64(string opKey, int nsIndex, char* nodeId, int64_t newValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_INT64]);

    UA_StatusCode status = UA_Client_writeValueAttribute(client, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + opKey + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Write Operation Error - " + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idStr_float(string opKey, int nsIndex, char* nodeId, float newValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_FLOAT]);

    UA_StatusCode status = UA_Client_writeValueAttribute(client, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + opKey + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Write Operation Error - " + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idStr_bit(string opKey, int nsIndex, char* nodeId, bool newValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_BOOLEAN]);

    UA_StatusCode status = UA_Client_writeValueAttribute(client, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + opKey + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Write Operation Error - " + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idStr_string(string opKey, int nsIndex, char* nodeId, string newValue) {
    string key = opcua_umapServerOperation[opKey].server_key;
    if (!opcua_umapServers.count(key)) {
        cerr << "Connection failed: the server key: " << key << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Client* client = opcua_umapServers[key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_STRING]);

    UA_StatusCode status = UA_Client_writeValueAttribute(client, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + opKey + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(opKey, (string)"Write Operation Error - " + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}


#endif