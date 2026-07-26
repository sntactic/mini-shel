#include "minishell.h"

char *dupliquer_str(const char *s){
	char	*copie;
	size_t	len;
	size_t	i;

	len = strlen(s);
	copie = malloc(len + 1);

	if (copie == NULL)
		return (NULL);

	i = 0;
	while (i < len){
		copie[i] = s[i];
		i++;
	}
	copie[len] = '\0';

	return (copie);
}

void liberer_tableau(char **arr){
	int	i;

	if (arr == NULL)
		return ;

	i = 0;
	while (arr[i] != NULL){
		free(arr[i]);
		i++;
	}

	free(arr);
}

char *traduire_erreur(int code){
	if (code == ENOENT)
		return ("fichier ou repertoire introuvable");
	if (code == EACCES)
		return ("permission refusee");
	if (code == ENOTDIR)
		return ("n'est pas un repertoire");
	if (code == EISDIR)
		return ("est un repertoire");
	if (code == ENOMEM)
		return ("memoire insuffisante");
	if (code == EEXIST)
		return ("le fichier existe deja");

	return (strerror(code));
}

void afficher_erreur_commande(const char *cmd_name, int code){
	if (code == ENOENT)
		fprintf(stderr, "kha_shell: %s: commande introuvable\n", cmd_name);
	else if (code == EACCES)
		fprintf(stderr, "kha_shell: %s: permission refusee\n", cmd_name);
	else
		fprintf(stderr, "kha_shell: %s: %s\n", cmd_name, traduire_erreur(code));
}

void afficher_erreur(const char *context, const char *msg){
	fprintf(stderr, "kha_shell: %s: %s\n", context, msg);
}

int	compter_mots(const char *line){
	int	count;
	int	in_word;
	int	i;

	count = 0;
	in_word = FALSE;

	i = 0;
	while (line[i] != '\0'){
		if (line[i] != ' ' && !in_word){
			in_word = TRUE;
			count++;
		}
		else if (line[i] == ' ')
			in_word = FALSE;
		i++;
	}
	
	return (count);
}