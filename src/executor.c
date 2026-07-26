#include "minishell.h"

int	gerer_redirections(Commande *cmd){
	int	fd;

	if (cmd->fichier_entree != NULL){
		fd = open(cmd->fichier_entree, O_RDONLY);
		if (fd < 0){
			afficher_erreur(cmd->fichier_entree, traduire_erreur(errno));
			return (-1);
		}
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
	if (cmd->fichier_sortie != NULL){
		if (cmd->append)
			fd = open(cmd->fichier_sortie, O_WRONLY | O_CREAT | O_APPEND, 0644);
		else
			fd = open(cmd->fichier_sortie, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd < 0){
			afficher_erreur(cmd->fichier_sortie, traduire_erreur(errno));
			return (-1);
		}

		dup2(fd, STDOUT_FILENO);
		close(fd);
	}

	return (0);
}

int	run_simple(Commande *cmd, KhaShell *shell){
	pid_t	pid;
	int		status;

	pid = fork();
	if (pid < 0){
		afficher_erreur("fork", traduire_erreur(errno));
		return (1);
	}
	if (pid == 0){
		if (gerer_redirections(cmd) == -1)
			exit(1);

		execvp(cmd->args[0], cmd->args);
		afficher_erreur_commande(cmd->args[0], errno);
		exit(127);
	}

	shell->pid_actuel = pid;
	waitpid(pid, &status, 0);

	shell->pid_actuel = -1;

	if (WIFEXITED(status))
		shell->sortie_derniere_commande = WEXITSTATUS(status);

	return (shell->sortie_derniere_commande);
}

static void	lancer_maillon(Commande *cmd, int prev_read, int fd[2]){
	if (prev_read != -1){
		dup2(prev_read, STDIN_FILENO);
		close(prev_read);
	}

	if (cmd->suivant != NULL){
		close(fd[0]);
		dup2(fd[1], STDOUT_FILENO);
		close(fd[1]);
	}

	if (gerer_redirections(cmd) == -1)
		exit(1);

	execvp(cmd->args[0], cmd->args);
	afficher_erreur_commande(cmd->args[0], errno);

	exit(127);
}

int	run_multiple(Commande *cmds, KhaShell *shell){
	int		fd[2];
	int		prev_read;
	pid_t	pid;
	pid_t	dernier_pid;
	int		status;

	prev_read = -1;
	dernier_pid = -1;
	while (cmds != NULL){
		if (cmds->suivant != NULL)
			pipe(fd);
		pid = fork();
		if (pid == 0)
			lancer_maillon(cmds, prev_read, fd);
		if (prev_read != -1)
			close(prev_read);
		if (cmds->suivant != NULL)
		{
			close(fd[1]);
			prev_read = fd[0];
		}
		dernier_pid = pid;
		cmds = cmds->suivant;
	}

	waitpid(dernier_pid, &status, 0);
	while (wait(NULL) > 0)
		;

	shell->pid_actuel = -1;

	if (WIFEXITED(status))
		shell->sortie_derniere_commande = WEXITSTATUS(status);

	return (shell->sortie_derniere_commande);
}

int	executer(Commande *cmds, KhaShell *shell){
	if (cmds == NULL || cmds->args[0] == NULL)
		return (0);
	if (is_builtin(cmds->args[0]) && cmds->suivant == NULL)
		return (executer_builtin(cmds, shell));
	if (cmds->suivant == NULL)
		return (run_simple(cmds, shell));
		
	return (run_multiple(cmds, shell));
}