CC = gcc
CFLAGS = -Wall -Werror -Wextra -pedantic

.PHONY: all clean oclean fclean re

all: strace_0 strace_1 strace_2 strace_3

strace_0: 0_strace.c syscalls.h
	$(CC) $(CFLAGS) -o $@ 0_strace.c

strace_1: 1_strace.c syscalls.h
	$(CC) $(CFLAGS) -o $@ 1_strace.c

strace_2: 2_strace.c syscalls.h
	$(CC) $(CFLAGS) -o $@ 2_strace.c

strace_3: 3_strace.c syscalls.h
	$(CC) $(CFLAGS) -o $@ 3_strace.c

clean:
	$(RM) *~ strace_0 strace_1 strace_2 strace_3

oclean:
	$(RM) *.o

fclean: clean oclean

re: fclean all
