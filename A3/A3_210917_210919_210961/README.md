# CS425 Assignment 3: TCP Three-Way Handshake using Raw Sockets

## Team Members
- **Samyak Singhania (210917)**
- **Sanath Salampuria (210919)**
- **Sharvil Sachin Athaley (210961)**

## Objective
To implement the **client side** of the **TCP three-way handshake** using **raw sockets** in C++. The server-side code has been provided in the official [assignment repository](https://github.com/privacy-iitk/cs425-2025.git).

## Setup Instructions

1. **Compile Both Client and Server:**
   ```bash
   make all
   ```

2. **Run the Server (in a separate terminal):**
   ```bash
   sudo ./server
   ```

3. **Run the Client:**
   ```bash
   sudo ./client
   ```

> ⚠️ Note: **Root privileges** are required to run raw sockets. Use `sudo` when executing both server and client.

## Implemented Features

- Constructed a **TCP SYN packet** with the correct sequence number.
- **Parsed the SYN-ACK** packet from the server and validated sequence numbers.
- Sent the **final ACK** to complete the TCP handshake.
- Manually set key fields in the TCP/IP headers: **flags** and **sequence/ack numbers**.
- Initialised the **checksum** to 0 with the assumption that the kernel would set it as in the server    code.
- Used **raw sockets** for complete control over packet construction and transmission.
- Added a **timeout** for the recvfrom function so that the client program would give an error and     
  terminate in case the server is not running.

## Code Flow

1. **Construct SYN Packet:**
   - Builds a raw IP + TCP packet with SYN flag set.
   - Initializes a random initial sequence number.

2. **Send SYN Packet:**
   - Sends the constructed packet to the server using `sendto()`.

3. **Receive SYN-ACK Response:**
   - Listens for an incoming packet using `recvfrom()`.
   - Verifies that the packet is a TCP packet with both SYN and ACK flags.
   - Extracts server’s sequence number and verifies ACK number.

4. **Send Final ACK:**
   - Constructs a TCP packet with the ACK flag set and correct acknowledgment number.
   - Sends the ACK to complete the three-way handshake.

## TCP Handshake Sequence Numbers
As required by the assignment specification:
- Client → Server (SYN): SEQ=200
- Server → Client (SYN-ACK): SEQ=400, ACK=201
- Client → Server (ACK): SEQ=600, ACK=401

## Dependencies

- Linux system with raw socket support.
- `g++` compiler.
- Root privileges to use raw sockets.

## Contributions of Team Members
Each team member contributed equally (33.33%) to the project:

- **Samyak Singhania:** Packet construction logic, sequence number handling.
- **Sanath Salampuria:** Packet parsing and SYN-ACK verification.
- **Sharvil Sachin Athaley:** Packet checksum computation, code documentation, README.

## Testing

- Verified handshake by observing successful ACK receipt by the server.
- Confirmed correct sequence and acknowledgment numbers through packet capture.

## References

- Linux man pages: `raw`, `socket`, `sendto`, `recvfrom`
- Server code from the [official GitHub repository](https://github.com/privacy-iitk/cs425-2025)

## Academic Integrity Declaration
We, the undersigned, declare that we have completed this assignment **independently** and have not engaged in any form of plagiarism. All code and documentation are our own work, and external references have been appropriately cited.
