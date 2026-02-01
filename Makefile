CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

BUILD_DIR = build
DAEMON = $(BUILD_DIR)/number_daemon
CLI = $(BUILD_DIR)/number_cli

all: $(DAEMON) $(CLI)

$(DAEMON): daemon/daemon.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

$(CLI): cli/cli.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f $(DAEMON) $(CLI)
