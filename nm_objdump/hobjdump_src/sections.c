#include "hobjdump.h"

/**
 * should_dump - whether a section is shown by objdump -s
 * @name: section name
 * @type: sh_type
 * @flags: sh_flags
 * @size: sh_size
 * Return: 1 if section contents should be dumped
 */
int should_dump(const char *name, uint32_t type, uint64_t flags, uint64_t size)
{
	if (!name || *name == '\0' || size == 0 || type == SHT_NOBITS)
		return (0);
	if (type == SHT_SYMTAB)
		return (0);
	if (type == SHT_STRTAB && !(flags & SHF_ALLOC))
		return (0);
	if ((type == SHT_REL || type == SHT_RELA) && !(flags & SHF_ALLOC))
		return (0);
	return (1);
}

/**
 * print_sections_64 - dump dumpable sections from a 64-bit ELF
 * @st: mapped ELF state
 */
static void print_sections_64(elf_s_t *st)
{
	int i;
	uint16_t shstrndx;
	char *shstr, *name;
	Elf64_Ehdr *eh = st->map;
	Elf64_Shdr *sh = (Elf64_Shdr *)((char *)st->map +
					s8(eh->e_shoff, st->swap));

	shstrndx = s2(eh->e_shstrndx, st->swap);
	shstr = (char *)st->map + s8(sh[shstrndx].sh_offset, st->swap);
	for (i = 0; i < s2(eh->e_shnum, st->swap); i++)
	{
		uint32_t type = s4(sh[i].sh_type, st->swap);
		uint64_t flags = s8(sh[i].sh_flags, st->swap);
		uint64_t size = s8(sh[i].sh_size, st->swap);
		uint64_t offset = s8(sh[i].sh_offset, st->swap);
		uint64_t addr = s8(sh[i].sh_addr, st->swap);

		name = shstr + s4(sh[i].sh_name, st->swap);
		if (!should_dump(name, type, flags, size))
			continue;
		if (offset + size > st->size)
			continue;
		dump_section(name, (char *)st->map + offset, addr, size);
	}
}

/**
 * print_sections_32 - dump dumpable sections from a 32-bit ELF
 * @st: mapped ELF state
 */
static void print_sections_32(elf_s_t *st)
{
	int i;
	uint16_t shstrndx;
	char *shstr, *name;
	Elf32_Ehdr *eh = st->map;
	Elf32_Shdr *sh = (Elf32_Shdr *)((char *)st->map +
					s4(eh->e_shoff, st->swap));

	shstrndx = s2(eh->e_shstrndx, st->swap);
	shstr = (char *)st->map + s4(sh[shstrndx].sh_offset, st->swap);
	for (i = 0; i < s2(eh->e_shnum, st->swap); i++)
	{
		uint32_t type = s4(sh[i].sh_type, st->swap);
		uint32_t flags = s4(sh[i].sh_flags, st->swap);
		uint32_t size = s4(sh[i].sh_size, st->swap);
		uint32_t offset = s4(sh[i].sh_offset, st->swap);
		uint32_t addr = s4(sh[i].sh_addr, st->swap);

		name = shstr + s4(sh[i].sh_name, st->swap);
		if (!should_dump(name, type, flags, size))
			continue;
		if ((uint64_t)offset + size > st->size)
			continue;
		dump_section(name, (char *)st->map + offset, addr, size);
	}
}

/**
 * print_sections - dump section contents like objdump -s
 * @st: mapped ELF state
 */
void print_sections(elf_s_t *st)
{
	if (st->is_64)
		print_sections_64(st);
	else
		print_sections_32(st);
}
