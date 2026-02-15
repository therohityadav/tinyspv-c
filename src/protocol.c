#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <arpa/inet.h>
#include "../include/protocol.h"
#include "../include/utils.h"

// Hardcoded Genesis Hash (Little Endian for internal storage)
const unsigned char GENESIS_HASH[] = {
    0x6f, 0xe2, 0x8c, 0x0a, 0xb6, 0xf1, 0xb3, 0x72,
    0xc1, 0xa6, 0xa2, 0x46, 0xae, 0x63, 0xf7, 0x4f,
    0x93, 0x1e, 0x83, 0x65, 0xe1, 0x5a, 0x08, 0x9c,
    0x68, 0xd6, 0x19, 0x00, 0x00, 0x00, 0x00, 0x00
};

void build_version_msg(unsigned char *buf, size_t *len) {
    // Simplified version payload construction
    unsigned char *ptr = buf;
    *(uint32_t *)ptr = 70015; ptr += 4; // Version
    *(uint64_t *)ptr = 1; ptr += 8;     // Services
    *(int64_t *)ptr = time(NULL); ptr += 8; // Timestamp
    memset(ptr, 0, 26); ptr += 26; // Addr Recv (dummy)
    memset(ptr, 0, 26); ptr += 26; // Addr From (dummy)
    *(uint64_t *)ptr = 0x12345678; ptr += 8; // Nonce
    *(uint8_t *)ptr = 0; ptr += 1; // User Agent length 0
    *(uint32_t *)ptr = 0; ptr += 4; // Height
    *len = ptr - buf;
}

void build_getheaders_msg(unsigned char *buf, size_t *len, const unsigned char *start_hash) {
    unsigned char *ptr = buf;
    *(uint32_t *)ptr = 70015; ptr += 4; // Version
    *(uint8_t *)ptr = 1; ptr += 1;      // Hash Count (VarInt = 1)
    memcpy(ptr, start_hash, 32); ptr += 32; // Start Hash
    memset(ptr, 0, 32); ptr += 32;      // Stop Hash (0 = give me max)
    *len = ptr - buf;
}

int parse_headers_msg(const unsigned char *payload, size_t len, unsigned char *last_hash) {
    // Payload: count (VarInt) + header1 + header2 ...
    // Note: This is a simplified parser assuming count < 0xFD
    uint8_t count = payload[0];
    printf("[Protocol] Received batch of %d headers\n", count);

    const unsigned char *ptr = payload + 1; // Skip count
    
    // Safety check
    if (len < 1 + (count * 81)) return 0; // 80 byte header + 1 byte txn_count (always 0 in headers msg)

    for (int i = 0; i < count; i++) {
        struct block_header *hdr = (struct block_header *)ptr;
        
        // --- VALIDATION LOGIC ---
        // 1. Calculate Hash of this header
        unsigned char current_hash[32];
        sha256_double(ptr, 80, current_hash);

        // 2. Check Previous Block (Chaining)
        // In a real full node, we look up hdr->prev_block in a database.
        // Here, we trust the flow for the first batch, but we *could* verify i against i-1.
        
        // 3. Update Last Hash
        memcpy(last_hash, current_hash, 32);

        // Move pointer: 80 bytes header + 1 dummy byte (txn count 0x00)
        ptr += 81; 
    }
    return count;
}