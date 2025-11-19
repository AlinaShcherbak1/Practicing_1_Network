#include "parsers.h"


enum err_code eth_parse_protocol_ip(uint8_t* buffer, uint32_t data_size) {
	if (!buffer || data_size < sizeof(struct ip))
		return ERR_BAD_ARG;

	struct ip* ip_data = (struct ip*)buffer;
	uint8_t version = (*buffer) >> 4 & 0x0F;
	uint8_t ihl = (*buffer) & 0x0F;
	union flags {
		struct {
			uint16_t offset : 13;
			uint16_t flag_00 : 1;
			uint16_t flag_DF : 1;
			uint16_t flag_MF : 1;
		} ip_flags;

		uint16_t val16;
	}flags;
	flags.val16 = ip_data->flags_fragment_offset;

	printf("ver_ihl                 : %x\n", ip_data->ver_ihl);
	printf("Version                 : %x\n", version);
	printf("IHL                     : %x (%d bytes)\n", ihl, ihl * 4);
	printf("DSCP/ECN                : 0x%02X\n", ip_data->differentiated_services_code_point_ecn);
	printf("Total Length            : %x\n", ip_data->total_length);
	printf("Identification          : 0x%04X\n", ip_data->identification);
	printf("Flags (raw)             : 0x%04X\n", ip_data->flags_fragment_offset);
	printf("  flag_0                : %d\n", flags.ip_flags.flag_00);
	printf("  DF (Don't Fragment)   : %d\n", flags.ip_flags.flag_DF);
	printf("  MF (More Fragments)   : %d\n", flags.ip_flags.flag_MF);
	printf("  Fragment Offset       : %d\n", flags.ip_flags.offset);
	printf("TTL                     : %d\n", ip_data->ttl);
	printf("Protocol                : %d\n", ip_data->protocol);
	printf("Checksum                : 0x%04X\n", ip_data->checksum);
	print_ip(&ip_data->ip_sender);
	print_ip(&ip_data->ip_target);

	//ip_data->identification = *(uint16_t*)(buffer + 4);
	//ip_data->flags_fragment_offset = *(uint16_t*)(buffer + 6);
	//ip_data->total_length = *(uint16_t*)(buffer + 2);
	//ip_data->identification = *(uint16_t*)(buffer + 4);
	//ip_data->flags_fragment_offset= *(uint16_t*)(buffer + 6);
	/////
	//union flags {
	//	struct {
	//		uint8_t flag_00 : 1;
	//		uint8_t flag_DF : 1;
	//		uint8_t flag_MF : 1;
	//	} ip_flags;
	//	uint8_t val8;
	//} flags;
	//flags.ip_flags.flag_00 = ip_data->flags_fragment_offset >> 15 & 0x01; //?Первый бит должен быть всегда равен нулю https://ru.wikipedia.org/wiki/IP 
	//flags.ip_flags.flag_DF = ip_data->flags_fragment_offset >> 14 & 0x01;
	//flags.ip_flags.flag_MF = ip_data->flags_fragment_offset >> 13 & 0x01;
	//uint16_t offset = ip_data->flags_fragment_offset & 0x1FFF;
	//ip_data->ttl = buffer[8];
	//ip_data->protocol = (buffer[9]);
	//ip_data->checksum = *(uint16_t*)(buffer + 10);
	//ip_data->ip_sender = *(struct ip_adr*)(buffer + 12);
	//ip_data->ip_target = *(struct ip_adr*)(buffer + 16);

	return 1;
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

	return 1;
}

enum err_code eth_parse_packet(uint8_t* buffer, uint32_t data_size) {
	if (!buffer || data_size < sizeof(struct ethernet_header))
		return ERR_BAD_ARG;
	eth_protocol_parser operation = NULL;
	struct ethernet_header* eth_header = (struct ethernet_header*)buffer;

	/*if (eth_header->dest.mac_adr != mac_adr_broadcast.mac_adr && eth_header->dest.mac_adr != mac_adr_target.mac_adr)
		return WRONG_MAC;*/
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
		return ERR_BAD_ARG;
	}
	if (operation)
		operation(&buffer[sizeof(struct ethernet_header)], data_size - sizeof(struct ethernet_header));

	return ERR_OK;
}