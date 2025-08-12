#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <thread>
#include <mutex>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <cstring>
#include <cstdlib>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

using namespace std;

#define PORT 12345

// Global data structures to store user and group information
unordered_map<int, string> clients;                    // Maps client socket to username
unordered_map<string, string> users;                   // Maps username to password
unordered_map<string, unordered_set<string>> groups;   // Maps group name to a set of usernames
unordered_map<string, int> socket_no;                  // Maps username to client socket

mutex client_mutex;  // Mutex for thread synchronization

// Utility function to check if a string starts with a given prefix
bool starts_with(const string& str, const string& prefix) {
    return str.compare(0, prefix.length(), prefix) == 0;
}

// Function to send a message to all members of a group
void group_message(int client_socket, const string& group_name, const string& group_msg) {
    lock_guard<mutex> lock(client_mutex);
    
    if (groups.find(group_name) != groups.end()) {
        string message = "[Group " + group_name + "]: " + group_msg;
        for (const auto& username : groups[group_name]) {
            int socket_name = socket_no[username];
            if (socket_name != client_socket) {
                send(socket_name, message.c_str(), message.size(), 0);
            }
        }
    } else {
        string error_msg = "Error: group " + group_name + " does not exist.";
        send(client_socket, error_msg.c_str(), error_msg.size(), 0);
    }
}

// Function to add a user to a group
void join_group(int client_socket, const string& group_name) {
    lock_guard<mutex> lock(client_mutex);
    
    if (groups.find(group_name) != groups.end()) {
        groups[group_name].insert(clients[client_socket]);
        string msg = "You joined the group " + group_name + ".";
        send(client_socket, msg.c_str(), msg.size(), 0);
    } else {
        string error_msg = "Error: group " + group_name + " does not exist.";
        send(client_socket, error_msg.c_str(), error_msg.size(), 0);
    }
}

// Function to create a new group
void create_group(int client_socket, const string& group_name) {
    lock_guard<mutex> lock(client_mutex);
    
    groups[group_name].insert(clients[client_socket]);
    string response = "Group " + group_name + " created.";
    send(client_socket, response.c_str(), response.size(), 0);
}

// Function to remove a user from a group
void leave_group(int client_socket, const string& group_name) {
    lock_guard<mutex> lock(client_mutex);
    
    if (groups[group_name].find(clients[client_socket]) != groups[group_name].end()) {
        groups[group_name].erase(clients[client_socket]);
        string response = "You left the group " + group_name + ".";
        send(client_socket, response.c_str(), response.size(), 0);
        
        // Notify other group members
        for (const auto& member : groups[group_name]) {
            string notification = clients[client_socket] + " has left the group " + group_name + ".";
            send(socket_no[member], notification.c_str(), notification.size(), 0);
        }
    } else {
        string error_msg = "Error: You are not in the group.";
        send(client_socket, error_msg.c_str(), error_msg.size(), 0);
    }
}

// Function to send a broadcast message to all connected users
void broadcast_message(int client_socket, const string& msg, bool is_broadcast) {
    lock_guard<mutex> lock(client_mutex);
    
    string message = is_broadcast ? "[Broadcast from " + clients[client_socket] + "]: " + msg : msg;
    
    for (const auto& [socket, _] : clients) {
        if (socket != client_socket) {
            send(socket, message.c_str(), message.size(), 0);
        }
    }
}

// Function to send a private message to a specific user
void send_message(int client_socket, const string& recipient, const string& msg) {
    lock_guard<mutex> lock(client_mutex);
    
    if (socket_no.find(recipient) != socket_no.end()) {
        string message = "[" + clients[client_socket] + "]: " + msg;
        send(socket_no[recipient], message.c_str(), message.size(), 0);
    } else {
        string error_msg = "Error: User not active.";
        send(client_socket, error_msg.c_str(), error_msg.size(), 0);
    }
}

// Function to handle client interactions
void handle_client(int client_socket) {
    char buffer[1024] = {0};
    
    // Authenticate user
    send(client_socket, "Enter username: ", 16, 0);
    read(client_socket, buffer, 1024);
    string username(buffer);
    username.erase(username.find_last_not_of(" \n\r\t") + 1);
    
    send(client_socket, "Enter password: ", 16, 0);
    read(client_socket, buffer, 1024);
    string password(buffer);
    password.erase(password.find_last_not_of(" \n\r\t") + 1);
    
    if (users.find(username) == users.end() || users[username] != password) {
        string error_msg = "Authentication failed.";
        send(client_socket, error_msg.c_str(), error_msg.size(), 0);
        close(client_socket);
        return;
    }
    
    {
        lock_guard<mutex> lock(client_mutex);
        clients[client_socket] = username;
        socket_no[username] = client_socket;
    }

    send(client_socket, "Welcome to the chat server!", 28, 0);
    broadcast_message(client_socket, username + " has joined the chat.", false);
    
    // Message handling loop
    while (true) {
        memset(buffer, 0, 1024);
        int bytes_read = read(client_socket, buffer, 1024);
        if (bytes_read <= 0) {
            close(client_socket);
            lock_guard<mutex> lock(client_mutex);
            clients.erase(client_socket);
            socket_no.erase(username);
            return;
        }

        string message(buffer);
        
        if (starts_with(message, "/group_msg ")) {
            size_t space1 = message.find(' ');
            size_t space2 = message.find(' ', space1 + 1);
            if (space1 != string::npos && space2 != string::npos) {
                group_message(client_socket, message.substr(space1 + 1, space2 - space1 - 1), message.substr(space2 + 1));
            }
        } else if (starts_with(message, "/join_group ")) {
            join_group(client_socket, message.substr(12));
        } else if (starts_with(message, "/create_group ")) {
            create_group(client_socket, message.substr(14));
        } else if (starts_with(message, "/leave_group ")) {
            leave_group(client_socket, message.substr(13));
        } else if (starts_with(message, "/broadcast ")) {
            broadcast_message(client_socket, message.substr(11), true);
        } else if (starts_with(message, "/msg ")) {
            size_t space1 = message.find(' ');
            size_t space2 = message.find(' ', space1 + 1);
            if (space1 != string::npos && space2 != string::npos) {
                send_message(client_socket, message.substr(space1 + 1, space2 - space1 - 1), message.substr(space2 + 1));
            }
        }
    }
}

// Loads user credentials from a file
void load_users(const string &filename) {
    ifstream inputfile(filename);
    if (!inputfile) {
        cerr << "Failed to open users.txt" << endl;
        exit(EXIT_FAILURE);
    }
    string line;
    while (getline(inputfile, line)) {
        size_t pos = line.find(':');
        if (pos != string::npos) {
            string username = line.substr(0, pos);
            string password = line.substr(pos + 1);
            users[username] = password;
        }
    }
}

// Initializes the server and starts accepting connections
void start_server() {
    int server_fd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }
    
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }
    
    if (listen(server_fd, 3) < 0) {
        perror("Listen");
        exit(EXIT_FAILURE);
    }
    
    cout << "Server is listening on port " << PORT << endl;
    while (true) {
        int new_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen);
        if (new_socket >= 0) {
            thread(handle_client, new_socket).detach();
        }
    }
    close(server_fd);
}

int main() {
    load_users("users.txt");
    start_server();
    return 0;
}
