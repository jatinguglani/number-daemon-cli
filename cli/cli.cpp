#include <iostream>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <cstring>
#include <limits>

using namespace std;

#define SOCKET_PATH "/tmp/number_daemon.sock"

/******************** RAII Socket ********************/
class MySocket {
    int fd;
public:
    explicit MySocket(int fd = -1) : fd(fd) {}

    ~MySocket() { if (fd >= 0) close(fd); }
    
    int get() const { return fd; }
    bool valid() const { return fd >= 0; }
};

/******************** CLI ********************/
class CLI {
public:
    void run() {
        while (true) {
            showMenu();
            int choice;
            cin >> choice;

            if (cin.fail()) {
                resetInput();
                cout << "Invalid menu choice\n";
                continue;
            }

            string command;
            if (!buildCommand(choice, command)) continue;

            sendCommand(command);
        }
    }

private:
    void showMenu() {
        cout << "\nMenu:\n"
             << "1. Insert a number\n"
             << "2. Delete a number\n"
             << "3. Print all numbers\n"
             << "4. Delete all numbers\n"
             << "5. Exit\n"
             << "Enter choice: ";
    }

    bool buildCommand(int choice, string& cmd) {
        int num;
        switch (choice) {
            case 1:
                cout << "Enter number to insert: ";
                if (!readNumber(num)) return false;
                cmd = "INSERT " + to_string(num);
                return true;
            case 2:
                cout << "Enter number to delete: ";
                if (!readNumber(num)) return false;
                cmd = "DELETE " + to_string(num);
                return true;
            case 3:
                cmd = "PRINT";
                return true;
            case 4:
                cmd = "CLEAR";
                return true;
            case 5:
                cout << "Exiting CLI\n";
                exit(0);
            default:
                cout << "Invalid choice\n";
                return true;
        }
    }

    bool readNumber(int& num) {
        cin >> num;
        if (cin.fail() || num <= 0) {
            resetInput();
            cout << "Invalid number. Only positive integers allowed.\n";
            return false;
        }
        return true;
    }

    void resetInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void sendCommand(const string& cmd) {

        MySocket sock(socket(AF_UNIX, SOCK_STREAM, 0));
        if (!sock.valid()) {
            perror("socket");
            return;
        }

        sockaddr_un addr{};
        addr.sun_family = AF_UNIX;

        strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);
        
        if (connect(sock.get(), (sockaddr*)&addr, sizeof(addr)) < 0) {
            perror("connect");
            return;
        }

        ssize_t written = write(sock.get(), cmd.c_str(), cmd.size());
        if (written < 0) {
            perror("write");
            return;
        }
        else if (written != (ssize_t)cmd.size()) {
            cerr << "Partial write occurred\n";
            return;
        }

        char response[512]{};
        ssize_t bytesRead = read(sock.get(), response, sizeof(response) - 1);
        if (bytesRead < 0) {
            perror("read");
            return;
        }

        cout << "Daemon response:\n" << response;
    }
};

int main() {
    CLI cli;
    cli.run();
    return 0;
}
