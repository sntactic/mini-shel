#include "minishell.h"

char *resoudre_venv(const char *token, char **env){
	int		i;
	size_t	len;

	if (token[0] != '$' || token[1] == '\0')
		return (dupliquer_str(token));
	len = strlen(token + 1);
	i = 0;

	while (env[i] != NULL){
		if (strncmp(env[i], token + 1, len) == 0 && env[i][len] == '=')
			return (dupliquer_str(env[i] + len + 1));
		i++;
	}
	return (dupliquer_str(""));
}

void remplacer_venv(Commande *cmd, char **env){
	int		i;
	char	*resolu;

	i = 0;
	while (cmd->args[i] != NULL){
		resolu = resoudre_venv(cmd->args[i], env);
		free(cmd->args[i]);
		cmd->args[i] = resolu;
		i++;
	}
}