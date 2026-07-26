#include "minishell.h"

static KhaShell	*g_shell;

void signals_init(KhaShell *shell){
	struct sigaction	sa;

	g_shell = shell;
	sa.sa_handler = gerer_signals;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sigaction(SIGINT, &sa, NULL);
}

void gerer_signals(int sig){
	(void)sig;
	if (g_shell->pid_actuel > 0)
		kill(g_shell->pid_actuel, SIGINT);
	else{
		write(STDOUT_FILENO, "\n", 1);
		write(STDOUT_FILENO, PROMPT, strlen(PROMPT));
	}
}