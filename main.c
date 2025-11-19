#include <stdlib.h>
#include <string.h>
#include "mem_dump.h"
#include "protocols.h"


int check() {
	unsigned int x_set = 39;					//0010 0111 = 39 
	unsigned int val_set = SET_BIT(x_set, 4);	//0011 0111 = 55
	printf("SET_BIT result = %d\n", val_set);

	unsigned int x_clear = 39;						 //0010 0111 = 39 
	unsigned int val_clear = CLEAR_BIT(x_clear, 1);  //0010 0101 = 37 
	printf("CLEAR_BIT result = %d\n\n", x_clear);

	uint16_t val16 = 0x1234;
	uint16_t swapped16 = SWAP_WORD(val16);
	printf("SWAP_WORD: 0x%04X -> 0x%04X\n", val16, swapped16);

	uint32_t val32 = 0x12345678;
	uint32_t swapped32 = SWAP_DWORD(val32);
	printf("SWAP_DWORD: 0x%08X -> 0x%08X\n", val32, swapped32);

	return 0;
}

uint8_t tx_buf[42];


int main()
{

	struct ethernet_header* p_eth_header = make_ethernet_header(tx_buf); // eather_type = ETH_ARP_PROT
	struct arp* p_arp = make_arp(tx_buf);
	//struct ip* p_ip = make_ip(tx_buf);
	eth_parse_packet(tx_buf, sizeof(tx_buf));

}
