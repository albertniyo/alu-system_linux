#ifndef HOBJDUMP_H
#define HOBJDUMP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <elf.h>

/**
 * struct elf_s - state tracker for target ELF binaries
 * @map: mem pointer to the raw mapped binary file bytes
 * @size: tot byte size of the mapped target binary file
 * @is_64: bool indicating architecture layout width (1 if 64-bit, 0 if 32)
 * @swap: bool indicating endian byte swapping necessity flags
 */
typedef struct elf_s
{
	void *map;
	size_t size;
	int is_64;
	int swap;
} elf_s_t;

/* BFD-compatible flags printed by objdump -f */
#define BFD_HAS_RELOC  0x01
#define BFD_EXEC_P     0x02
#define BFD_HAS_LINENO 0x04
#define BFD_HAS_DEBUG  0x08
#define BFD_HAS_SYMS   0x10
#define BFD_HAS_LOCALS 0x20
#define BFD_DYNAMIC    0x40
#define BFD_WP_TEXT    0x80
#define BFD_D_PAGED    0x100

uint16_t s2(uint16_t v, int swp);
uint32_t s4(uint32_t v, int swp);
uint64_t s8(uint64_t v, int swp);

unsigned int get_bfd_flags(elf_s_t *st);
void print_bfd_flags(unsigned int flags);
void resolve_format(elf_s_t *st, const char **fmt, const char **arch);
void print_header(elf_s_t *st, const char *fn);

int should_dump(const char *name, uint32_t type, uint64_t flags,
		uint64_t size);
void dump_section(const char *name, void *sect, uint64_t addr,
		  uint64_t sz);
void print_sections(elf_s_t *st);

#endif
