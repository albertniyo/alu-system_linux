#include "hobjdump.h"

/**
 * process_file - map and dump one ELF object like objdump -sf
 * @filename: path to object file
 * Return: 0 on success, 1 on failure
 */
int process_file(const char *filename)
{
	int fd = open(filename, O_RDONLY);
	struct stat st;
	elf_s_t state;
	unsigned char *h;

	if (fd < 0 || fstat(fd, &st) < 0)
	{
		if (fd >= 0)
			close(fd);
		return (1);
	}
	state.size = st.st_size;
	state.map = mmap(NULL, state.size, PROT_READ, MAP_SHARED, fd, 0);
	close(fd);
	if (state.map == MAP_FAILED)
		return (1);
	h = (unsigned char *)state.map;
	if (state.size < EI_NIDENT || h[EI_MAG0] != 0x7f || h[EI_MAG1] != 'E' ||
	    h[EI_MAG2] != 'L' || h[EI_MAG3] != 'F')
	{
		fprintf(stderr, "hobjdump: %s: File format not recognized\n",
			filename);
		munmap(state.map, state.size);
		return (1);
	}
	state.is_64 = (h[EI_CLASS] == ELFCLASS64);
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
	state.swap = (h[EI_DATA] == ELFDATA2MSB);
#else
	state.swap = (h[EI_DATA] == ELFDATA2LSB);
#endif
	print_header(&state, filename);
	print_sections(&state);
	munmap(state.map, state.size);
	return (0);
}

/**
 * main - entry point; dump each argv file like objdump -sf
 * @ac: argc
 * @av: argv
 * Return: 0 if all files succeed, else nonzero
 */
int main(int ac, char **av)
{
	int i, ret = 0;

	if (ac < 2)
		return (process_file("a.out"));
	for (i = 1; i < ac; i++)
		ret |= process_file(av[i]);
	return (ret);
}
