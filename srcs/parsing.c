/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thlibers <thlibers@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 14:18:25 by thlibers          #+#    #+#             */
/*   Updated: 2025/12/02 15:22:46 by thlibers         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

int	open_infile(char *filename)
{
	int	fd;

	if (!filename)
		return (0);
	fd = open(filename, O_RDONLY);
	if (fd == -1)
		print_error("wrong filename");
	return (fd);
}

int	open_outfile(char *filename)
{
	int	fd;

	if (!filename)
		return (0);
	fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
		print_error(filename);
	return (fd);
}

char	**parse_command(char *cmd_str)
{
	char	**arguments;
	char	*trimmed;

	if (!cmd_str || !*cmd_str)
		return (NULL);
	trimmed = ft_strtrim(cmd_str, " \t\n");
	if (!trimmed)
		return (NULL);
	arguments = ft_split(trimmed, ' ');
	free(trimmed);
	if (!arguments)
		return (NULL);
	if (!arguments[0] || !arguments[0][0])
	{
		free_array(arguments);
		return (NULL);
	}
	return (arguments);
}

int	parse_args(int ac, char **av, t_pipex *pipex)
{
	if (ac != 5)
		return (0);
	ft_memset(pipex, 0, sizeof(t_pipex));
	pipex->infile_fd = open_infile(av[1]);
	if (pipex->infile_fd == -1)
		return (0);
	pipex->outfile_fd = open_outfile(av[4]);
	if (pipex->outfile_fd == -1)
		return (close(pipex->infile_fd), 0);
	pipex->cmd1_args = parse_command(av[2]);
	if (!pipex->cmd1_args)
	{
		close(pipex->infile_fd);
		close(pipex->outfile_fd);
		return (0);
	}
	pipex->cmd2_args = parse_command(av[3]);
	if (!pipex->cmd2_args)
	{
		close(pipex->infile_fd);
		close(pipex->outfile_fd);
		free_array(pipex->cmd1_args);
		return (0);
	}
	return (1);
}

