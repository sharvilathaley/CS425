#include <iostream>
#include <cstring>
#include <cstdlib>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <chrono>
#include <thread>

// Server port to connect to (same as defined in server.cpp)
#define SERVER_PORT 12345
// Source port for client packets
#define CLIENT_PORT 54321


// Print TCP flags for debugging
void print_tcp_flags(struct tcphdr *tcp) {
    std::cout << "[+] TCP Flags:"
              << " SYN: " << (tcp->syn ? 1 : 0)
              << " ACK: " << (tcp->ack ? 1 : 0)
              << " FIN: " << (tcp->fin ? 1 : 0)
              << " RST: " << (tcp->rst ? 1 : 0)
              << " PSH: " << (tcp->psh ? 1 : 0)
              << " SEQ: " << ntohl(tcp->seq) << std::endl;
}

int main() {
    // Create a raw socket
    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set socket option to include IP header
    int one = 1;
    if (setsockopt(sock, IPPROTO_IP, IP_HDRINCL, &one, sizeof(one)) < 0) {
        perror("setsockopt() failed");
        exit(EXIT_FAILURE);
    }

    struct timeval timeout; // Set timeout for receiving packets
    timeout.tv_sec = 10;    // Timeout in seconds
    timeout.tv_usec = 0;   // No microseconds
    if (setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout)) < 0) {
        perror("setsockopt for SO_RCVTIMEO failed");
        exit(EXIT_FAILURE);
    }

    // Server address configuration
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");  // Server IP

    // Allocate memory for packet
    char packet[sizeof(struct iphdr) + sizeof(struct tcphdr)];
    memset(packet, 0, sizeof(packet));

    // Set up IP header
    struct iphdr *ip = (struct iphdr *)packet;
    ip->ihl = 5;
    ip->version = 4;
    ip->tos = 0;
    ip->tot_len = htons(sizeof(struct iphdr) + sizeof(struct tcphdr));
    ip->id = htons(12345);  // ID for the packet
    ip->frag_off = 0;
    ip->ttl = 64;  // Time to live
    ip->protocol = IPPROTO_TCP;
    ip->check = 0;  // Set to 0 before calculating checksum
    ip->saddr = inet_addr("127.0.0.1");  // Source IP (client)
    ip->daddr = server_addr.sin_addr.s_addr;  // Destination IP (server)

    // Set up TCP header
    struct tcphdr *tcp = (struct tcphdr *)(packet + sizeof(struct iphdr));
    tcp->source = htons(CLIENT_PORT);  // Source port
    tcp->dest = htons(SERVER_PORT);    // Destination port
    tcp->seq = htonl(200);             // Initial sequence number as expected by server
    tcp->ack_seq = 0;                  // No ACK in first packet
    tcp->doff = 5;                     // Data offset (5 * 32-bit words = 20 bytes)
    tcp->fin = 0;
    tcp->syn = 1;                      // SYN flag set
    tcp->ack = 0;                      // ACK flag not set
    tcp->window = htons(8192);         // Window size
    tcp->check = 0;                    // Set to 0 before calculating checksum

    
    // STEP 1: Send SYN packet
    std::cout << "[+] Sending SYN packet with SEQ: 200" << std::endl;
    if (sendto(sock, packet, sizeof(packet), 0, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("SYN packet send failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // STEP 2: Receive SYN-ACK from server
    std::cout << "[+] Waiting for SYN-ACK response..." << std::endl;
    char buffer[65536];
    struct sockaddr_in source_addr;
    socklen_t addr_len = sizeof(source_addr);
    bool syn_ack_received = false;

    // Set timeout for receiving (10 seconds)
    auto start_time = std::chrono::steady_clock::now();
    while (!syn_ack_received && 
           std::chrono::duration_cast<std::chrono::seconds>(
               std::chrono::steady_clock::now() - start_time).count() < 5) {
        
        int data_size = recvfrom(sock, buffer, sizeof(buffer), 0, (struct sockaddr *)&source_addr, &addr_len);
        if (data_size < 0) {
            perror("Packet reception failed");
            continue;  // Skip errors
        }

        struct iphdr *ip_reply = (struct iphdr *)buffer;
        struct tcphdr *tcp_reply = (struct tcphdr *)(buffer + (ip_reply->ihl * 4));

        // Filter packets: check if it's from our server and for our client port
        if (ntohs(tcp_reply->dest) != CLIENT_PORT || ntohs(tcp_reply->source) != SERVER_PORT) {
            continue;
        }

        print_tcp_flags(tcp_reply);

        // Check if it's a SYN-ACK packet with sequence number 400
        if (tcp_reply->syn == 1 && tcp_reply->ack == 1 && ntohl(tcp_reply->seq) == 400) {
            std::cout << "[+] Received SYN-ACK from server" << std::endl;
            std::cout << "[+] Server SEQ: " << ntohl(tcp_reply->seq) << ", ACK: " << ntohl(tcp_reply->ack_seq) << std::endl;
            syn_ack_received = true;

            // STEP 3: Send ACK to complete handshake
            memset(packet, 0, sizeof(packet));
            
            // Set up IP header again
            ip = (struct iphdr *)packet;
            ip->ihl = 5;
            ip->version = 4;
            ip->tos = 0;
            ip->tot_len = htons(sizeof(struct iphdr) + sizeof(struct tcphdr));
            ip->id = htons(12346);  // Different ID
            ip->frag_off = 0;
            ip->ttl = 64;
            ip->protocol = IPPROTO_TCP;
            ip->check = 0;
            ip->saddr = inet_addr("127.0.0.1");  // Source IP
            ip->daddr = server_addr.sin_addr.s_addr;  // Destination IP

            // Set up TCP header for ACK packet
            tcp = (struct tcphdr *)(packet + sizeof(struct iphdr));
            tcp->source = htons(CLIENT_PORT);
            tcp->dest = htons(SERVER_PORT);
            tcp->seq = htonl(600);                    // Sequence number 600 as expected by server
            tcp->ack_seq = htonl(ntohl(tcp_reply->seq) + 1);  // ACK is received sequence + 1
            tcp->doff = 5;
            tcp->fin = 0;
            tcp->syn = 0;
            tcp->ack = 1;                             // Set ACK flag
            tcp->window = htons(8192);
            tcp->check = 0;

            
            std::cout << "[+] Sending ACK packet with SEQ: 600, ACK: " << ntohl(tcp->ack_seq) << std::endl;
            if (sendto(sock, packet, sizeof(packet), 0, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
                perror("ACK packet send failed");
            } else {
                std::cout << "[+] TCP handshake completed successfully!" << std::endl;
            }
            break;
        }
    }

    if (!syn_ack_received) {
        std::cout << "[-] Timeout waiting for SYN-ACK response" << std::endl;
    }

    // Close socket
    close(sock);
    return 0;
}