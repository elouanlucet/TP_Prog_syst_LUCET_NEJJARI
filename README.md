# TP de programmation système - ENSEA Shell

**Binôme :** LUCET Elouan / NEJJARI Mouaad 
ENSEA - 2ème année

## Introduction

L'objectif de ce TP est de réaliser un interpréteur de commandes
(shell) en langage C sous Linux.

## Question 1 - Affichage du message de bienvenue

Dans cette première partie, nous avons réalisé l'affichage
du message de bienvenue ainsi que du premier prompt.

Pour cela, nous utilisons la fonction `write()` qui permet
d'écrire directement sur la sortie standard du terminal.

Nous avons créé deux fonctions :

- `display_welcome_prompt()` : affiche le message de bienvenue.
- `display_first_prompt()` : affiche le prompt du shell.

Résultat attendu :

```text
Bienvenue dans le Shell ENSEA.
Pour quitter, tapez 'exit'.
enseash %
```

## Question 2 - Exécution d'une commande simple (REPL)

L'objectif de cette partie est de permettre à l'utilisateur
de saisir et d'exécuter une commande simple sans argument.

Nous avons créé deux nouvelles fonctions :

- `read_new_command()` : récupère la commande saisie par
  l'utilisateur grâce à la fonction `read()`.
- `execute_command()` : permet d'exécuter la commande saisie.

Pour exécuter une commande, nous utilisons trois fonctions
principales :

- `fork()` : crée un processus fils.
- `execlp()` : remplace le processus fils par le programme
  que l'utilisateur souhaite exécuter.
- `wait()` : permet au processus père d'attendre la fin
  du processus fils avant de réafficher le prompt.

Nous avons également ajouté une boucle `while` dans le
programme principal afin de pouvoir exécuter plusieurs
commandes à la suite.

Exemple de fonctionnement :

```text
enseash % date
Wed Dec 16 14:00:00 CET 2026
enseash %
```

## Question 3 - Gestion de la sortie du shell

Dans cette partie, nous avons ajouté deux possibilités
pour quitter notre shell :

- La saisie de la commande `exit`.
- L'utilisation de Ctrl+D.

Pour la commande `exit`, nous comparons la chaîne de caractères
saisie par l'utilisateur avec la constante `EXIT_COMMAND`
grâce à la fonction `strncmp()`.

Si la commande correspond, la fonction `execute_command()`
retourne 0, ce qui permet de sortir de la boucle principale.

Pour Ctrl+D, nous vérifions la valeur retournée par la
fonction `read()`. Si celle-ci est égale à 0, cela signifie
que nous avons atteint la fin de l'entrée standard.

Nous avons également créé les fichiers `exit_shell.c` et
`exit_shell.h` afin de gérer l'affichage du message de sortie.

Exemple de fonctionnement :

```text
enseash % exit
Bye bye...
```

## Question 4 - Affichage du code de retour ou du signal

L'objectif de cette question est d'afficher dans le prompt
le résultat de la commande précédemment exécutée.

Dans les questions précédentes, nous utilisions `wait(NULL)`
pour attendre la fin du processus fils sans récupérer
son statut de terminaison.

Nous avons remplacé cette instruction par `wait(status)`
afin de récupérer ces informations.

La variable `status` est déclarée dans le programme principal
et son adresse est transmise à la fonction `execute_command()`.

Nous utilisons ensuite les macros suivantes pour interpréter
la valeur de cette variable :

| Macro | Fonction |
| --- | --- |
| `WIFEXITED()` | Vérifie si le processus s'est terminé normalement. |
| `WEXITSTATUS()` | Récupère le code de retour du processus. |
| `WIFSIGNALED()` | Vérifie si le processus a été arrêté par un signal. |
| `WTERMSIG()` | Récupère le numéro du signal. |

Nous avons également créé la fonction `display_status_prompt()`
dans le fichier `welcome_message.c`.

Grâce à la fonction `snprintf()`, nous construisons le nouveau
prompt en fonction du code de retour ou du signal récupéré.
Nous utilisons ensuite `write()` pour l'afficher dans le terminal.

Exemple de fonctionnement :

```text
enseash % true
enseash [exit:0] % false
enseash [exit:1] % date
Wed Dec 16 14:00:00 CET 2026
enseash [exit:0] %
```

Un code de retour égal à 0 indique généralement que le programme
s'est correctement exécuté. Un code différent de 0 indique
généralement une erreur.

Si le processus est arrêté par un signal, le prompt affiche
le numéro de ce signal. Par exemple :

```text
enseash [sign:9] %
```

Nous avons séparé les différentes fonctionnalités du shell
dans plusieurs fichiers afin de garder un code organisé,
lisible et plus facilement modifiable pour les prochaines
questions du TP.

## Question 5 - Mesure du temps d'exécution d'une commande

L'objectif de cette question est d'ajouter dans le prompt
le temps d'exécution de la commande précédente en millisecondes.

Pour cela, nous utilisons la bibliothèque `time.h` qui nous
permet d'utiliser la fonction `clock_gettime()`.

Nous avons déclaré deux structures de type `timespec` :

- `start_time` : permet de récupérer le temps avant l'attente
  de la fin du processus fils.
- `end_time` : permet de récupérer le temps après la fin
  du processus fils.

Nous utilisons l'horloge `CLOCK_MONOTONIC` afin que la mesure
de la durée ne soit pas affectée par une modification de
l'heure du système.

La mesure du temps est réalisée dans le processus père :

```c
clock_gettime(CLOCK_MONOTONIC, &start_time);

wait(&status);

clock_gettime(CLOCK_MONOTONIC, &end_time);
```

Nous avons ensuite créé la fonction `calculate_time()` dans
le fichier `command.c`. Cette fonction permet de calculer
la différence entre les deux mesures et de convertir
le résultat en millisecondes.

La formule utilisée est la suivante :

$$
T_{ms} = \Delta T_s \times 1000 + \frac{\Delta T_{ns}}{10^6}
$$

Nous avons également modifié la fonction
`display_status_prompt()` afin qu'elle puisse récupérer
le temps d'exécution en plus du statut du processus.

Pour construire le nouveau prompt, nous avons créé la
fonction `write_return()` dans le fichier `welcome_message.c`.

Cette fonction utilise :

- `snprintf()` : permet de convertir les valeurs numériques
  en chaînes de caractères.
- `strncpy()` : permet de copier le début du prompt
  dans le buffer avant l'appel à `write_return()`.
- `strncat()` : permet d'ajouter progressivement les différentes
  informations dans le buffer.
- `write()` : permet d'afficher le prompt final dans le terminal.

Nous avons aussi simplifié le programme principal en déplaçant
la gestion de l'affichage du résultat et de la sortie du shell
dans la fonction `execute_command()`.

Exemple de fonctionnement :

```text
enseash % true
enseash [exit:0|1ms] % false
enseash [exit:1|2ms] % date
Wed Dec 16 14:00:00 CET 2026
enseash [exit:0|1ms] %
```

Dans le cas où le processus est arrêté par un signal,
le numéro du signal ainsi que la durée mesurée sont affichés :

```text
enseash [sign:9|12ms] %
```

Cette partie nous a permis d'apprendre à mesurer une durée
sous Linux et à construire dynamiquement une chaîne de
caractères contenant plusieurs informations.

## Question 6 - Execution d'une commande complexe avec arguments

L'objectif de cette question est de permettre d'executer des commandes contenant un ou plusieurs arguments.

Dans les questions precedentes, nous utilisions la fonction
`execlp()` pour executer une commande simple. Cependant, notre
programme ne faisait pas la difference entre le nom de la
commande et ses arguments.

Pour resoudre ce probleme, nous avons cree une nouvelle fonction
`split_command()` dans le fichier `command.c`.

Cette fonction utilise `strtok_r()` afin de separer les differents
mots de la commande en utilisant les espaces et les tabulations
comme separateurs.

Chaque mot est ensuite stocke dans un tableau de pointeurs
appele `args`.

Par exemple, pour la commande suivante :

```bash
fortune -s osfortune
```

Nous obtenons le tableau suivant :

| Element | Contenu |
| --- | --- |
| args[0] | fortune |
| args[1] | -s |
| args[2] | osfortune |
| args[3] | NULL |

Le premier element correspond au nom du programme a executer.
Les elements suivants correspondent aux arguments du programme.

Le dernier element doit obligatoirement etre egal a `NULL`
afin d'indiquer la fin du tableau.

Nous avons egalement defini la constante `MAX_ARGS` dans
le fichier `command.h` afin de limiter la taille de ce tableau.

Nous avons ensuite remplace la fonction `execlp()` par
la fonction `execvp()` :

```c
execvp(args[0], args);
```

Contrairement a `execlp()`, cette fonction permet de transmettre
les arguments du programme sous la forme d'un tableau.

Exemple de fonctionnement :

```text
enseash % hostname -i
10.10.2.245
enseash [exit:0|2ms] % echo Bonjour ENSEA
Bonjour ENSEA
enseash [exit:0|1ms] % sleep 2
enseash [exit:0|2002ms] %
```

Cette question nous a permis de mieux comprendre la manipulation
des chaines de caracteres et des tableaux de pointeurs en C,
ainsi que la transmission d'arguments a un processus fils.

Notre shell peut maintenant executer des commandes simples
ainsi que des commandes comportant plusieurs arguments.

## Question 7 - Gestion des redirections d'entrée et de sortie

L'objectif de cette question est de permettre la redirection
des entrées et des sorties d'un programme vers des fichiers.

Sous Linux, chaque processus possède trois descripteurs de
fichiers standards :

| Descripteur | Fonction |
| --- | --- |
| 0 | Entrée standard (stdin) |
| 1 | Sortie standard (stdout) |
| 2 | Sortie d'erreur (stderr) |

Nous avons créé une nouvelle fonction `setup_redirection()`
dans le fichier `command.c`.

Cette fonction parcourt le tableau d'arguments construit lors
de la question précédente afin de détecter les opérateurs
de redirection `<` et `>`.

### Redirection de l'entrée standard

L'opérateur `<` permet d'utiliser le contenu d'un fichier
comme entrée d'un programme.

Nous utilisons la fonction `open()` afin d'ouvrir le fichier
en lecture seule grâce à l'option `O_RDONLY`.

```c
int fd_in = open(args[i + 1], O_RDONLY);
```

Nous utilisons ensuite la fonction `dup2()` afin de rediriger
l'entrée standard vers le fichier ouvert.

```c
dup2(fd_in, STDIN_FILENO);
close(fd_in);
```

Le programme ne récupère donc plus ses données depuis le
clavier, mais directement depuis le fichier.

### Redirection de la sortie standard

L'opérateur `>` permet de rediriger la sortie d'un programme
vers un fichier.

Pour cela, nous utilisons la fonction `open()` avec plusieurs
options :

- `O_WRONLY` : ouverture en écriture seule.
- `O_CREAT` : création du fichier s'il n'existe pas.
- `O_TRUNC` : suppression du contenu précédent du fichier.

```c
int fd_out = open(args[i + 1],
                  O_WRONLY | O_CREAT | O_TRUNC,
                  0644);
```

Comme pour la redirection d'entrée, nous utilisons ensuite
la fonction `dup2()` afin de modifier la sortie standard.

```c
dup2(fd_out, STDOUT_FILENO);
close(fd_out);
```

Le résultat du programme est alors écrit dans le fichier
au lieu d'être affiché dans le terminal.

### Modification du tableau d'arguments

Une fois les redirections réalisées, nous devons supprimer
les opérateurs de redirection ainsi que les noms des fichiers
du tableau d'arguments.

En effet, ces éléments sont uniquement utilisés par notre
shell et ne doivent pas être transmis au programme lors
de l'appel à `execvp()`.

Nous décalons donc les éléments du tableau afin de supprimer
les arguments correspondants.

### Intégration dans le shell

Nous avons ajouté l'appel à la fonction `setup_redirection()`
dans le processus fils, juste avant l'appel à `execvp()`.

```c
setup_redirection(args);
execvp(args[0], args);
```

Il est important de réaliser les redirections dans le
processus fils afin de ne pas modifier les entrées et les
sorties du processus père.

De cette manière, notre shell peut continuer à afficher
normalement son prompt après l'exécution de la commande.

### Exemple de fonctionnement

```text
enseash % echo Bonjour ENSEA > test.txt
enseash [exit:0|1ms] % cat < test.txt
Bonjour ENSEA
enseash [exit:0|1ms] % cat < test.txt > copie.txt
enseash [exit:0|2ms] % cat copie.txt
Bonjour ENSEA
enseash [exit:0|1ms] %
```

Cette question nous a permis de mieux comprendre la gestion
des descripteurs de fichiers sous Linux ainsi que le
fonctionnement des entrées et sorties standards d'un processus.

## Question 8 - Gestion de la redirection de type pipe

L'objectif de cette derniere question est de permettre la
communication entre deux programmes grace a l'operateur `|`.

Contrairement aux redirections de la question 7, le pipe permet
de rediriger la sortie standard d'un programme vers l'entree
standard d'un autre programme sans passer par un fichier
intermediaire.

### Separation des deux commandes

Dans un premier temps, nous parcourons le tableau d'arguments
dans la fonction `execute_command()` afin de rechercher
l'operateur `|`.

Lorsque celui-ci est detecte, nous memorisons sa position
dans la variable `pipe_index`.

Nous remplacons ensuite cet operateur par un pointeur `NULL`
afin de separer les deux commandes.

```c
args[pipe_index] = NULL;

char **args_left = args;
char **args_right = &args[pipe_index + 1];
```

Nous obtenons ainsi deux tableaux d'arguments que nous pouvons
utiliser independamment pour executer les deux programmes.

### Creation du pipe

Nous avons cree une nouvelle fonction `execute_pipe()` dans
le fichier `pipeline.c`.

Cette fonction utilise `pipe()` afin de creer un canal
de communication entre les deux processus.

```c
int fd[2];
pipe(fd);
```

Nous obtenons deux descripteurs de fichiers :

- `fd[0]` : extremite de lecture du pipe.
- `fd[1]` : extremite d'ecriture du pipe.

### Creation des processus fils

Nous utilisons deux appels a la fonction `fork()` afin de
creer un processus fils pour chacune des commandes.

Dans le premier processus fils, nous redirigeons la sortie
standard vers l'extremite d'ecriture du pipe.

```c
dup2(fd[1], STDOUT_FILENO);
```

Dans le deuxieme processus fils, nous redirigeons l'entree
standard vers l'extremite de lecture du pipe.

```c
dup2(fd[0], STDIN_FILENO);
```

Les deux commandes sont ensuite executees grace a la fonction
`execvp()`.

Le premier programme peut ainsi transmettre directement
ses donnees au deuxieme programme.

### Fermeture des descripteurs

Nous utilisons la fonction `close()` afin de fermer les
descripteurs du pipe devenus inutiles dans les processus
fils ainsi que dans le processus pere.

Cette etape est importante afin d'eviter que le deuxieme
processus reste bloque en attente de nouvelles donnees.

### Recuperation du statut et mesure du temps

Contrairement aux questions precedentes, nous devons maintenant
attendre la terminaison de deux processus fils.

Pour cela, nous utilisons la fonction `waitpid()` qui permet
d'attendre un processus precis grace a son PID.

```c
waitpid(pid_left, NULL, 0);
waitpid(pid_right, status, 0);
```

Nous recuperons uniquement le statut de terminaison de la
derniere commande afin de l'afficher dans le prompt.

La mesure du temps est toujours effectuee dans le fichier
`command.c`. Nous mesurons cette fois la duree totale
d'execution des deux commandes.

### Reorganisation du code

Au fur et a mesure des questions, le fichier `command.c`
contenait de plus en plus de fonctionnalites.

Nous avons donc decide de separer la gestion des redirections
et des pipes dans deux nouveaux fichiers :

- `redirection.c` : gestion des redirections d'entree
  et de sortie.
- `pipeline.c` : creation du pipe et execution des
  deux processus fils.

Les prototypes des fonctions correspondantes sont declares
dans les fichiers `redirection.h` et `pipeline.h`.

Cette organisation permet de conserver un code plus lisible
et de reutiliser la fonction `setup_redirection()` lors
de l'execution des commandes avec ou sans pipe.

### Exemple de fonctionnement

```text
enseash % ls | wc -l
44
enseash [exit:0|5ms] % echo Bonjour ENSEA | wc -w
2
enseash [exit:0|2ms] % true | false
enseash [exit:1|2ms] %
```

Cette question nous a permis de mieux comprendre la communication
entre plusieurs processus ainsi que la gestion des descripteurs
de fichiers sous Linux.

Toutes les fonctionnalites developpees lors des questions
precedentes sont conservees. Il est notamment possible de
combiner un pipe avec une redirection vers un fichier.
