#include "minishell.h"

static Token *remplir_token(TokenType type, const char *valeur){
	Token	*token;
	token = malloc(sizeof(Token));

	if (token == NULL)
		return (NULL);

	token->type = type;
	token->valeur = dupliquer_str(valeur);

	if (token->valeur == NULL){
		free(token);
		return (NULL);
	}

	token->suivant = NULL;
	return (token);
}

static void	ajouter_a_la_liste(Token **head, Token **tail, Token *nouveau){
	if (*head == NULL){
		*head = nouveau;
		*tail = nouveau;
	}
	else{
		(*tail)->suivant = nouveau;
		*tail = nouveau;
	}
}

static int longueur_mot(const char *line, int i){
	int	debut;

	debut = i;
	while (line[i] != '\0' && line[i] != ' ' && line[i] != '|'
		&& line[i] != '<' && line[i] != '>')
		i++;
	return (i - debut);
}

static int creer_token(Token **head, Token **tail, const char *line, int i){
	Token	*nouveau;
	char	*valeur;
	int		len;

	if (line[i] == '|'){
		nouveau = remplir_token(PIPE, "|");
		i++;
	}
	else if (line[i] == '>' && line[i + 1] == '>'){
		nouveau = remplir_token(REDIRECTION_AJOUT, ">>");
		i += 2;
	}
	else if (line[i] == '>'){
		nouveau = remplir_token(REDIRECTION_SORTIE, ">");
		i++;
	}
	else if (line[i] == '<'){
		nouveau = remplir_token(REDIRECTION_ENTREE, "<");
		i++;
	}
	else{
		len = longueur_mot(line, i);
		valeur = malloc(len + 1);

		if (valeur == NULL)
			return (i + len);

		memcpy(valeur, line + i, len);
		valeur[len] = '\0';

		if (valeur[0] == '$')
			nouveau = remplir_token(VARIABLE_ENV, valeur);
		else
			nouveau = remplir_token(MOT, valeur);

		free(valeur);
		i += len;
	}

	if (nouveau != NULL)
		ajouter_a_la_liste(head, tail, nouveau);
        
	return (i);
}

Token *tokeniser(const char *line){
	Token	*head;
	Token	*tail;
	int		i;

	head = NULL;
	tail = NULL;
	i = 0;
	while (line[i] != '\0'){
		if (line[i] == ' ')
			i++;
		else
			i = creer_token(&head, &tail, line, i);
	}
	return (head);
}

void free_tokens(Token *tokens){
	Token	*tmp;

	while (tokens != NULL){
		tmp = tokens->suivant;
		free(tokens->valeur);
		free(tokens);
		tokens = tmp;
	}
}