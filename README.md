# Industrial Communication Protocols IPC System – Multi-Process Architecture

## Overview

A modular C++ system for industrial communication using **IPC** and **shared memory**, featuring a central `IPC_Parent` process that manages configuration, shared data, and child protocol handlers.

## Architecture

- **Parent Process:** `IPC_Parent`  
- **Child Processes:**  
  - `IPC_Child_ABPLC`  
  - `IPC_Child_Modbus_Client`  
  - `IPC_Child_Modbus_Server`  
  - `IPC_Child_OPCUA`  
  - `IPC_Child_OPCUA_Server`  
  - `IPC_Child_S7_final`  
  - `IPC_Child_TCP_Client`

## Features

### Shared Memory
- Store/parse JSON
- Memory offset calculation
- Data mapping for tags/operations

### Configuration Management
- Add/Delete/Get/Update for:
  - Tags
  - Operations
  - Servers
- Save/Load all configurations

### Process Control
- Start, Stop, Reconfigure child processes
- Signal-based sync and state management

### Protocol Operations (ABPLC)
- DLL extraction/cleanup
- Tag read/write
- Execute operations
- Connection and diagnostics status tracking

### Utility Functions
- Data type detection
- Metadata validation (uniqueness checks)
- Operation memory indexing
- API testing & industrial logic evaluation

## Use Cases

- Real-time industrial communication
- Protocol simulation (Modbus, ABPLC, S7, OPC UA, etc.)
- Config-driven runtime behavior
- Unified interface for diagnostics and control