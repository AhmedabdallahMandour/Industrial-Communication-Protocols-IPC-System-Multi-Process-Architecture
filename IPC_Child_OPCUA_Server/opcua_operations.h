#ifndef COMPLETE_OPCUA_OPERATIONS_H
#define COMPLETE_OPCUA_OPERATIONS_H

int readValue_idNum_int32( string nodeKey, int nsIndex, int nodeId, int32_t* readValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);

    UA_StatusCode status = UA_Server_readValue(server, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_INT32])) {
        *readValue = *(int32_t*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + nodeKey + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Read Operation Error - " + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));

        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idNum_int16(string nodeKey, int nsIndex, int nodeId, int16_t* readValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Server_readValue(server, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_INT16])) {
        *readValue = *(int16_t*)value.data;
    }
    else {

        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + nodeKey + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Read Operation Error - " + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idNum_byte(string nodeKey, int nsIndex, int nodeId, byte* readValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Server_readValue(server, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_BYTE])) {
        *readValue = *(byte*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + nodeKey + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Read Operation Error - " + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idNum_int64(string nodeKey, int nsIndex, int nodeId, int64_t* readValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Server_readValue(server, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_INT64])) {
        *readValue = *(int64_t*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + nodeKey + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Read Operation Error - " + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idNum_float(string nodeKey, int nsIndex, int nodeId, float* readValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Server_readValue(server, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_FLOAT])) {
        *readValue = *(float*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + nodeKey + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Read Operation Error - " + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idNum_bit(string nodeKey, int nsIndex, int nodeId, bool* readValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Server_readValue(server, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_BOOLEAN])) {
        *readValue = *(bool*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + nodeKey + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Read Operation Error - " + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idNum_string(string nodeKey, int nsIndex, int nodeId, string* readValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Server_readValue(server, UA_NODEID_NUMERIC(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_STRING])) {
        *readValue = *(string*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + nodeKey + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Read Operation Error - " + " Failed to read value from node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}

int readValue_idStr_int32(string nodeKey, int nsIndex, char* nodeId, int32_t* readValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);

    UA_StatusCode status = UA_Server_readValue(server, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_INT32])) {
        *readValue = *(int32_t*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + nodeKey + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Read Operation Error - " + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idStr_int16(string nodeKey, int nsIndex, char* nodeId, int16_t* readValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Server_readValue(server, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_INT16])) {
        *readValue = *(int16_t*)value.data;
    }
    else {

        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + nodeKey + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Read Operation Error - " + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idStr_byte(string nodeKey, int nsIndex, char* nodeId, byte* readValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Server_readValue(server, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_BYTE])) {
        *readValue = *(byte*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + nodeKey + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Read Operation Error - " + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idStr_int64(string nodeKey, int nsIndex, char* nodeId, int64_t* readValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Server_readValue(server, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_INT64])) {
        *readValue = *(int64_t*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + nodeKey + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Read Operation Error - " + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idStr_float(string nodeKey, int nsIndex, char* nodeId, float* readValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Server_readValue(server, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_FLOAT])) {
        *readValue = *(float*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + nodeKey + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Read Operation Error - " + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idStr_bit(string nodeKey, int nsIndex, char* nodeId, bool* readValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Server_readValue(server, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_BOOLEAN])) {
        *readValue = *(bool*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + nodeKey + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Read Operation Error - " + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}
int readValue_idStr_string(string nodeKey, int nsIndex, char* nodeId, string* readValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to store the value
    UA_Variant_init(&value);
    UA_StatusCode status = UA_Server_readValue(server, UA_NODEID_STRING(nsIndex, nodeId), &value);
    if (status == UA_STATUSCODE_GOOD && UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_STRING])) {
        *readValue = *(string*)value.data;
    }
    else {
        //std::cerr << "Failed to read value from node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Read Operation Error", "Operation key: " + nodeKey + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Read Operation Error - " + " Failed to read value from node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }

    UA_Variant_clear(&value);
    return 0;
}


int writeValue_idNum_int32( string nodeKey, int nsIndex, int nodeId, int32_t newValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_INT32]);

    UA_StatusCode status = UA_Server_writeValue(server, UA_NODEID_NUMERIC(nsIndex, nodeId), value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + nodeKey + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Write Operation Error - " + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idNum_int16(string nodeKey, int nsIndex, int nodeId, int16_t newValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_INT16]);

    UA_StatusCode status = UA_Server_writeValue(server, UA_NODEID_NUMERIC(nsIndex, nodeId), value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + nodeKey + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Write Operation Error - " + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idNum_byte(string nodeKey, int nsIndex, int nodeId, byte newValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_BYTE]);

    UA_StatusCode status = UA_Server_writeValue(server, UA_NODEID_NUMERIC(nsIndex, nodeId), value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + nodeKey + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Write Operation Error - " + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idNum_int64(string nodeKey, int nsIndex, int nodeId, int64_t newValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_INT64]);

    UA_StatusCode status = UA_Server_writeValue(server, UA_NODEID_NUMERIC(nsIndex, nodeId), value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + nodeKey + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Write Operation Error - " + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idNum_float(string nodeKey, int nsIndex, int nodeId, float newValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_FLOAT]);

    UA_StatusCode status = UA_Server_writeValue(server, UA_NODEID_NUMERIC(nsIndex, nodeId), value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + nodeKey + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Write Operation Error - " + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idNum_bit(string nodeKey, int nsIndex, int nodeId, bool newValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_BOOLEAN]);

    UA_StatusCode status = UA_Server_writeValue(server, UA_NODEID_NUMERIC(nsIndex, nodeId), value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + nodeKey + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Write Operation Error - " + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idNum_string(string nodeKey, int nsIndex, int nodeId, string newValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_STRING]);

    UA_StatusCode status = UA_Server_writeValue(server, UA_NODEID_NUMERIC(nsIndex, nodeId), value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + nodeKey + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Write Operation Error - " + " Failed to write value to node: " + to_string(nodeId) + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}

int writeValue_idStr_int32(string nodeKey, int nsIndex, char* nodeId, int32_t newValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_INT32]);

    UA_StatusCode status = UA_Server_writeValue(server, UA_NODEID_STRING(nsIndex, nodeId), value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + nodeKey + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Write Operation Error - " + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idStr_int16(string nodeKey, int nsIndex, char* nodeId, int16_t newValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_INT16]);

    UA_StatusCode status = UA_Server_writeValue(server, UA_NODEID_STRING(nsIndex, nodeId), value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + nodeKey + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Write Operation Error - " + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idStr_byte(string nodeKey, int nsIndex, char* nodeId, byte newValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_BYTE]);

    UA_StatusCode status = UA_Server_writeValue(server, UA_NODEID_STRING(nsIndex, nodeId), value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + nodeKey + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Write Operation Error - " + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idStr_int64(string nodeKey, int nsIndex, char* nodeId, int64_t newValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_INT64]);

    UA_StatusCode status = UA_Server_writeValue(server, UA_NODEID_STRING(nsIndex, nodeId), value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + nodeKey + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Write Operation Error - " + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idStr_float(string nodeKey, int nsIndex, char* nodeId, float newValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_FLOAT]);

    UA_StatusCode status = UA_Server_writeValue(server, UA_NODEID_STRING(nsIndex, nodeId), value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + nodeKey + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Write Operation Error - " + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idStr_bit(string nodeKey, int nsIndex, char* nodeId, bool newValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_BOOLEAN]);

    UA_StatusCode status = UA_Server_writeValue(server, UA_NODEID_STRING(nsIndex, nodeId), value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + nodeKey + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Write Operation Error - " + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}
int writeValue_idStr_string(string nodeKey, int nsIndex, char* nodeId, string newValue) {
    if (!umapNodeSetting.count(nodeKey)) {
        cerr << "Node key: " << nodeKey << " is not included in umapServers" << endl;
        return -1;
    }
    UA_Server* server = umapServers[umapNodeSetting[nodeKey].server_key];
    UA_Variant value; // Variable to hold the value
    UA_Variant_setScalar(&value, &newValue, &UA_TYPES[UA_TYPES_STRING]);

    UA_StatusCode status = UA_Server_writeValue(server, UA_NODEID_STRING(nsIndex, nodeId), value);
    if (status != UA_STATUSCODE_GOOD) {
        //std::cerr << "Failed to write value to node \"" << nodeId << "\". Status: " << UA_StatusCode_name(status) << std::endl;
        std::lock_guard<std::mutex> guard(myMutex);
        //logActionJson("Write Operation Error", "Operation key: " + nodeKey + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        diagLogJson(nodeKey, (string)"Write Operation Error - " + " Failed to write value to node: " + nodeId + " -> " + UA_StatusCode_name(status));
        return -1;
    }
    return 0;
}


#endif