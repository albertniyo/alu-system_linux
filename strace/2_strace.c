#include <sys/ptrace.h>
#include <sys/types.h>
#include <sys/user.h>
#include <sys/wait.h>
#include <stdio.h>
#include <unistd.h>
#include "syscalls.h"

/**
 * tracer_loop - prints syscall names and return values
 * @child: PID of the traced child
 * Return: 0 on success, 1 on failure
 */
static int tracer_loop(pid_t child)
{
	int status;
	int syscall_return = 1;
	int first_syscall = 1;
	struct user_regs_struct regs;

	while (1)
	{
		if (wait(&status) == -1)
			return (1);
		if (WIFEXITED(status))
		{
			printf(" = ?\n");
			break;
		}
		if (ptrace(PTRACE_GETREGS, child, NULL, &regs) == -1)
			return (1);
		if (!syscall_return || first_syscall)
		{
			if (regs.orig_rax < sizeof(syscalls_64) / sizeof(syscalls_64[0]))
				printf("%s", syscalls_64[regs.orig_rax].name);
			else
				printf("sys_%llu", (unsigned long long)regs.orig_rax);
			fflush(stdout);
			first_syscall = 0;
		}
		if (syscall_return)
			printf(" = %#lx\n", (unsigned long)regs.rax);
		if (ptrace(PTRACE_SYSCALL, child, NULL, NULL) == -1)
			return (1);
		syscall_return = !syscall_return;
	}
	return (0);
}

/**
 * main - entry point for strace_2
 * @argc: argument count
 * @argv: argument vector
 * @envp: environment
 * Return: 0 on success, 1 on failure
 */
int main(int argc, char *argv[], char *envp[])
{
	pid_t child;

	if (argc < 2)
	{
		fprintf(stderr, "Usage: %s command [args...]\n", argv[0]);
		return (1);
	}
	child = fork();
	if (child == -1)
		return (1);
	if (child == 0)
	{
		if (ptrace(PTRACE_TRACEME, 0, NULL, NULL) == -1)
			return (1);
		execve(argv[1], argv + 1, envp);
		return (1);
	}
	return (tracer_loop(child));
}
