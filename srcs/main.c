/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexafer <alexafer@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 09:06:22 by alexafer          #+#    #+#             */
/*   Updated: 2026/01/10 09:13:33 by alexafer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_lex.h"

void	parse_lex(t_lex *lex, char *line)
{
	if (!line)
		return ;
	printf("line : %s", line);
	switch (lex->mode)
	{
		case 0:
			printf("Mode : Definitions\n");
			parse_definitions(lex, line);
			break;
		case 1:
			printf("Mode : Rules\n");
			break;
		case 2:
			printf("Mode : UserSubroutines\n");
			break;
		default:
			break;
	}
}

int	get_args(int argc, char **argv, t_lex *lex)
{
	char	*line;
	int	fd;
	int	i;

	line = 0;
	i = 0;
	if (argc == 1)
	{
		SET_I_OP(lex->options);
		goto	stdin;
	}
	i = 1;
	while (i < argc)
	{
		if ((ft_strlen(argv[i]) == 1 && argv[i][0] == '-') ||
			argv[i][0] != '-')
		{
		stdin:
			fd = 0;
			if (argv[i][0] != '-' && argc != 1)
				fd = open(argv[i], O_RDONLY);
			if (fd < 0)
			{
				fprintf(stderr, "%s: can't open %s\n", argv[0], argv[i]);
				get_next_line(-1);
				goto error;
			}
			line = get_next_line(fd);
			while (line)
			{
				lex->line++;
				parse_lex(lex, line);
				free(line);
				line = get_next_line(fd);
			}
			if (argc == 1)
				goto end;
		}
		else if (argv[i][0] == '-')
		{
			if (ft_strchr(argv[i], 'n'))
				SET_N_OP(lex->options);
			if (ft_strchr(argv[i], 't'))
				SET_T_OP(lex->options);
			if (ft_strchr(argv[i], 'v'))
				SET_V_OP(lex->options);
		}
		i++;
	}

	end:
	get_next_line(-1);
	return (0);
	error:
	get_next_line(-1);
	return (1);
}

int	main(int argc, char **argv)
{
	t_lex	lex;

	ft_bzero(&lex, sizeof(t_lex));
	if (get_args(argc, argv, &lex))
		goto error;

	printf("Hello world.\n");
	return (0);
error:
	return (1);
}
