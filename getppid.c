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
