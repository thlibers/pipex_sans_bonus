/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thlibers <thlibers@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 14:15:32 by thlibers          #+#    #+#             */
/*   Updated: 2025/12/02 15:21:30 by thlibers         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

int	main(int ac, char **av, char **envp)
{
	t_pipex	pipex;

	if (ac != 5)
		print_error("too many/few arguments");
	if (parse_args(ac, av, &pipex) == -1)
	{
		cleanup_pipex(&pipex);
		print_error("parsing error");
	}
	pipex.envp = envp;
	execute_pipex(&pipex);
	cleanup_pipex(&pipex);
	return (0);
}
