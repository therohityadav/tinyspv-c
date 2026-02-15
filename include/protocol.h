#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdint.h>

#define MAINNET_MAGIC 0xD9B4BEF9
#define MSG_VERSION "version"
#define MSG_VERACK "verack"
#define MSG_GETHEADERS "getheaders"
#define MSG_HEADERS "headers"

// P2P Message Header (24 bytes)
struct __attribute__((packed)) msg_header {
    uint32_t magic;
    char command[12];
    uint32_t length;
    uint32_t checksum;
};

// Block Header (80 bytes)
struct __attribute__((packed)) block_header {
    int32_t version;
    unsigned char prev_block[32];
    unsigned char merkle_root[32];
    uint32_t timestamp;
    uint32_t bits;
    uint32_t nonce;
};

// Functions to build payloads
void build_version_msg(unsigned char *buf, size_t *len);
void build_getheaders_msg(unsigned char *buf, size_t *len, const unsigned char *start_hash);
int parse_headers_msg(const unsigned char *payload, size_t len, unsigned char *last_hash);

#endif