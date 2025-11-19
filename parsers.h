#pragma once

#include "protocols.h"
#include "util.h"

typedef enum err_code(*eth_protocol_parser)(uint8_t*, uint32_t);

enum err_code eth_parse_protocol_ip(uint8_t* buffer, uint32_t data_size);

enum err_code eth_parse_protocol_arp(uint8_t* buffer, uint32_t data_size);

enum err_code eth_parse_packet(uint8_t* buffer, uint32_t data_size);


