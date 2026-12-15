#include <stdio.h>
#include <stdarg.h>
#include "shell.h"

/**
 * arg_str - print all the argument of the program
 * @ac: number of element in av
 * @av: string tableur
 * Return: 0
 */

int arg_str(char **av)
{
	int i = 1;

	for (; av[i] != NULL; i++)
		printf("%s\n", av[i]);

	return (0);
}
