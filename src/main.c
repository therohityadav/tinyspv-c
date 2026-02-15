#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "../include/net.h"
#include "../include/protocol.h"
#include "../include/utils.h"

// Hardcoded IP of a stable node (Update from Bitnodes.io if needed)
#define NODE_IP "185.165.241.13"
#define NODE_PORT 8333

// External reference to genesis
extern const unsigned char GENESIS_HASH[];

int main() {
    printf("--- TinySPV-C: Bitcoin Headers Syncer ---\n");

    // 1. Connect
    printf("[*] Connecting to %s...\n", NODE_IP);
    int sock = connect_to_node(NODE_IP, NODE_PORT);
    if (sock < 0) return 1;
    printf("[+] Connected.\n");

    // 2. Handshake (Send Version)
    unsigned char buf[1024];
    size_t len;
    build_version_msg(buf, &len);
    send_msg(sock, MSG_VERSION, buf, len);
    printf("[>] Sent 'version'\n");

    // 3. Event Loop
    struct msg_header hdr;
    unsigned char payload[1024 * 1024]; // 1MB buffer
    unsigned char last_hash[32];
    
    // Start syncing from Genesis
    memcpy(last_hash, GENESIS_HASH, 32);
    int handshake_complete = 0;

   while (1) {
        if (recv_msg(sock, &hdr, payload) < 0) break;

        printf("[<] Received '%s' (%u bytes)\n", hdr.command, hdr.length);

        if (strcmp(hdr.command, MSG_VERSION) == 0) {
            send_msg(sock, MSG_VERACK, NULL, 0);
            printf("[>] Sent 'verack'\n");
        } 
        else if (strcmp(hdr.command, MSG_VERACK) == 0) {
            handshake_complete = 1;
            printf("[*] Handshake Complete. Requesting headers...\n");
            // Request headers starting from Genesis
            build_getheaders_msg(buf, &len, last_hash);
            send_msg(sock, MSG_GETHEADERS, buf, len);
        }
        else if (strcmp(hdr.command, "ping") == 0) {
            // [NEW] CRITICAL FIX: Reply to Ping with Pong
            // We must echo back the exact same payload (nonce) the node sent us.
            send_msg(sock, "pong", payload, hdr.length);
            printf("[>] Sent 'pong' (Keep-Alive)\n");
        }
        else if (strcmp(hdr.command, MSG_HEADERS) == 0) {
            int count = parse_headers_msg(payload, hdr.length, last_hash);
            if (count > 0) {
                printf("[+] Synced %d headers. Tip: ", count);
                print_hex_reverse("", last_hash, 32);

                // Ask for MORE!
                build_getheaders_msg(buf, &len, last_hash);
                send_msg(sock, MSG_GETHEADERS, buf, len);
            } else {
                printf("[*] Sync complete.\n");
                break;
            }
        }
    }

    close(sock);
    return 0;
}