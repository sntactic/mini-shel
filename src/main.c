#include "minishell.h"

extern char	**environ;

static char	**copier_environ(void){
	int		i;
	char	**copie;

	i = 0;
	while (environ[i] != NULL)
		i++;
	copie = malloc(sizeof(char *) * (i + 1));
	if (copie == NULL)
		return (NULL);
	i = 0;
	while (environ[i] != NULL){
		copie[i] = dupliquer_str(environ[i]);
		i++;
	}
	copie[i] = NULL;
	return (copie);
}

static void	retirer_newline(char *line){
	int	i;

	i = 0;
	while (line[i] != '\0'){
		if (line[i] == '\n')
			line[i] = '\0';
		i++;
	}
}

static void	expandre_pipeline(Commande *cmds, char **env){
	while (cmds != NULL){
		remplacer_venv(cmds, env);
		cmds = cmds->suivant;
	}
}

int	main(void){
	KhaShell	shell;
	char		*line;
	size_t		taille;
	Token		*tokens;
	Commande	*cmds;

	shell.env = copier_environ();
	shell.sortie_derniere_commande = 0;
	shell.pid_actuel = -1;
	signals_init(&shell);
	line = NULL;
	taille = 0;

	while (TRUE){
		printf("%s", PROMPT);
		fflush(stdout);
		if (getline(&line, &taille, stdin) == -1)
			break ;
		retirer_newline(line);
		if (line[0] == '\0')
			continue ;
		tokens = tokeniser(line);
		if (tokens == NULL)
			continue ;
		cmds = construire_commandes(tokens);
		free_tokens(tokens);
		if (cmds == NULL)
			continue ;
		expandre_pipeline(cmds, shell.env);
		executer(cmds, &shell);
		free_commands(cmds);
	}
    
	free(line);
	liberer_tableau(shell.env);
	printf("\n");
	return (shell.sortie_derniere_commande);
}