#include "parsers.h"
#include <stdio.h>
#include <string.h>

enum err_code eth_parse_protocol_ip(uint8_t* buffer, uint32_t data_size) {
	if (!buffer || data_size < sizeof(struct ip))
		return ERR_BAD_ARG;

	struct ip* ip_data = (struct ip*)buffer;
	uint8_t version = (ip_data->ver_ihl) >> 4 & 0x0F;
	uint8_t ihl = (ip_data->ver_ihl) & 0x0F;

	printf("ver_ihl                 : %x\n", ip_data->ver_ihl);
	printf("Version                 : %x\n", version);
	printf("IHL                     : %x (%d bytes)\n", ihl, ihl * 4);
	printf("DSCP/ECN                : 0x%02X\n", ip_data->differentiated_services_code_point_ecn);
	printf("Total Length            : %x\n", ip_data->total_length);
	printf("Identification          : 0x%04X\n", ip_data->identification);
	printf("Flags (raw)             : 0x%04X\n", ip_data->flags_fragment_offset.val16);
	printf("  flag_0                : %d\n", ip_data->flags_fragment_offset.ip_flags.flag_00);
	printf("  DF (Don't Fragment)   : %d\n", ip_data->flags_fragment_offset.ip_flags.flag_DF);
	printf("  MF (More Fragments)   : %d\n", ip_data->flags_fragment_offset.ip_flags.flag_MF);
	printf("  Fragment Offset       : %d\n", ip_data->flags_fragment_offset.ip_flags.offset);
	printf("TTL                     : %d\n", ip_data->ttl);
	printf("Protocol                : %d\n", ip_data->protocol);
	printf("Checksum                : 0x%04X\n", ip_data->checksum);
	print_ip(&ip_data->ip_sender);
	print_ip(&ip_data->ip_target);

	return ERR_OK;
}

enum err_code eth_parse_protocol_arp(uint8_t* buffer, uint32_t data_size) {
	if (!buffer || data_size < sizeof(struct arp))
		return ERR_BAD_ARG;

	struct arp* arp_data = (struct arp*)buffer;

	printf("hardware_type           : %x\n", arp_data->hardware_type);
	printf("protocol_type           : %x\n", arp_data->protocol_type);
	printf("hardware_length         : %x\n", arp_data->hardware_length);
	printf("protocol_length         : %x\n", arp_data->protocol_length);
	printf("operation               : %x\n", arp_data->operation);
	print_mac(&arp_data->mac_sender);
	print_ip(&arp_data->ip_sender);
	print_mac(&arp_data->mac_target);
	print_ip(&arp_data->ip_target);

	return ERR_OK;
}

enum err_code eth_parse_packet(uint8_t* buffer, uint32_t data_size) 
{
	enum err_code res;

	if (!buffer || data_size < sizeof(struct ethernet_header))
		return ERR_BAD_ARG;

	eth_protocol_parser operation = NULL;
	struct ethernet_header* eth_header = (struct ethernet_header*)buffer;

	if (memcmp(eth_header->dest.mac_adr, mac_adr_broadcast.mac_adr, sizeof(struct mac_adr)) != 0 &&
		memcmp(eth_header->dest.mac_adr, mac_adr_target.mac_adr, sizeof(struct mac_adr)) != 0)
		return WRONG_MAC;

	switch (eth_header->eather_type) {
	case SWAP_WORD(ETH_ARP_PROT):
		operation = eth_parse_protocol_arp;
		printf("eather_type             : %x\n", eth_header->eather_type);
		break;
	case SWAP_WORD(ETH_IPV4_PROT):
		operation = eth_parse_protocol_ip;
		printf("eather_type             : %x\n", eth_header->eather_type);
		break;
	default:
		printf("eather_type             : %x (unsupported)\n", eth_header->eather_type);
		res = ERR_BAD_ARG;
		break;
	}
	if (operation)
		res = operation(&buffer[sizeof(struct ethernet_header)], data_size - sizeof(struct ethernet_header));

	return res;
}