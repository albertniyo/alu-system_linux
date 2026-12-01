#include "hobjdump.h"

/**
 * addr_width - hex digit width for addresses in a section dump
 * @addr: section VMA
 * @sz: section size
 * Return: max(4, digits needed for last byte address)
 */
static int addr_width(uint64_t addr, uint64_t sz)
{
	uint64_t max_addr = addr + (sz ? sz - 1 : 0);
	char buf[32];

	snprintf(buf, sizeof(buf), "%lx", (unsigned long)max_addr);
	if ((int)strlen(buf) > 4)
		return ((int)strlen(buf));
	return (4);
}

/**
 * print_hex_row - dump one row of up to 16 section bytes
 * @row: pointer to first byte of the row
 * @row_addr: VMA of the first byte
 * @remain: bytes remaining in the section from this row
 * @width: hex address field width
 */
static void print_hex_row(unsigned char *row, uint64_t row_addr,
			  uint64_t remain, int width)
{
	uint64_t j, n = remain < 16 ? remain : 16;

	printf(" %0*lx ", width, (unsigned long)row_addr);
	for (j = 0; j < 16; j++)
	{
		if (j < n)
			printf("%02x", row[j]);
		else
			printf("  ");
		if ((j + 1) % 4 == 0)
			printf(" ");
	}
	printf(" ");
	for (j = 0; j < 16; j++)
	{
		if (j < n)
		{
			unsigned char c = row[j];

			printf("%c", (c >= 32 && c <= 126) ? c : '.');
		}
		else
			printf(" ");
	}
	printf("\n");
}

/**
 * dump_section - print section header and hex dump
 * @name: section name
 * @sect: section payload
 * @addr: section VMA
 * @sz: section size
 */
void dump_section(const char *name, void *sect, uint64_t addr, uint64_t sz)
{
	uint64_t i;
	int width = addr_width(addr, sz);
	unsigned char *bytes = sect;

	printf("Contents of section %s:\n", name);
	for (i = 0; i < sz; i += 16)
		print_hex_row(bytes + i, addr + i, sz - i, width);
}
