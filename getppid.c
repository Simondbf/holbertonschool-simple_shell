#include <stdio.h>
#include <unistd.h>
#include "shell.h"

/**
 * ppid - get the ID to the parent program
 * Return: ID of the parent program
 */

int ppid(void)
{

	printf("PPID: %d\n", ppid);

	return (ppid);
}

#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main (void)
{
	char buffer[1024];
	int file;
	ssize_t readfile;
	char *ppidsearch;
	int i;

	file = open("/proc/self/status",O_RDONLY);
	if (file == -1)
	{
		printf("File not found\n");
		return (-1);
	}
	readfile = read(file, buffer, 1024 - 1);
	ppidsearch = strstr(buffer, "PPid");
	if (ppidsearch == NULL)
		return (-1);
	if (readfile > 0)
		buffer[readfile] = '\0';
	for (i = 0; ppidsearch[i] != '\0'; i++)
	{
		if (ppidsearch[i] == '\n')
		{
			ppidsearch[i] = '\0';
			break;
		}
	}
	printf("%s\n", ppidsearch);
	return (0);
}
