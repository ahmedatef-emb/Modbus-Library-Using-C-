# Modbus Communication Library

A portable, modern C++17 Modbus RTU library for reading and writing Modbus frames over **UART (RS-485)** and **TCP/IP**. Designed for industrial applications such as energy meters, inverters, batteries, and other distributed devices that communicate over long distances.

The library supports both **Client (Master)** and **Server (Slave)** roles and implements all standard Modbus function codes with proper error handling via Modbus exception response frames.

---

## Table of Contents

- [Features](#features)
- [Architecture](#architecture)
- [Project Structure](#project-structure)
- [Building](#building)
- [Quick Start](#quick-start)
  - [Server Example](#server-example)
  - [Client Example](#client-example)
- [API Reference](#api-reference)
  - [Client API](#client-api)
  - [Server API](#server-api)
  - [Register Map](#register-map)
  - [Transport Layer](#transport-layer)
- [Endianness](#endianness)
- [Error Handling](#error-handling)
- [Compile-Time Register Layout](#compile-time-register-layout)
- [Platform Support](#platform-support)
- [Running the Demo](#running-the-demo)
- [Testing](#testing)

---

## Features

| Feature                        | Status |
|--------------------------------|--------|
| Modbus RTU framing (CRC-16)    | ✅      |
| UART / RS-485 transport        | ✅      |
| TCP/IP transport               | ✅      |
| Client (Master) role           | ✅      |
| Server (Slave) role            | ✅      |
| All 8 standard function codes  | ✅      |
| Modbus exception responses     | ✅      |
| Compile-time register layout   | ✅      |
| Big-endian ↔ host conversion   | ✅      |
| Platform abstraction           | ✅      |
| Windows support                | ✅      |
| Linux / POSIX support          | ✅      |

### Supported Function Codes

| Code   | Function                  | Client | Server |
|--------|---------------------------|--------|--------|
| `0x01` | Read Coils                | ✅      | ✅      |
| `0x02` | Read Discrete Inputs      | ✅      | ✅      |
| `0x03` | Read Holding Registers    | ✅      | ✅      |
| `0x04` | Read Input Registers      | ✅      | ✅      |
| `0x05` | Write Single Coil         | ✅      | ✅      |
| `0x06` | Write Single Register     | ✅      | ✅      |
| `0x0F` | Write Multiple Coils      | ✅      | ✅      |
| `0x10` | Write Multiple Registers  | ✅      | ✅      |

---

## Architecture

The library is structured in clean, decoupled layers:

```
┌──────────────────────────────────────────────────────┐
│                  Application Layer                    │
│          (modbus_server_app / modbus_client_app)      │
├──────────────────────────────────────────────────────┤
│               High-Level Library API                  │
│            CModBusServer  /  CModBusClient            │
├──────────────────────────────────────────────────────┤
│                  Protocol Layer                       │
│   ModbusFunctionHandler ← CModBusFrame ← CRC-16      │
│                    ModbusException                     │
├──────────────┬────────────────────┬──────────────────┤
│  Data Model  │                    │  Transport Layer  │
│ IRegisterMap │                    │   ITransport      │
│   (interface)│                    │    (interface)     │
│              │                    │                    │
│ CModBusReg-  │                    │ TcpServerTransport │
│ isterMap<>   │                    │ TcpClientTransport │
│ (templated)  │                    │ UartTransport      │
└──────────────┘                    └───────────────────┘
```

**Key design principles:**

- **`ITransport` interface** — The library never depends on a specific transport implementation. Swap between TCP, UART, or any custom transport without changing library code.
- **`IRegisterMap` interface** — The server's data model is abstracted. Use the provided `CModBusRegisterMap<>` template or implement your own.
- **Modbus exception frames** — Protocol errors produce proper Modbus exception response frames (function code | `0x80` + exception code) instead of crashing the server.

---

## Project Structure

```
modbus-lib/
├── include/modbus/             # Public headers
│   ├── modbus_types.hpp        # Function codes, exception codes, constants
│   ├── modbus_exception.hpp    # ModbusException class
│   ├── modbus_endian.hpp       # Big-endian conversion utilities
│   ├── modbus_frame.hpp        # CModBusFrame (serialize / deserialize)
│   ├── modbus_crc.hpp          # CRC-16 computation & verification
│   ├── modbus_register_map.hpp # IRegisterMap + CModBusRegisterMap<>
│   ├── modbus_functions.hpp    # ModbusFunctionHandler (all 8 FCs)
│   ├── modbus_client.hpp       # CModBusClient (Master)
│   ├── modbus_server.hpp       # CModBusServer (Slave)
│   ├── transport.hpp           # ITransport abstract interface
│   ├── tcp_transport.hpp       # TCP server + client transports
│   └── uart_transport.hpp      # UART / serial port transport
│
├── src/
│   ├── protocol/
│   │   ├── crc.cpp             # CRC-16 (polynomial 0xA001)
│   │   ├── frame.cpp           # Frame serialization with CRC
│   │   └── functions.cpp       # All 8 function code handlers
│   ├── client/
│   │   └── modbus_client.cpp   # Client API implementation
│   ├── server/
│   │   └── modbus_server.cpp   # Server main loop
│   ├── transport/
│   │   ├── tcp_transport.cpp   # TCP (Winsock / POSIX sockets)
│   │   └── uart_transport.cpp  # UART (Win32 / POSIX termios)
│   └── utils/
│       └── logger.cpp          # (reserved for future logging)
│
├── apps/
│   ├── modbus_server_app.cpp   # Demo server console application
│   └── modbus_client_app.cpp   # Demo client console application
│
├── tests/
│   ├── test_crc.cpp            # CRC-16 unit test
│   ├── test_frame.cpp          # Frame serialization test
│   ├── test_server.cpp         # Server smoke test
│   └── test_client.cpp         # Client smoke test
│
├── docs/
│   ├── architecture.md
│   └── diagrams.puml
│
├── Makefile
└── README.md                   # ← You are here
```

---

## Building

### Prerequisites

- **C++17** compiler (GCC 6+, Clang 5+, or MSVC 2017+)
- **Windows**: MinGW with g++ or MSVC — Winsock2 is linked automatically
- **Linux**: GCC or Clang — no extra dependencies

### Build with Make

```bash
# Build demo applications
make apps

# Build unit tests
make tests

# Build everything
make all

# Clean build artifacts
make clean
```

### Build Manually (g++)

```bash
# ── Server ───────────────────────────────────────────
g++ -std=c++17 -Wall -Iinclude                 \
    apps/modbus_server_app.cpp                  \
    src/protocol/crc.cpp                        \
    src/protocol/frame.cpp                      \
    src/protocol/functions.cpp                  \
    src/transport/tcp_transport.cpp             \
    src/transport/uart_transport.cpp            \
    src/client/modbus_client.cpp                \
    src/server/modbus_server.cpp                \
    -lws2_32 -o modbus_server.exe

# ── Client ───────────────────────────────────────────
g++ -std=c++17 -Wall -Iinclude                 \
    apps/modbus_client_app.cpp                  \
    src/protocol/crc.cpp                        \
    src/protocol/frame.cpp                      \
    src/protocol/functions.cpp                  \
    src/transport/tcp_transport.cpp             \
    src/transport/uart_transport.cpp            \
    src/client/modbus_client.cpp                \
    src/server/modbus_server.cpp                \
    -lws2_32 -o modbus_client.exe
```

> **Note:** On Linux, omit `-lws2_32` (Winsock is Windows-only).

---

## Quick Start

### Server Example

```cpp
#include "modbus/modbus_server.hpp"
#include "modbus/modbus_register_map.hpp"
#include "modbus/tcp_transport.hpp"

int main()
{
    // Define register layout at compile time:
    //   50 holding registers, 30 input registers,
    //   32 coils, 16 discrete inputs
    modbus::CModBusRegisterMap<50, 30, 32, 16> registers;

    // Pre-populate with application data
    registers.write_holding_register(0, 1000);   // e.g. Voltage (mV)
    registers.write_holding_register(1, 2500);   // e.g. Current (mA)
    registers.write_input_register(0,  3300);    // e.g. Temperature
    registers.write_coil(0, true);               // e.g. Relay ON

    // Create transport and server
    modbus::TcpServerTransport transport(1502);
    modbus::protocol::CModBusServer server(transport, registers, /*slave_addr=*/1);

    server.run();  // Blocks until server.stop() is called
    return 0;
}
```

### Client Example

```cpp
#include "modbus/modbus_client.hpp"
#include "modbus/modbus_exception.hpp"
#include "modbus/tcp_transport.hpp"
#include <iostream>

int main()
{
    modbus::TcpClientTransport transport("127.0.0.1", 1502);
    modbus::CModBusClient client(transport, /*server_addr=*/1);

    // Read 3 holding registers starting at address 0
    auto values = client.read_holding_registers(0, 3);
    for (size_t i = 0; i < values.size(); ++i)
        std::cout << "Register[" << i << "] = " << values[i] << std::endl;

    // Write a single register
    client.write_single_register(5, 9999);

    // Write a coil
    client.write_single_coil(0, true);

    // Handle errors gracefully
    try {
        client.read_holding_registers(999, 1);  // Out of range
    } catch (const modbus::ModbusException& e) {
        std::cerr << "Modbus error: " << e.what()
                  << " (code 0x" << std::hex << (int)e.code() << ")" << std::endl;
    }

    return 0;
}
```

### Using UART Instead of TCP

```cpp
#include "modbus/uart_transport.hpp"

// Windows
modbus::UartTransport transport("COM3", 9600);

// Linux
modbus::UartTransport transport("/dev/ttyUSB0", 9600);

// Then use with CModBusClient or CModBusServer exactly the same way
modbus::CModBusClient client(transport, 1);
```

---

## API Reference

### Client API

The `CModBusClient` class provides one method per standard Modbus operation:

```cpp
class CModBusClient
{
public:
    // Constructor: specify transport and target server address (1-247)
    CModBusClient(ITransport& transport, uint8_t server_address = 1);

    // ── Coil Operations (1-bit, read/write) ──────────────────────
    std::vector<bool> read_coils(uint16_t address, uint16_t quantity);           // FC 0x01
    void write_single_coil(uint16_t address, bool value);                       // FC 0x05
    void write_multiple_coils(uint16_t address, const std::vector<bool>& vals); // FC 0x0F

    // ── Discrete Input Operations (1-bit, read-only) ─────────────
    std::vector<bool> read_discrete_inputs(uint16_t address, uint16_t qty);     // FC 0x02

    // ── Register Operations (16-bit) ─────────────────────────────
    std::vector<uint16_t> read_holding_registers(uint16_t addr, uint16_t qty);  // FC 0x03
    std::vector<uint16_t> read_input_registers(uint16_t addr, uint16_t qty);    // FC 0x04
    void write_single_register(uint16_t address, uint16_t value);               // FC 0x06
    void write_multiple_registers(uint16_t addr,
                                  const std::vector<uint16_t>& values);         // FC 0x10
};
```

All methods throw `modbus::ModbusException` if the server returns an exception response.

### Server API

```cpp
class CModBusServer
{
public:
    // Constructor: transport, register map, and this server's slave address
    CModBusServer(ITransport& transport, IRegisterMap& register_map,
                  uint8_t slave_address = 1);

    void run();   // Start the server loop (blocks)
    void stop();  // Signal the server to stop gracefully
};
```

The server automatically:
- Filters requests by slave address (ignores frames not addressed to it)
- Handles broadcast address (`0x00`) — processes but does not respond
- Catches all exceptions — returns Modbus exception frames, never crashes
- Dispatches to the correct handler for all 8 function codes

### Register Map

The Modbus data model is defined by the `IRegisterMap` interface and the compile-time configurable `CModBusRegisterMap<>` template:

```cpp
// Abstract interface — implement your own if needed
class IRegisterMap
{
public:
    virtual bool     read_coil(uint16_t address) const = 0;
    virtual void     write_coil(uint16_t address, bool value) = 0;
    virtual size_t   coil_count() const = 0;

    virtual bool     read_discrete_input(uint16_t address) const = 0;
    virtual size_t   discrete_input_count() const = 0;

    virtual uint16_t read_input_register(uint16_t address) const = 0;
    virtual void     write_input_register(uint16_t address, uint16_t value) = 0;
    virtual size_t   input_register_count() const = 0;

    virtual uint16_t read_holding_register(uint16_t address) const = 0;
    virtual void     write_holding_register(uint16_t address, uint16_t value) = 0;
    virtual size_t   holding_register_count() const = 0;
};

// Compile-time configurable — template parameters define table sizes
template<size_t HoldingCount    = 100,
         size_t InputRegCount   = 100,
         size_t CoilCount       = 100,
         size_t DiscreteInCount = 100>
class CModBusRegisterMap : public IRegisterMap { /* ... */ };
```

### Transport Layer

All transports implement the `ITransport` interface:

```cpp
class ITransport
{
public:
    virtual ~ITransport() = default;
    virtual std::vector<uint8_t> receive() = 0;           // Receive raw bytes
    virtual void send(const std::vector<uint8_t>& data) = 0;  // Send raw bytes
};
```

**Built-in transports:**

| Class                | Description                               | Header                  |
|----------------------|-------------------------------------------|-------------------------|
| `TcpServerTransport` | TCP server — listens and accepts a client | `tcp_transport.hpp`     |
| `TcpClientTransport` | TCP client — connects to a server         | `tcp_transport.hpp`     |
| `UartTransport`      | Serial port (COM / /dev/tty)              | `uart_transport.hpp`    |

**Custom transports:** Implement `ITransport` to add support for any medium (e.g., Bluetooth, SPI, USB, or an RTOS queue).

---

## Endianness

The Modbus protocol uses **big-endian** (network byte order) for all 16-bit data values in the frame payload. The CRC-16 field uses **little-endian** (low byte first).

The library handles all conversions automatically. Centralized utilities are provided in `modbus_endian.hpp`:

```cpp
#include "modbus/modbus_endian.hpp"

std::vector<uint8_t> buffer;
modbus::utils::encode_uint16_be(buffer, 0x1234);  // Appends 0x12, 0x34

uint16_t val = modbus::utils::decode_uint16_be(buffer, 0);  // Returns 0x1234
```

You do **not** need to call these directly — the client and server handle endianness internally.

---

## Error Handling

The library implements the standard **Modbus exception response** mechanism:

### Exception Response Frame Format

```
+----------+------------------+----------------+---------+
| Address  | FC | 0x80         | Exception Code | CRC-16  |
| 1 byte   | 1 byte           | 1 byte         | 2 bytes |
+----------+------------------+----------------+---------+
```

### Supported Exception Codes

| Code   | Name                   | Meaning                            |
|--------|------------------------|------------------------------------|
| `0x01` | Illegal Function       | Function code not supported        |
| `0x02` | Illegal Data Address   | Register/coil address out of range |
| `0x03` | Illegal Data Value     | Invalid value in request data      |
| `0x04` | Server Device Failure  | Unrecoverable error during processing |

### Server Behavior

When the server encounters an error:
1. It catches the `ModbusException` internally
2. Builds a proper exception response frame
3. Sends it back to the client
4. **Continues running** — the server never crashes on bad requests

### Client Behavior

When the client receives an exception response:
1. It detects the error flag (`FC | 0x80`)
2. Throws a `modbus::ModbusException` with the exception code and a human-readable message

```cpp
try {
    client.read_holding_registers(999, 1);
} catch (const modbus::ModbusException& e) {
    std::cout << e.what();       // "Server exception: Illegal Data Address"
    std::cout << (int)e.code();  // 2 (0x02)
}
```

---

## Compile-Time Register Layout

The server's register layout is configured entirely at **compile time** via C++ template parameters. This means:

- **Zero runtime overhead** for size checks — sizes are known at compile time
- **Memory is allocated exactly** to your needs — no wasted space
- **Type-safe** — mismatched sizes are caught by the compiler

```cpp
// A minimal sensor device:
//   10 holding registers, 5 input registers, 8 coils, 4 discrete inputs
modbus::CModBusRegisterMap<10, 5, 8, 4> sensor_registers;

// A large PLC-style device:
//   500 holding, 200 input, 1000 coils, 500 discrete
modbus::CModBusRegisterMap<500, 200, 1000, 500> plc_registers;

// Default (100 of each):
modbus::CModBusRegisterMap<> default_registers;
```

### Custom Register Map

For advanced use cases (e.g., mapped I/O, virtual registers, or callback-based access), implement `IRegisterMap` directly:

```cpp
class MyCustomRegisters : public modbus::IRegisterMap
{
public:
    uint16_t read_holding_register(uint16_t address) const override
    {
        if (address == 0) return read_adc_channel(0);  // Live hardware read
        if (address == 1) return get_system_uptime();   // Computed value
        throw modbus::ModbusException(modbus::exception_code::ILLEGAL_DATA_ADDRESS,
                                      "Invalid address");
    }
    // ... implement all other virtual methods ...
};
```

---

## Platform Support

The library is designed to be portable across:

| Platform        | Transport  | Implementation               |
|-----------------|------------|------------------------------|
| **Windows**     | TCP        | Winsock2 (`ws2_32.lib`)      |
| **Windows**     | UART       | Win32 API (`CreateFile`, `ReadFile`, `WriteFile`) |
| **Linux/POSIX** | TCP        | BSD Sockets                  |
| **Linux/POSIX** | UART       | POSIX termios (`open`, `read`, `write`) |
| **RTOS / Bare Metal** | Any  | Implement `ITransport` with your HAL |

Platform-specific code is isolated behind `#ifdef _WIN32` preprocessor guards. The library core (`CModBusFrame`, `ModbusFunctionHandler`, `CModBusClient`, `CModBusServer`, `CModBusRegisterMap<>`) has **zero platform dependencies**.

### Porting to a New Platform

To port the library to a new platform (e.g., FreeRTOS on STM32):

1. Implement the `ITransport` interface using your platform's UART/Ethernet API
2. Include only the platform-independent headers
3. Link your transport implementation with the library core

```cpp
// Example: FreeRTOS UART transport
class FreeRtosUartTransport : public modbus::protocol::ITransport
{
public:
    std::vector<uint8_t> receive() override
    {
        // Use xQueueReceive or UART DMA buffer
    }
    void send(const std::vector<uint8_t>& data) override
    {
        // Use HAL_UART_Transmit or xQueueSend
    }
};
```

---

## Running the Demo

The demo demonstrates a client and server communicating over TCP on `localhost:1502`.

### Step 1: Build

```bash
make apps
```

### Step 2: Start the Server

```bash
./modbus_server.exe
```

Expected output:
```
========================================
   Modbus RTU Server Demo (over TCP)
========================================
[TCP Server] Listening on port 1502 – waiting for client...
```

### Step 3: Start the Client (in a separate terminal)

```bash
./modbus_client.exe
```

Expected output:
```
========================================
   Modbus RTU Client Demo (over TCP)
========================================
[TCP Client] Connected to 127.0.0.1:1502

--- Read Holding Registers (0-2) ---
  Values: 1000 2500 5000

--- Read Input Registers (0-1) ---
  Values: 3300 6500

--- Read Coils (0-3) ---
  Coils: ON OFF OFF OFF

--- Read Discrete Inputs (0-3) ---
  Inputs: ON OFF OFF OFF

--- Write Single Register [3] = 9999 ---
  Readback: 9999

--- Write Single Coil [1] = ON ---
  Coils: ON ON OFF OFF

--- Write Multiple Registers [10..12] = {100,200,300} ---
  Readback: 100 200 300

--- Write Multiple Coils [4..7] = {ON,OFF,ON,OFF} ---
  Coils: ON ON OFF OFF ON OFF ON OFF

--- Exception test: read out-of-range register ---
  Caught expected exception: Server exception: Illegal Data Address (code 0x2)

========================================
   All demos completed successfully!
========================================
```

### Using Virtual UART (Alternative to TCP)

**Windows** — Use [com0com](https://sourceforge.net/projects/com0com/) to create virtual COM port pairs:
```bash
# After installing com0com, it creates paired ports like COM3 ↔ COM4
# Server on COM3, Client on COM4
```

**Linux** — Use `socat` to create paired pseudo-terminals:
```bash
socat -d -d pty,raw,echo=0 pty,raw,echo=0
# Creates e.g. /dev/pts/3 ↔ /dev/pts/4
# Server on /dev/pts/3, Client on /dev/pts/4
```

---

## Testing

```bash
# Build and run unit tests
make tests

# Run individual tests
./test_crc.exe        # Verifies CRC-16 computation and validation
./test_frame.exe      # Verifies frame serialization / deserialization
./test_server.exe     # Starts a TCP server (for manual testing)
./test_client.exe     # Connects to a running server and reads registers
```

---

## Modbus RTU Frame Format

For reference, the Modbus RTU frame format used by this library:

```
+----------+---------------+-------------------+---------+
| Address  | Function Code | Data (0–252 B)    | CRC-16  |
| 1 byte   | 1 byte        | Variable length   | 2 bytes |
+----------+---------------+-------------------+---------+
   ↑             ↑                ↑                  ↑
  Slave ID    FC 0x01–0x10   Depends on FC      Little-endian
  (1–247)                    Big-endian values
```

- **Address**: Slave/unit ID. `0x00` = broadcast (no response expected).
- **Function Code**: Identifies the operation (see table above).
- **Data**: Request/response payload. All 16-bit values are big-endian.
- **CRC-16**: Computed with polynomial `0xA001`, appended in little-endian order.

---

## License

This project is developed as part of the IMT Embedded Linux coursework.
