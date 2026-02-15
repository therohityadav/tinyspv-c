#include <stdio.h>
#include <string.h>
#include "../include/utils.h"

void sha256_double(const unsigned char *data, size_t len, unsigned char *out) {
    unsigned char hash1[SHA256_DIGEST_LENGTH];
    SHA256(data, len, hash1);
    SHA256(hash1, SHA256_DIGEST_LENGTH, out);
}

// Bitcoin displays hashes in Little Endian (Reverse order), so we print reversed
void print_hex_reverse(const char *label, const unsigned char *data, size_t len) {
    printf("%s: ", label);
    for(int i = (int)len - 1; i >= 0; i--) {
        printf("%02x", data[i]);
    }
    printf("\n");
}
