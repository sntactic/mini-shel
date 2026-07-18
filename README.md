# ARCHITECTURE

```text
include/
└── minishell.h
src/
├── main.c
├── lexer.c
├── parser.c
├── env_resolver.c
├── executor.c
├── builtins.c
├── signals.c
├── utils.c
Makefile
README.md
```

## main.c :
Point d'entrée du shell. Contient la boucle principale : afficher le prompt, lire la ligne saisie, appeler le lexer puis le parser, déclencher l'expansion des variables, puis passer la commande construite à l'executor. Revient au prompt après chaque exécution.

## lexer.c :
Découpe la ligne de commande brute en tokens (mots, pipes |, redirections > < >>, variables $VAR). C'est la première étape d'analyse, purement syntaxique au niveau des caractères.

## parser.c :
Prend les tokens produits par le lexer et construit une structure de commande exploitable (t_command), en identifiant les arguments, les fichiers de redirection et les commandes chaînées par des pipes.

## env_resolver.c :
Remplace les $VAR par leur valeur réelle via getenv(), une fois la structure de commande construite. Gère aussi le cas où la variable n'existe pas.

## executor.c :
Le cœur du shell : crée les processus (fork), exécute les commandes (execve/execvp), met en place les pipes (pipe, dup2) entre commandes chaînées, gère les redirections d'entrée/sortie, et attend la fin des processus (wait/waitpid).

## builtins.c :
Implémente les commandes internes qui ne doivent pas passer par fork : cd (change le répertoire du shell lui-même via chdir), exit (quitte le shell), help (affiche l'aide).

## signals.c :
Intercepte les signaux, en particulier SIGINT (Ctrl+C), pour empêcher le shell de se terminer : interrompt seulement la commande en cours et réaffiche le prompt.

## utils.c :
Fonctions utilitaires partagées entre modules (gestion de chaînes, libération mémoire, affichage d'erreurs, etc.), pour éviter la duplication de code.

## minishell.h :
Fichier d'en-tête central : définit les structures de données (t_command, etc.) et déclare les prototypes de toutes les fonctions utilisées à travers les différents fichiers .c.

## Makefile :
Automatise la compilation du projet (règles pour compiler chaque .c, lier l'exécutable, nettoyer les fichiers objets).

# COMPOSANTS

## minishell.h :

Le fichier `minishell.h` est le header central du projet. Il centralise les bibliothèques standard nécessaires, les constantes de configuration, les structures de données qui circulent entre les différents modules, ainsi que les prototypes de toutes les fonctions publiques de chaque fichier source. Tous les fichiers `.c` du projet (`lexer.c`, `parser.c`, `env_resolver.c`, `executor.c`, `builtins.c`, `signals.c`, `utils.c`) l'incluent pour partager un vocabulaire commun.
 
### Include guard
 
```c
#ifndef MINISHELL_H
# define MINISHELL_H
...
#endif
```
 
Cette construction empêche que le contenu du fichier soit inclus plusieurs fois par le préprocesseur lors de la compilation, ce qui provoquerait des erreurs de redéfinition dans les projets multi-fichiers.
 
### Bibliothèques incluses
 
Chaque include correspond à un besoin précis du shell :
 
| Include | Usage principal |
|---|---|
| `<stdio.h>` | affichage (`printf`, `fprintf`) |
| `<stdlib.h>` | allocation mémoire, `exit`, `getenv` |
| `<string.h>` | manipulation de chaînes |
| `<unistd.h>` | `fork`, `execve`, `pipe`, `dup2`, `chdir` |
| `<fcntl.h>` | `open` et ses flags, pour les redirections |
| `<signal.h>` | interception de `SIGINT` (Ctrl+C) |
| `<errno.h>` | diagnostic des erreurs système |
| `<sys/types.h>` | type `pid_t` |
| `<sys/wait.h>` | `wait`, `waitpid`, macros de statut |
| `<sys/stat.h>` | informations sur les fichiers |
 
### Constantes
 
- `PROMPT "kha_shell# "` : texte affiché à chaque tour de boucle du shell.
- `TRUE` / `FALSE` : booléens explicites, utilisés notamment pour le champ `append` de `Commande`.
### Structures de données
 
#### `TokenType` (enum)
 
Catégorise chaque élément produit par le lexer : `MOT`, `PIPE`, `REDIRECTION_ENTREE`, `REDIRECTION_SORTIE`, `REDIRECTION_AJOUT`, `VARIABLE_ENV`.
 
#### `Token`
 
Un maillon de liste chaînée représentant un mot ou un opérateur isolé de la ligne de commande (`type`, `valeur`, `suivant`). C'est la sortie du lexer et l'entrée du parser.
 
#### `Commande`
 
Un maillon de liste chaînée représentant une commande complète et exécutable dans un pipeline (`args`, `fichier_entree`, `fichier_sortie`, `append`, `suivant`). C'est la sortie du parser et l'entrée de l'executor. Chaque maillon correspond à une commande dans une chaîne de pipes, reliée à la suivante via `suivant`.
 
#### `KhaShell`
 
L'état global et persistant du shell, créé une seule fois au démarrage et transmis par pointeur à travers tout le programme (`env`, `sortie_derniere_commande`, `pid_actuel`). Le champ `pid_actuel` permet notamment au gestionnaire de signal de savoir quel processus fils interrompre lors d'un Ctrl+C.
 
### Organisation des prototypes
 
Les prototypes sont regroupés par fichier source, chacun correspondant à une étape du pipeline de traitement d'une commande :
 
```
tokeniser()             → lexer.c
construire_commandes()  → parser.c
resoudre_venv()
remplacer_venv()        → env_resolver.c
executer()
run_simple()
run_multiple()
gerer_redirections()    → executor.c
is_builtin()
executer_builtin()
builtin_cd()
builtin_exit()
builtin_help()          → builtins.c
signals_init()
gerer_signals()         → signals.c
liberer_tableau()
dupliquer_str()
afficher_erreur()
compter_mots()          → utils.c
```
 
Cette organisation reflète directement l'architecture du projet : la ligne de commande saisie par l'utilisateur traverse successivement le lexer, le parser, l'expansion des variables d'environnement, puis l'executor, avec les builtins et la gestion des signaux intervenant en parallèle de ce flux principal.