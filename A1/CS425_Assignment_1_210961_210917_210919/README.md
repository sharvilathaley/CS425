# **CS425 Programming Assignment 1**  
## **Group Members**  
- **Sharvil Sachin Athaley** (210961)  
- **Samyak Singhania** (210917)  
- **Sanath Salampuria** (210919)  

---

## **Instructions to run server**  
1) The `users.txt` file must be present in the same folder as the server file, as the server file reads the usernames from `users.txt`.  
2) Write the command `make` on your terminal. This will compile the files.  
3) Use `./client_grp` to run the client and `./server_grp` to run the server.

---

## **Assignment Features**  

### ✅ **Implemented Features**  
Our server implementation fulfills all the requirements outlined in the assignment:  
1. Supports **multiple concurrent clients** via **TCP connections**.  
2. Authenticates users via a **username-password** combination stored in `users.txt`.  
3. Provides **private messaging** (`/msg`), **broadcast messaging** (`/broadcast`), and **group messaging** (`/group_msg`).  
4. Implements **group functionalities**:  
   - Create a group (`/create_group`)  
   - Join a group (`/join_group`)  
   - Leave a group (`/leave_group`)  
   - Send messages to a group (`/group_msg`)  
5. **Additional Enhancements:**  
   - Clients **receive a notification** when a new user joins.  
   - Group members are **notified when a member joins or leaves**.  
   - Group memberships **persist** across disconnections and reconnections.  

### ❌ **Not Implemented Features**  
- No **offline message storage** (messages cannot be received if a user is disconnected).  
- No **message history retrieval** (clients cannot access past messages after joining).  

---

## **Design Decisions**  

### **1. Multi-threading vs. Multi-processing**  
We opted for a **multi-threaded** approach where each client connection is handled by a **separate thread**.  
- **Reason:**  
  - Threads are lightweight compared to processes.  
  - Thread creation is faster and consumes fewer resources.  
  - Shared data structures (like user credentials and active connections) can be accessed efficiently with **mutex locks**.  

### **2. Synchronization Mechanism**  
- We used a **mutex (`client_mutex`)** to ensure safe access to shared data structures (e.g., `clients`, `socket_no`, `groups`).  
- **Why?**  
  - Avoid race conditions when multiple clients modify these data structures simultaneously.  

### **3. Persistent Group Memberships**  
- A user remains a member of a group even after disconnecting and reconnecting.  
- **Reason:**  
  - Avoids users needing to rejoin groups after disconnection.  
  - Improves user experience by maintaining chat continuity.  

---

## **Implementation**  

### **High-Level Overview of Important Functions**  
| Function Name | Description |
|--------------|------------|
| `handle_client()` | Authenticates a client and manages their commands. |
| `send_message()` | Handles private messaging between users. |
| `broadcast_message()` | Sends a message to all active users. |
| `group_message()` | Sends a message to all group members. |
| `create_group()` | Creates a new group and adds the creator. |
| `join_group()` | Adds a user to an existing group. |
| `leave_group()` | Removes a user from a group. |
| `load_users()` | Loads usernames and passwords from `users.txt`. |
| `start_server()` | Initializes the server, listens for incoming connections, and spawns threads for new clients. |

---

## **Code Flow**  
1. **Server Initialization (`main()`)**  
   - Reads `users.txt` to store usernames and passwords.  
   - Starts the **TCP server** to listen for incoming connections.  
   
2. **Client Connection Handling (`handle_client()`)**  
   - Asks for a username and password.  
   - Authenticates the user.  
   - Adds the client to the active user list.  
   - Continuously listens for client commands and processes them.  

3. **Command Processing**  
   - If the message starts with a **command keyword** (e.g., `/msg`, `/group_msg`, `/broadcast`), the respective function is called.  
   - If the client disconnects, they are removed from active users.  

📌 **See the provided `Code_flow.jpg` for a diagrammatic representation of the code flow.**  

---

## **Testing**  

### **1. Correctness Testing**  
We tested the correctness of commands by connecting multiple clients and verifying:  
- Private messages were correctly sent and received.  
- Group messages were properly delivered to all members.  
- Broadcast messages were received by all active users.  
- Users could correctly create, join, and leave groups.  

### **2. Stress Testing**  
- Simulated **20 simultaneous clients** sending multiple messages rapidly.  
- Verified that the **server remained stable** without crashing or losing messages.  
- Checked if the **mutex correctly handled simultaneous access** to shared resources.  

### **3. Edge Case Testing**  
- Tried joining non-existent groups.  
- Sent messages to offline users.  
- Checked authentication with **incorrect credentials**.  

---

## **Restrictions & Limitations**  

| Limitation | Explanation |
|------------|------------|
| **Max clients** | Not explicitly limited, but depends on system resources. |
| **Max groups** | Not explicitly limited, but constrained by memory usage. |
| **Max group members** | No strict limit, but performance degrades with many users. |
| **Message size** | Limited to **1024 bytes** (buffer size). |
| **No offline messages** | Users do not receive messages sent while they were disconnected. |

---

## **Challenges & Solutions**  

### **1. Managing Concurrent Access to Shared Data**  
- **Issue:** Multiple threads accessing and modifying `clients`, `groups`, and `socket_no` simultaneously.  
- **Solution:** Used **mutex locks** to synchronize access.  

### **2. Client Disconnection Handling**  
- **Issue:** A client disconnecting abruptly could leave stale data in `clients` and `socket_no`.  
- **Solution:** Implemented **cleanup logic** to remove them from active lists upon disconnection.  

### **3. Message Delivery Issues**  
- **Issue:** Some messages were lost when sent to inactive users.  
- **Solution:** Implemented **error messages** informing users if a recipient is offline.  

---

## **Contribution of Group Members**  

| Member | Contribution | Percentage |
|--------|-------------|------------|
| **Sharvil Sachin Athaley** | README preparation, stress testing, debugging. | **33.33%** |
| **Samyak Singhania** | Implementing additional features, stress testing. | **33.33%** |
| **Sanath Salampuria** | Writing the initial code, implementing core logic. | **33.33%** |

---

## **Sources Referred**  
- **Books:** "Computer Networking: A Top-Down Approach" - Kurose & Ross  
- **Websites:**  
  - C++ multithreading documentation from [cppreference.com](https://en.cppreference.com)  

---

## **Declaration**  
We hereby declare that we did not indulge in **plagiarism** and all the code written is **original work** done by the group members. Any external references used have been mentioned in the "Sources Referred" section.  

---

## **Feedback**  

### **What We Liked:**  
✅ The assignment helped us **understand multithreading** and **socket programming** deeply.  
✅ Hands-on testing with multiple clients made debugging **more interactive and engaging**.  

### **Suggestions for Improvement:**  
❗ A **detailed specification of expected behavior** for some commands (e.g., should group memberships persist?) would have been helpful.  
❗ Could introduce **extra credit challenges** like offline messaging storage or encrypted communication.  
