/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thlibers <thlibers@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 14:22:08 by thlibers          #+#    #+#             */
/*   Updated: 2025/12/02 15:53:05 by thlibers         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

static void	child_process1(t_pipex *pipex)
{
	if (dup2(pipex->infile_fd, STDIN_FILENO) == -1)
		print_error("dup2 failed for pipe read");
	if (dup2(pipex->pipe_fd[1], STDOUT_FILENO) == -1)
		print_error("dup2 failed for outfile");
	close(pipex->infile_fd);
	close(pipex->outfile_fd);
	close(pipex->pipe_fd[0]);
	close(pipex->pipe_fd[1]);
	pipex->cmd1_path = find_command_path(pipex->cmd1_args[0], pipex->envp);
	if (!pipex->cmd1_path)
	{
		ft_putstr_fd("Error\npipex: ", STDERR_FILENO);
		ft_putstr_fd(pipex->cmd1_args[0], STDERR_FILENO);
		ft_putstr_fd(": command not found\n", STDERR_FILENO);
		cleanup_pipex(pipex);
		exit(127);
	}
	if (execve(pipex->cmd1_path, pipex->cmd1_args, pipex->envp) == -1)
	{
		print_error("execve failed");
		cleanup_pipex(pipex);
		exit(126);
	}
	free(pipex->cmd1_path);
}

static void	child_process2(t_pipex *pipex)
{
	if (dup2(pipex->pipe_fd[0], STDIN_FILENO) == -1)
		print_error("dup2 failed for pipe read");
	if (dup2(pipex->outfile_fd, STDOUT_FILENO) == -1)
		print_error("dup2 failed for outfile");
	close(pipex->infile_fd);
	close(pipex->outfile_fd);
	close(pipex->pipe_fd[0]);
	close(pipex->pipe_fd[1]);
	pipex->cmd2_path = find_command_path(pipex->cmd2_args[0], pipex->envp);
	if (!pipex->cmd2_path)
	{
		ft_putstr_fd("Error\npipex: ", STDERR_FILENO);
		ft_putstr_fd(pipex->cmd2_args[0], STDERR_FILENO);
		ft_putstr_fd(": command not found\n", STDERR_FILENO);
		cleanup_pipex(pipex);
		exit(127);
	}
	if (execve(pipex->cmd2_path, pipex->cmd2_args, pipex->envp) == -1)
	{
		print_error("execve failed");
		cleanup_pipex(pipex);
		exit(126);
	}
	free(pipex->cmd2_path);
}

void	execute_pipex(t_pipex *pipex)
{
	pid_t	pid1;
	pid_t	pid2;
	int		status1;
	int		status2;

	if (pipe(pipex->pipe_fd) == -1)
		print_error("pipe creation failed");
	pid1 = fork();
	if (pid1 == -1)
		print_error("fork failed");
	if (pid1 == 0)
		child_process1(pipex);
	pid2 = fork();
	if (pid2 == -1)
		print_error("fork failed");
	if (pid2 == 0)
		child_process2(pipex);
	close(pipex->pipe_fd[0]);
	close(pipex->pipe_fd[1]);
	waitpid(pid1, &status1, 0);
	waitpid(pid2, &status2, 0);
}
