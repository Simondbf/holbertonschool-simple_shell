#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include "shell.h"


/**
 * pid_max - Get the maximum process ID value
 * Return: The maximum PID value
 */

int pid_max(void)
{
	int file;

	file = open("/proc/sys/kernel/pid_max", O_RDONLY);
	if (file == -1)
	{
		printf("file not found\n");
		return (-1);

	}
	printf("PID_MAX: %d\n", pid_max);

	return (0);
}
