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

## Organisation du projet

```text
TP_Prog_syst_LUCET_NEJJARI/
│
├── Headers/
│   ├── command.h
│   ├── exit_shell.h
│   └── welcome_message.h
│
├── fichiers C/
│   ├── Main.c
│   ├── command.c
│   ├── exit_shell.c
│   └── welcome_message.c
│
├── .gitignore
└── README.md
```

Nous avons séparé les différentes fonctionnalités du shell
dans plusieurs fichiers afin de garder un code organisé,
lisible et plus facilement modifiable pour les prochaines
questions du TP.

## Compilation et exécution

Compilation du projet :

```bash
gcc -Wall -Wextra -IHeaders "fichiers C/"*.c -o enseash
```

Exécution du shell :

```bash
./enseash
```

## Conclusion

Ces quatre premières questions nous ont permis de comprendre
le fonctionnement général d'un shell sous Linux, notamment
la création de processus, l'exécution de programmes et la
communication entre un processus père et un processus fils.

Notre shell permet maintenant d'exécuter des commandes simples,
de quitter proprement le programme et d'afficher le résultat
de la commande précédente.
