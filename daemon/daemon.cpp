#include <iostream>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <cstring>
#include <sstream>
#include <map>
#include <ctime>
#include <string>

using namespace std;

#define SOCKET_PATH "/tmp/number_daemon.sock"

/******************** Socket ********************/
class MySocket {
    int fd;
public:
    
    explicit MySocket(int fd = -1) : fd(fd) {}

    ~MySocket() { if (fd >= 0) close(fd); }
    
    int get() const { return fd; }
    bool valid() const { return fd >= 0; }
};

/******************** Number Store ********************/
class NumberStore {
    map<int, time_t> data;

public:
    string insert(int num) {
        if (num <= 0) return "ERROR INSERT requires a positive integer\n";
        if (data.count(num)) return "ERROR Number already exists\n";

        time_t now = time(nullptr);
        data[num] = now;
        cout << "Inserted: " << num << " at " << now << "\n";
        return "OK Inserted " + to_string(num) + "\n";
    }

    string remove(int num) {
        auto it = data.find(num);
        if (it == data.end()) return "ERROR Number not found\n";

        cout << "Deleted: " << it->first << " (inserted at " << it->second << ")\n";
        
        data.erase(it);
        return "OK Deleted " + to_string(num) + "\n";
    }

    string clear() {
        data.clear();
        cout << "All entries cleared\n";
        return "OK All entries cleared\n";
    }

    string printAll() const {
        if (data.empty()) return "No entries found\n";

        string result;
        for (const auto& e : data) {
            result += "Entry: " + to_string(e.first) +
                      " Timestamp: " + to_string(e.second) + "\n";
        }
        return result;
    }
};

/******************** Daemon Server ********************/
class DaemonServer {
    NumberStore store;

public:
    void run() {
        MySocket server(socket(AF_UNIX, SOCK_STREAM, 0));
        if (!server.valid()) {
            perror("socket");
            return;
        }

        unlink(SOCKET_PATH);

        sockaddr_un addr{};
        addr.sun_family = AF_UNIX;
        strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);
        addr.sun_path[sizeof(addr.sun_path) - 1] = '\0';

        if (bind(server.get(), (sockaddr*)&addr, sizeof(addr)) < 0) {
            perror("bind");
            return;
        }

        if (listen(server.get(), 5) < 0) {
            perror("listen");
            return;
        }

        cout << "Daemon started. Waiting for clients...\n";

        while (true) {
            MySocket client(accept(server.get(), nullptr, nullptr));
            if (!client.valid()) continue;

            char buffer[256]{};
            if (read(client.get(), buffer, sizeof(buffer) - 1) <= 0) continue;

            istringstream iss(buffer);
            string cmd;
            iss >> cmd;

            string response;
            int num;

            if (cmd == "INSERT" && iss >> num) response = store.insert(num);
            else if (cmd == "DELETE" && iss >> num) response = store.remove(num);
            else if (cmd == "CLEAR") response = store.clear();
            else if (cmd == "PRINT") response = store.printAll();
            else response = "ERROR Unknown command\n";

            write(client.get(), response.c_str(), response.size());
        }
    }
};

int main() {
    DaemonServer server;
    server.run();
    return 0;
}
