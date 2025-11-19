#include "mem_dump.h"

void mem_dump(void* ptr, size_t mem_size) 
{
	if (!ptr) return;
	uint8_t* arr = (uint8_t*)ptr;
	if (arr) {
		for (int i = 0; i < mem_size; i++) {
			printf("%02X ", arr[i]);
			if ((i + 1) % 16 == 0)
				printf("\n");
		}
	}
	printf("\n");
}
