#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>
#include <openssl/sha.h>

void sha256_double(const unsigned char *data, size_t len, unsigned char *out);
void print_hex_reverse(const char *label, const unsigned char *data, size_t len);

#endif