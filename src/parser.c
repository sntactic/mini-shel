#include "minishell.h"

static Commande	*nouvelle_commande(void){
	Commande	*cmd;

	cmd = malloc(sizeof(Commande));
	if (cmd == NULL)
		return (NULL);
	cmd->args = malloc(sizeof(char *));
	if (cmd->args == NULL){
		free(cmd);
		return (NULL);
	}
	cmd->args[0] = NULL;
	cmd->fichier_entree = NULL;
	cmd->fichier_sortie = NULL;
	cmd->append = FALSE;
	cmd->suivant = NULL;
	return (cmd);
}

static int compter_args(char **args){
	int	i;

	i = 0;
	while (args[i] != NULL)
		i++;
	return (i);
}

static int ajouter_arg(Commande *cmd, const char *valeur){
	char	**nouveau;
	int		n;
	int		i;

	n = compter_args(cmd->args);
	nouveau = malloc(sizeof(char *) * (n + 2));
	if (nouveau == NULL)
		return (FALSE);
	i = 0;
	while (i < n){
		nouveau[i] = cmd->args[i];
		i++;
	}
	nouveau[n] = dupliquer_str(valeur);
	nouveau[n + 1] = NULL;
	free(cmd->args);
	cmd->args = nouveau;
	return (TRUE);
}

static void	ajouter_commande(Commande **head, Commande **tail, Commande *nouvelle){
	if (*head == NULL){
		*head = nouvelle;
		*tail = nouvelle;
	}
	else{
		(*tail)->suivant = nouvelle;
		*tail = nouvelle;
	}
}

static void	assigner_redirection(Commande *cmd, TokenType type, const char *nom){
	if (type == REDIRECTION_ENTREE)
		cmd->fichier_entree = dupliquer_str(nom);
	else if (type == REDIRECTION_SORTIE){
		cmd->fichier_sortie = dupliquer_str(nom);
		cmd->append = FALSE;
	}
	else if (type == REDIRECTION_AJOUT){
		cmd->fichier_sortie = dupliquer_str(nom);
		cmd->append = TRUE;
	}
}

Commande *construire_commandes(const Token *tokens){
	Commande	*head;
	Commande	*tail;
	Commande	*courante;
	TokenType	type;

	head = NULL;
	tail = NULL;
	courante = nouvelle_commande();

	if (courante == NULL)
		return (NULL);

	while (tokens != NULL){
		if (tokens->type == MOT || tokens->type == VARIABLE_ENV){
			ajouter_arg(courante, tokens->valeur);
			tokens = tokens->suivant;
		}
		else if (tokens->type == PIPE){
			ajouter_commande(&head, &tail, courante);
			courante = nouvelle_commande();
			if (courante == NULL)
				return (head);
			tokens = tokens->suivant;
		}
		else{
			type = tokens->type;
			tokens = tokens->suivant;
			if (tokens == NULL || (tokens->type != MOT && tokens->type != VARIABLE_ENV)){
				afficher_erreur("syntax error", "fichier attendu apres redirection");
				ajouter_commande(&head, &tail, courante);
				free_commands(head);
				return (NULL);
			}
			assigner_redirection(courante, type, tokens->valeur);
			tokens = tokens->suivant;
		}
	}
	ajouter_commande(&head, &tail, courante);
	return (head);
}

void free_commands(Commande *cmds){
	Commande *tmp;

	while (cmds != NULL){
		tmp = cmds->suivant;
		liberer_tableau(cmds->args);
		free(cmds->fichier_entree);
		free(cmds->fichier_sortie);
		free(cmds);
		cmds = tmp;
	}
}