#include "minishell.h"

int	is_builtin(const char *cmd_name){
	if (strcmp(cmd_name, "cd") == 0)
		return (TRUE);
	if (strcmp(cmd_name, "exit") == 0)
		return (TRUE);
	if (strcmp(cmd_name, "help") == 0)
		return (TRUE);
		
	return (FALSE);
}

int	executer_builtin(Commande *cmd, KhaShell *shell){
	if (strcmp(cmd->args[0], "cd") == 0)
		return (builtin_cd(cmd->args, shell));
	if (strcmp(cmd->args[0], "exit") == 0)
		return (builtin_exit(cmd->args, shell));
	if (strcmp(cmd->args[0], "help") == 0)
		return (builtin_help());

	return (1);
}

static char	*trouver_home(char **env){
	int	i;

	i = 0;
	while (env[i] != NULL)
	{
		if (strncmp(env[i], "HOME=", 5) == 0)
			return (env[i] + 5);
		i++;
	}

	return (NULL);
}

int	builtin_cd(char **args, KhaShell *shell){
	char	*cible;

	if (args[1] == NULL){
		cible = trouver_home(shell->env);
		if (cible == NULL)
		{
			afficher_erreur("cd", "HOME non defini");
			return (1);
		}
	}
	else
		cible = args[1];
	if (chdir(cible) != 0){
		afficher_erreur("cd", traduire_erreur(errno));
		return (1);
	}

	return (0);
}

int	builtin_exit(char **args, KhaShell *shell){
	int	code;

	if (args[1] != NULL)
		code = atoi(args[1]);
	else
		code = shell->sortie_derniere_commande;
	liberer_tableau(shell->env);
	exit(code);

	return (0);
}

int	builtin_help(void){
	printf("kha_shell - Commandes disponibles :\n");
	printf("  cd [dir]     change de repertoire\n");
	printf("  exit [code]  quitte le shell\n");
	printf("  help         affiche cette aide\n");
	printf("  Pipes: cmd1 | cmd2 | ...\n");
	printf("  Redirections: <, >, >>\n");

	return (0);
}