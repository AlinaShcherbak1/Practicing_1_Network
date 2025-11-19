#ifndef UTIL_H
#define UTIL_H

#pragma once 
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

/*
union pack_struct
	{
		struct {
			uint32_t flag_0 :1;
			uint32_t flag_1 :1;
			uint32_t flag_2 :1;
			uint32_t flag_3 :1;
		} bit_flag;

		uint32_t val_32; //14
	} flags;

	flags.bit_flag.flag_0 = 0;
	flags.bit_flag.flag_1 = 1;
	flags.bit_flag.flag_2 = 1;
	flags.bit_flag.flag_3 = 0;

printf(" flags.bit_flag.flag_0 = %d \n", flags.bit_flag.flag_0);
printf(" flags.bit_flag.flag_1 = %d \n", flags.bit_flag.flag_1);
printf(" flags.bit_flag.flag_2 = %d \n", flags.bit_flag.flag_2);
printf(" flags.bit_flag.flag_3 = %d \n", flags.bit_flag.flag_3);

printf(" flags.val_32 = %x \n", flags.val_32);

*/

static void copy_adr(uint8_t* adr_dest, const uint8_t* adr_sender, int count) {
	if (adr_dest && adr_sender)
		memcpy(adr_dest, adr_sender, count);
	else
		return;
}


#endif //UTIL_H
