CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

# ── Platform detection ──────────────────────────────────────────
ifeq ($(OS),Windows_NT)
    LIBS     = -lws2_32
    CXXFLAGS += -Wl,--subsystem,console
    RM       = del /Q
    EXT      = .exe
else
    LIBS     =
    RM       = rm -f
    EXT      =
endif

# ── Common library sources ─────────────────────────────────────
LIB_SRC = \
    src/protocol/crc.cpp \
    src/protocol/frame.cpp \
    src/protocol/functions.cpp \
    src/transport/tcp_transport.cpp \
    src/transport/uart_transport.cpp \
    src/client/modbus_client.cpp \
    src/server/modbus_server.cpp

# ── Targets ────────────────────────────────────────────────────
SERVER_APP  = modbus_server$(EXT)
CLIENT_APP  = modbus_client$(EXT)
TEST_CRC    = test_crc$(EXT)
TEST_FRAME  = test_frame$(EXT)
TEST_SERVER = test_server$(EXT)
TEST_CLIENT = test_client$(EXT)

all: apps tests

apps: $(SERVER_APP) $(CLIENT_APP)

tests: $(TEST_CRC) $(TEST_FRAME) $(TEST_SERVER) $(TEST_CLIENT)

# ── Demo applications ──────────────────────────────────────────
$(SERVER_APP): apps/modbus_server_app.cpp $(LIB_SRC)
	$(CXX) $(CXXFLAGS) $^ $(LIBS) -o $@

$(CLIENT_APP): apps/modbus_client_app.cpp $(LIB_SRC)
	$(CXX) $(CXXFLAGS) $^ $(LIBS) -o $@

# ── Unit tests ─────────────────────────────────────────────────
$(TEST_CRC): tests/test_crc.cpp src/protocol/crc.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

$(TEST_FRAME): tests/test_frame.cpp src/protocol/crc.cpp src/protocol/frame.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

$(TEST_SERVER): tests/test_server.cpp $(LIB_SRC)
	$(CXX) $(CXXFLAGS) $^ $(LIBS) -o $@

$(TEST_CLIENT): tests/test_client.cpp $(LIB_SRC)
	$(CXX) $(CXXFLAGS) $^ $(LIBS) -o $@

clean:
	$(RM) $(SERVER_APP) $(CLIENT_APP) $(TEST_CRC) $(TEST_FRAME) $(TEST_SERVER) $(TEST_CLIENT)

.PHONY: all apps tests clean