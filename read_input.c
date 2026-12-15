#include <stdio.h>
#include <stdlib.h>
#include "shell.h"


/**
 * read_input - read a line write by user
 * Return: 0
 */

int read_input(void)
{
	char *buff = NULL;
	size_t sizeallocated = 0;
	ssize_t numread;

	printf("$ ");
	/* getline permet d'attendre que l'utilisateur réponde avant de continuer */
	numread = getline(&buff, &sizeallocated, stdin);
	printf("%s\n", buff);

	/* fin libération de getline */
	free(buff);
	return (0);
}
