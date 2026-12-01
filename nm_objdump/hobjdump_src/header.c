#include "hobjdump.h"

/**
 * fmt_64 - pick 64-bit objdump format / architecture strings
 * @st: mapped ELF state
 * @mach: e_machine value
 * @fmt: out file format
 * @arch: out architecture
 */
static void fmt_64(elf_s_t *st, uint16_t mach, const char **fmt,
		   const char **arch)
{
	unsigned char *h = st->map;

	/* Holberton/Ubuntu objdump only special-cases x86-64 targets */
	if (mach == EM_X86_64)
	{
		*fmt = "elf64-x86-64";
		*arch = "i386:x86-64";
	}
	else if (h[EI_DATA] == ELFDATA2MSB)
	{
		*fmt = "elf64-big";
		*arch = "UNKNOWN!";
	}
	else
	{
		*fmt = "elf64-little";
		*arch = "UNKNOWN!";
	}
}

/**
 * fmt_32 - pick 32-bit objdump format / architecture strings
 * @st: mapped ELF state
 * @mach: e_machine value
 * @fmt: out file format
 * @arch: out architecture
 */
static void fmt_32(elf_s_t *st, uint16_t mach, const char **fmt,
		   const char **arch)
{
	unsigned char *h = st->map;

	/* Holberton/Ubuntu objdump only special-cases i386 targets */
	if (mach == EM_386)
	{
		*fmt = "elf32-i386";
		*arch = "i386";
	}
	else if (h[EI_DATA] == ELFDATA2MSB)
	{
		*fmt = "elf32-big";
		*arch = "UNKNOWN!";
	}
	else
	{
		*fmt = "elf32-little";
		*arch = "UNKNOWN!";
	}
}

/**
 * resolve_format - map ELF machine/endian to objdump format strings
 * @st: mapped ELF state
 * @fmt: out file format string
 * @arch: out architecture string
 */
void resolve_format(elf_s_t *st, const char **fmt, const char **arch)
{
	uint16_t mach;

	if (st->is_64)
		mach = s2(((Elf64_Ehdr *)st->map)->e_machine, st->swap);
	else
		mach = s2(((Elf32_Ehdr *)st->map)->e_machine, st->swap);
	if (st->is_64)
		fmt_64(st, mach, fmt, arch);
	else
		fmt_32(st, mach, fmt, arch);
}

/**
 * print_header - dump architecture / flags / entry like objdump -f
 * @st: mapped ELF state
 * @fn: input filename
 */
void print_header(elf_s_t *st, const char *fn)
{
	const char *fmt, *arch;
	unsigned int flags = get_bfd_flags(st);

	resolve_format(st, &fmt, &arch);
	printf("\n%s:     file format %s\n", fn, fmt);
	printf("architecture: %s, ", arch);
	print_bfd_flags(flags);
	if (st->is_64)
		printf("start address 0x%016lx\n\n",
		       (unsigned long)s8(((Elf64_Ehdr *)st->map)->e_entry,
					 st->swap));
	else
		printf("start address 0x%08lx\n\n",
		       (unsigned long)s4(((Elf32_Ehdr *)st->map)->e_entry,
					 st->swap));
}
