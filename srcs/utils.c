/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thlibers <thlibers@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 14:22:25 by thlibers          #+#    #+#             */
/*   Updated: 2025/12/02 14:53:42 by thlibers         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

void	print_error(char *message)
{
	ft_putstr_fd("Error\n", 2);
	ft_putstr_fd(message, 2);
	ft_putchar_fd('\n', 2);
	exit(0);
}

void	free_array(char **array)
{
	int	i;

	if (!array)
		return ;
	i = 0;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}

static void	free_argsnpath(t_pipex *pipex)
{
	if (pipex->cmd1_args)
	{
		free_array(pipex->cmd1_args);
		pipex->cmd1_args = NULL;
	}
	if (pipex->cmd2_args)
	{
		free_array(pipex->cmd2_args);
		pipex->cmd2_args = NULL;
	}
	if (pipex->cmd1_path)
	{
		free(pipex->cmd1_path);
		pipex->cmd1_path = NULL;
	}
	if (pipex->cmd2_path)
	{
		free(pipex->cmd2_path);
		pipex->cmd2_path = NULL;
	}
}

void	cleanup_pipex(t_pipex *pipex)
{
	if (!pipex)
		return ;
	if (pipex->infile_fd > 2)
	{
		close(pipex->infile_fd);
		pipex->infile_fd = -1;
	}
	if (pipex->outfile_fd > 2)
	{
		close(pipex->outfile_fd);
		pipex->outfile_fd = -1;
	}
	if (pipex->pipe_fd[0] > 2)
	{
		close(pipex->pipe_fd[0]);
		pipex->pipe_fd[0] = -1;
	}
	if (pipex->pipe_fd[1] > 2)
	{
		close(pipex->pipe_fd[1]);
		pipex->pipe_fd[1] = -1;
	}
	free_argsnpath(pipex);
	pipex->envp = NULL;
}
