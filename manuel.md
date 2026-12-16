# Simple Shell — Manuel d'aide

## 1. PID, PPID et UID

Un processus est une instance d’un programme en cours d’exécution.

- **PID (Process ID)** : identifiant unique du processus.
- **PPID (Parent Process ID)** : identifiant du processus parent.
- **UID (User ID)** : identifiant de l’utilisateur associé au processus.

Lors de la création d’un processus enfant avec `fork()`, celui-ci reçoit son propre PID, possède comme PPID le PID du parent et hérite de son UID.

| Fonction ou commande | Utilité |
|---|---|
| `getpid()` | Récupérer son PID |
| `getppid()` | Récupérer son PPID |
| `getuid()` | Récupérer son UID réel |
| `echo $$` | Afficher le PID du Shell |

Dans notre projet, `getppid()` n’est pas autorisée. Il est cependant possible de récupérer le PPID en lisant `/proc/self/status` avec `open()`, `read()`, `strstr()` et `close()`.

## 2. PID MAX

Le fichier `/proc/sys/kernel/pid_max` contient la limite supérieure des PID attribués par le noyau Linux.

Lorsque cette limite est atteinte, le système recommence à attribuer des PID disponibles parmi les valeurs inférieures.

## 3. Arguments : ac et av

`int main(int ac, char **av)`

- **ac (Argument Count)** : nombre d’arguments, nom du programme compris.
- **av (Argument Vector)** : tableau de chaînes de caractères contenant les arguments.

Exemple : `./programme chat chien`

| Variable | Valeur |
|---|---|
| `ac` | 3 |
| `av[0]` | "./programme" |
| `av[1]` | "chat" |
| `av[2]` | "chien" |
| `av[3]` | NULL |

Aucun fichier d’en-tête spécifique n’est nécessaire.

## 4. getline() — Lire une ligne

Bibliothèque : `<stdio.h>`

`ssize_t getline(char **lineptr, size_t *n, FILE *stream);`

- `lineptr` : adresse du pointeur vers le buffer.
- `n` : adresse de la capacité du buffer.
- `stream` : flux à lire (`stdin` pour l’entrée standard).

La fonction attend la saisie, alloue ou agrandit automatiquement le buffer et conserve le `\n` lorsqu’il est présent.

**Retour :**
- Positif : nombre d’octets lus, `\n` compris, mais sans `\0`.
- `-1` : erreur ou EOF (`Ctrl+D` sur une ligne vide - EOF = End Of File).

Le buffer doit être libéré avec `free()`, même en cas d’échec.

## 5. strtok() — Découper une chaîne

Bibliothèque : `<string.h>`

`char *strtok(char *str, const char *delim);`

- `str` : chaîne à découper.
- `delim` : caractères séparateurs.

Premier appel : `strtok(str, delimiter)`

Appels suivants : `strtok(NULL, delimiter)`

La fonction retourne un pointeur vers le token suivant ou `NULL` lorsqu’il ne reste plus de token.

**À retenir :**
- Modifie la chaîne d’origine.
- Remplace les séparateurs terminant les tokens par `\0`.
- N’alloue aucune mémoire.
- Conserve sa position entre les appels.
- Accepte plusieurs séparateurs : `" \t\n"` (ici espace; \t = tab et \n = entrer).

## 6. Allocation dynamique du tableau d’arguments

Pour stocker les tokens dans un tableau dynamique, on utilise un double pointeur : `char **array`.

Allocation :

`malloc((word_count + 1) * sizeof(char *))`

Le `+ 1` correspond à la dernière case contenant `NULL`.

Les tokens pointent directement dans le buffer d’origine. Il n’est donc pas nécessaire de les allouer ou de les libérer individuellement.

Attention : un premier découpage avec `strtok()` modifie la chaîne. Il faut en tenir compte si l’on souhaite compter les tokens avant de remplir le tableau.

## 7. execve() — Exécuter un programme

Bibliothèque : `<unistd.h>`

`int execve(const char *pathname, char *const argv[], char *const envp[]);`

- `pathname` : chemin de l’exécutable.
- `argv` : tableau des arguments terminé par `NULL`.
- `envp` : tableau des variables d’environnement terminé par `NULL`.

`execve()` remplace le programme courant par un autre programme, sans changer son PID.

**Retour :**
- Réussite : aucun retour.
- Échec : `-1`.

`execve()` ne recherche pas automatiquement les exécutables dans le PATH.

L’environnement courant est accessible avec `extern char **environ;`.

## 8. Manuels utiles

| Manuel | Utilité |
|---|---|
| `man 2 getpid` | Identifiant du processus |
| `man 2 getppid` | Identifiant du parent |
| `man 2 getuid` | Identifiant de l’utilisateur |
| `man 2 open` | Ouvrir un fichier |
| `man 2 read` | Lire un fichier |
| `man 2 close` | Fermer un fichier |
| `man 3 strstr` | Rechercher une sous-chaîne |
| `man 3 getline` | Lire une ligne |
| `man 3 strtok` | Découper une chaîne |
| `man 3 malloc` | Allouer de la mémoire |
| `man 3 free` | Libérer la mémoire |
| `man 2 execve` | Exécuter un programme |