#include "hobjdump.h"

/**
 * scan_sym_flags - set HAS_SYMS if a symbol table section exists
 * @st: mapped ELF state
 * @flags: pointer to BFD flagword being built
 */
static void scan_sym_flags(elf_s_t *st, unsigned int *flags)
{
	uint16_t i, shnum;
	uint32_t shtype;

	if (st->is_64)
	{
		Elf64_Ehdr *eh = st->map;
		Elf64_Shdr *sh = (Elf64_Shdr *)((char *)st->map +
					       s8(eh->e_shoff, st->swap));

		shnum = s2(eh->e_shnum, st->swap);
		for (i = 0; i < shnum; i++)
		{
			shtype = s4(sh[i].sh_type, st->swap);
			if ((shtype == SHT_SYMTAB || shtype == SHT_DYNSYM) &&
			    s8(sh[i].sh_size, st->swap) > 0)
				*flags |= BFD_HAS_SYMS;
		}
	}
	else
	{
		Elf32_Ehdr *eh = st->map;
		Elf32_Shdr *sh = (Elf32_Shdr *)((char *)st->map +
					       s4(eh->e_shoff, st->swap));

		shnum = s2(eh->e_shnum, st->swap);
		for (i = 0; i < shnum; i++)
		{
			shtype = s4(sh[i].sh_type, st->swap);
			if ((shtype == SHT_SYMTAB || shtype == SHT_DYNSYM) &&
			    s4(sh[i].sh_size, st->swap) > 0)
				*flags |= BFD_HAS_SYMS;
		}
	}
}

/**
 * get_bfd_flags - compute BFD flagword matching objdump -f
 * @st: mapped ELF state
 * Return: combined BFD flag bits
 */
unsigned int get_bfd_flags(elf_s_t *st)
{
	unsigned int flags = 0;
	uint16_t type, phnum;

	if (st->is_64)
	{
		type = s2(((Elf64_Ehdr *)st->map)->e_type, st->swap);
		phnum = s2(((Elf64_Ehdr *)st->map)->e_phnum, st->swap);
	}
	else
	{
		type = s2(((Elf32_Ehdr *)st->map)->e_type, st->swap);
		phnum = s2(((Elf32_Ehdr *)st->map)->e_phnum, st->swap);
	}
	scan_sym_flags(st, &flags);
	if (type == ET_REL)
		flags |= BFD_HAS_RELOC;
	if (type == ET_EXEC)
		flags |= BFD_EXEC_P;
	if (type == ET_DYN)
		flags |= BFD_DYNAMIC;
	if (phnum > 0)
		flags |= BFD_D_PAGED;
	return (flags);
}

/**
 * add_flag - append one flag name if the bit is set
 * @flags: BFD flagword
 * @bit: flag bit to test
 * @name: printable flag name
 * @comma: in/out separator string
 */
static void add_flag(unsigned int flags, unsigned int bit, const char *name,
		     const char **comma)
{
	if (flags & bit)
	{
		printf("%s%s", *comma, name);
		*comma = ", ";
	}
}

/**
 * print_bfd_flags - print flag names like GNU objdump -f
 * @flags: BFD flagword
 */
void print_bfd_flags(unsigned int flags)
{
	const char *comma = "";

	printf("flags 0x%08x:\n", flags);
	add_flag(flags, BFD_HAS_RELOC, "HAS_RELOC", &comma);
	add_flag(flags, BFD_EXEC_P, "EXEC_P", &comma);
	add_flag(flags, BFD_HAS_LINENO, "HAS_LINENO", &comma);
	add_flag(flags, BFD_HAS_DEBUG, "HAS_DEBUG", &comma);
	add_flag(flags, BFD_HAS_SYMS, "HAS_SYMS", &comma);
	add_flag(flags, BFD_HAS_LOCALS, "HAS_LOCALS", &comma);
	add_flag(flags, BFD_DYNAMIC, "DYNAMIC", &comma);
	add_flag(flags, BFD_WP_TEXT, "WP_TEXT", &comma);
	add_flag(flags, BFD_D_PAGED, "D_PAGED", &comma);
	printf("\n");
}
