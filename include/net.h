#ifndef NET_H
#define NET_H
#include <stddef.h>
#include "protocol.h"

int connect_to_node(const char *ip, int port);
void send_msg(int sock, const char *cmd, const unsigned char *payload, size_t len);
int recv_msg(int sock, struct msg_header *hdr, unsigned char *payload);

#endif