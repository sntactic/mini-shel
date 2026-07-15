# architechture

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

## main.c : Point d'entrée du shell. Contient la boucle principale : afficher le prompt, lire la ligne saisie, appeler le lexer puis le parser, déclencher l'expansion des variables, puis passer la commande construite à l'executor. Revient au prompt après chaque exécution.

## lexer.c : Découpe la ligne de commande brute en tokens (mots, pipes |, redirections > < >>, variables $VAR). C'est la première étape d'analyse, purement syntaxique au niveau des caractères.

## parser.c : Prend les tokens produits par le lexer et construit une structure de commande exploitable (t_command), en identifiant les arguments, les fichiers de redirection et les commandes chaînées par des pipes.

## env_resolver.c : Remplace les $VAR par leur valeur réelle via getenv(), une fois la structure de commande construite. Gère aussi le cas où la variable n'existe pas.

## executor.c : Le cœur du shell : crée les processus (fork), exécute les commandes (execve/execvp), met en place les pipes (pipe, dup2) entre commandes chaînées, gère les redirections d'entrée/sortie, et attend la fin des processus (wait/waitpid).

## builtins.c : Implémente les commandes internes qui ne doivent pas passer par fork : cd (change le répertoire du shell lui-même via chdir), exit (quitte le shell), help (affiche l'aide).

## signals.c : Intercepte les signaux, en particulier SIGINT (Ctrl+C), pour empêcher le shell de se terminer : interrompt seulement la commande en cours et réaffiche le prompt.

## utils.c : Fonctions utilitaires partagées entre modules (gestion de chaînes, libération mémoire, affichage d'erreurs, etc.), pour éviter la duplication de code.

## minishell.h : Fichier d'en-tête central : définit les structures de données (t_command, etc.) et déclare les prototypes de toutes les fonctions utilisées à travers les différents fichiers .c.

## Makefile : Automatise la compilation du projet (règles pour compiler chaque .c, lier l'exécutable, nettoyer les fichiers objets).