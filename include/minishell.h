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


Token		*tokeniser(const char *line);
void		free_tokens(Token *tokens);

Commande	*construire_commandes(const Token *tokens);
void		free_commands(Commande *cmds);

char		*resoudre_venv(const char *token, char **env);
void		remplacer_venv(Commande *cmd, char **env);

int			executer(Commande *cmds, KhaShell *shell);
int			run_simple(Commande *cmd, KhaShell *shell);
int			run_multiple(Commande *cmds, KhaShell *shell);
int			gerer_redirections(Commande *cmd);

int			is_builtin(const char *cmd_name);
int			executer_builtin(Commande *cmd, KhaShell *shell);
int			builtin_cd(char **args, KhaShell *shell);
int			builtin_exit(char **args, KhaShell *shell);
int			builtin_help(void);

void		signals_init(KhaShell *shell);
void		gerer_signals(int sig);


void		liberer_tableau(char **arr);
char		*dupliquer_str(const char *s);
void		afficher_erreur(const char *context, const char *msg);
void		afficher_erreur_commande(const char *cmd_name, int code);
char		*traduire_erreur(int code);
int			compter_mots(const char *line);

#endif