#ifndef MINISHELL_H
# define MINISHELL_H


# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <fcntl.h>
# include <signal.h>
# include <errno.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <sys/stat.h>


# define PROMPT "kha_shell# "
# define TRUE   1
# define FALSE  0


typedef enum TokenType{
	MOT,
	PIPE,
	REDIRECTION_ENTREE,
	REDIRECTION_SORTIE,
	REDIRECTION_AJOUT,
	VARIABLE_ENV

}	TokenType;

typedef struct Token{
	TokenType type;
	char *valeur;
	struct Token *suivant;

}	Token;

typedef struct Commande{
	char **args;
	char *fichier_entree;
	char *fichier_sortie;
	int append;
	struct Commande	*suivant;

}	Commande;

typedef struct KhaShell{
	char **env;
	int sortie_derniere_commande;
	pid_t pid_actuel;

}	KhaShell;





#endif