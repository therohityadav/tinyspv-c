#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include "../include/net.h"
#include "../include/utils.h"

int connect_to_node(const char *ip, int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &serv_addr.sin_addr);
    
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection Failed");
        return -1;
    }
    return sock;
}

void send_msg(int sock, const char *cmd, const unsigned char *payload, size_t len) {
    struct msg_header hdr;
    hdr.magic = MAINNET_MAGIC;
    memset(hdr.command, 0, 12);
    strncpy(hdr.command, cmd, 12);
    hdr.length = len;
    
    unsigned char hash[32];
    sha256_double(payload, len, hash);
    memcpy(&hdr.checksum, hash, 4);

    send(sock, &hdr, sizeof(hdr), 0);
    if (len > 0) send(sock, payload, len, 0);
}

int recv_msg(int sock, struct msg_header *hdr, unsigned char *payload) {
    // 1. Read Header
    int n = recv(sock, hdr, sizeof(struct msg_header), MSG_WAITALL);
    if (n <= 0) return -1;

    // 2. Read Payload
    if (hdr->length > 0) {
        // Safety: ensure payload buffer is big enough in main
        recv(sock, payload, hdr->length, MSG_WAITALL);
    }
    return 0;
}