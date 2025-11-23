#pragma once 
#include <string.h>

enum err_code {
	ERR_OK = 0,
	ERR_NULL_PTR,
	ERR_FAIL,
	ERR_BAD_ARG
};

enum mac_errors {
	BROADCAST_MAC,
	WRONG_MAC
};

static void copy_adr(uint8_t* adr_dest, const uint8_t* adr_sender, int count) {
	if (adr_dest && adr_sender)
		memcpy(adr_dest, adr_sender, count);
	else
		return;
}
