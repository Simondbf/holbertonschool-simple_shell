#ifndef SHELL_H
#define SHELL_H


/* Prototypes */

/* getppid.c */
int ppid(void);

/* pid_max.c*/
int pid_max(void);

/*av.c*/
int arg_str(char **av);

/*read_input.c*/
int read_input(void);

/*str_in_tab.c*/
char **strtowa(const char *str);

/*free_array.c*/
void free_array(char **array);

#endif
