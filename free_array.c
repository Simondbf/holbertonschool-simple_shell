#include <stdlib.h>
#include "shell.h"

/**
 * free_array - frees an allocated array
 * array must be NULL terminated.
 * @array: The array we free
 */
void free_array(char **array)
{
	int i;

	for (i = 0; array[i] != NULL; i++)
	{
		free(array[i]);
	}
	free(array);
}
