# KhaShell

Mini shell Unix développé en C dans le cadre du projet de Programmation Système, IPSL GeIT1 — Année Académique 2025-2026.

## Description

KhaShell reproduit les fonctionnalités principales d'un interpréteur de commandes Unix : exécution de commandes externes, gestion des arguments, commandes internes (built-ins), pipes, redirections d'entrée/sortie, et interception du signal SIGINT (Ctrl+C).

## Compilation

```bash
make
```

Génère l'exécutable `kha_shell` à la racine du projet.

Autres cibles disponibles :

```bash
make clean   # supprime les fichiers objets (.o)
make fclean  # supprime les fichiers objets et l'exécutable
make re      # recompile entièrement le projet
```

## Utilisation

```bash
./kha_shell
```

Lance le shell en mode interactif, avec le prompt `kha_shell#`. Quitter avec la commande `exit` ou Ctrl+D.

### Exemples

```bash
kha_shell# ls -l
kha_shell# echo $HOME
kha_shell# ls | grep src | wc -l
kha_shell# echo bonjour > fichier.txt
kha_shell# cat < fichier.txt
kha_shell# echo encore >> fichier.txt
kha_shell# cd /tmp
kha_shell# help
kha_shell# exit
```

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

## lexer.c :

Ce fichier contient `tokeniser()`, qui transforme la ligne brute saisie par l'utilisateur en une liste chaînée de `Token`. C'est la toute première étape de traitement, purement syntaxique : elle ne cherche pas à comprendre la commande, seulement à en identifier les éléments constitutifs.

La fonction parcourt la ligne caractère par caractère. Les espaces sont ignorés. Les opérateurs `|`, `<`, `>` et `>>` sont reconnus directement et donnent chacun un token dédié (`PIPE`, `REDIRECTION_ENTREE`, `REDIRECTION_SORTIE`, `REDIRECTION_AJOUT`). Tout le reste est traité comme un mot : s'il commence par `$`, il devient un token `VARIABLE_ENV` ; sinon, un token `MOT`.

Le découpage s'appuie sur des fonctions internes : `remplir_token` alloue et initialise un token (en dupliquant sa valeur avec `dupliquer_str`), `ajouter_a_la_liste` chaîne un nouveau token en fin de liste, `longueur_mot` détermine où s'arrête un mot (au prochain espace ou opérateur), et `creer_token` aiguille selon le caractère rencontré pour produire le bon type de token et avancer dans la ligne.

`free_tokens()` libère l'intégralité de la liste chaînée produite : la valeur de chaque token, puis le token lui-même, en progressant maillon par maillon.

## parser.c :

Ce fichier contient `construire_commandes()`, qui transforme la liste plate de `Token` en une liste chaînée de `Commande`, structurée et directement exploitable par l'executor.

La fonction parcourt les tokens un par un. Les tokens `MOT` et `VARIABLE_ENV` sont ajoutés au tableau `args` de la commande en cours de construction. Un token `PIPE` clôt la commande courante, l'ajoute à la liste finale, et en démarre une nouvelle. Les tokens de redirection (`REDIRECTION_ENTREE`, `REDIRECTION_SORTIE`, `REDIRECTION_AJOUT`) consomment le token suivant comme nom de fichier et renseignent les champs `fichier_entree`, `fichier_sortie` et `append` de la commande courante.

Le tableau `args` est construit dynamiquement, mot après mot, via la fonction interne `ajouter_arg` qui réalloue le tableau à chaque ajout. Une commande de syntaxe invalide — une redirection non suivie d'un nom de fichier, par exemple `ls >` en fin de ligne — est détectée et signalée par un message d'erreur, sans interrompre le shell.

`free_commands()` libère la liste de commandes dans son intégralité : le tableau `args`, les noms de fichiers de redirection, puis chaque structure `Commande`.

## env_resolver.c :

Ce fichier gère la résolution des variables d'environnement dans les commandes déjà construites par le parser.

`resoudre_venv()` prend un token et, s'il commence par `$`, recherche le nom de variable correspondant dans le tableau `env` du shell (comparaison manuelle sur les entrées `"CLE=valeur"`, plutôt que `getenv()`, pour bien s'appuyer sur la copie d'environnement propre au shell). Elle retourne la valeur trouvée, une chaîne vide si la variable n'existe pas, ou une copie du token tel quel s'il ne s'agit pas d'une variable.

`remplacer_venv()` applique cette résolution à l'ensemble des arguments d'une commande, en remplaçant chaque argument par sa version résolue et en libérant l'ancienne valeur au passage.

## executor.c :

C'est le module qui prend en charge l'exécution effective des commandes, en s'appuyant sur les appels système fondamentaux du projet.

`gerer_redirections()` configure les redirections d'une commande via `open()` et `dup2()` : ouverture du fichier d'entrée en lecture pour `<`, ouverture du fichier de sortie en écriture (avec troncature pour `>`, ou en mode ajout pour `>>`), puis redirection des descripteurs standards correspondants.

`run_simple()` exécute une commande unique, sans pipe : `fork()`, configuration des redirections et `execvp()` dans le processus fils, `waitpid()` dans le processus parent. Le PID du fils est stocké dans `pid_actuel` le temps de l'exécution, ce qui permet au gestionnaire de signal de le cibler en cas de Ctrl+C.

`run_multiple()` généralise ce principe à un pipeline de plusieurs commandes chaînées par des pipes : un tube est créé entre chaque paire de commandes consécutives, chaque commande est lancée dans son propre processus fils avec ses descripteurs standards redirigés vers le tube précédent et/ou suivant, et le parent attend la fin de tous les fils avant de récupérer précisément le code de sortie du dernier maillon du pipeline.

`executer()` sert d'aiguilleur : il dirige vers l'exécution d'un built-in, d'une commande simple, ou d'un pipeline, selon la structure de la commande reçue.

## builtins.c :

Ce fichier implémente les commandes internes du shell, exécutées directement par le processus principal, sans `fork()`.

`is_builtin()` teste si un nom de commande correspond à un built-in connu. `executer_builtin()` fait office de dispatcher vers la fonction spécifique correspondante.

`builtin_cd()` change le répertoire courant via `chdir()` ; sans argument, il se rabat sur la variable `HOME` du shell. `builtin_exit()` termine le programme avec un code de sortie explicite ou le dernier code connu, après avoir libéré la mémoire encore allouée. `builtin_help()` affiche un résumé des commandes disponibles.

## signals.c :

Ce fichier gère l'interception du signal `SIGINT` (Ctrl+C), pour que le shell ne se termine jamais sous l'effet de ce signal.

`signals_init()` configure le gestionnaire de signal via `sigaction()` et conserve une référence vers l'état du shell dans une variable globale, seul moyen pour le gestionnaire d'y accéder — la signature imposée d'un gestionnaire de signal ne permet de recevoir aucun paramètre personnalisé.

`gerer_signals()` est la fonction réellement appelée par le système à la réception du signal. Si une commande est en cours d'exécution, le signal lui est transmis directement via `kill()`. Sinon, le shell réaffiche simplement une nouvelle ligne et le prompt.

## utils.c :

Ce fichier regroupe les fonctions utilitaires partagées par l'ensemble des modules.

`dupliquer_str()` duplique une chaîne de caractères dans un nouvel espace mémoire. `liberer_tableau()` libère un tableau de chaînes `NULL`-terminé, élément par élément puis le tableau lui-même. `afficher_erreur()` centralise l'affichage des messages d'erreur sur la sortie d'erreur standard, avec un format cohérent dans tout le shell. `compter_mots()` compte le nombre de mots séparés par des espaces dans une chaîne.