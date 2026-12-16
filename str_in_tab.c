#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "shell.h"

/**
 * strtowa - Add string in array
 * @str: string
 * Return: array
 */
char **strtowa(const char *str)
{
	char *delimiter = " \t\n", **array, *buf, *token, *saveptr;
	size_t wc = 0, i = 0; /* wc = word count*/

	if (str == NULL)
		return (NULL);
	buf = strdup(str);
	if (buf == NULL)
		return (NULL);
	token = strtok_r(buf, delimiter, &saveptr);
	while (token != NULL)
	{
		wc++;
		token = strtok_r(NULL, delimiter, &saveptr);
	}
	array = malloc(sizeof(char *) * (wc + 1));
	if (array == NULL)
	{
		free(buf);
		return (NULL);
	}
	strcpy(buf, str);
	token = strtok_r(buf, delimiter, &saveptr); /* appel token*/
	while (token != NULL)
	{
		array[i] = strdup(token);
		if (array[i] == NULL)
		{
			while (i > 0)
				free(array[--i]);
			free(array);
			free(buf);
			return (NULL);
		}
		i++;
		token = strtok_r(NULL, " \t\n", &saveptr);
	}
	array[i] = NULL;
	free(buf);
	return (array);
}
