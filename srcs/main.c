/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexafer <alexafer@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 09:06:22 by alexafer          #+#    #+#             */
/*   Updated: 2026/01/08 10:43:53 by alexafer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_lex.h"

int	get_args(int argc, char **argv, t_lex *lex)
{
	int	fd;
	int	i;

	if (argc == 1)
	{
		SET_I_OP(lex->options);
		goto	end;
	}
	i = 1;
	while (i < argc)
	{
		if ((ft_strlen(argv[i]) == 1 && argv[i][0] == '-') ||
			argv[i][0] != '-')
		{
			fd = 0;
			if (argv[i][0] != '-')
				fd = open(argv[i], O_RDONLY);
			if (fd < 0)
			{
				fprintf(stderr, "%s: can't open %s\n", argv[0], argv[i]);
				goto error;
			}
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
	return (0);
	error:
	return (1);
}

int	main(int argc, char **argv)
{
	t_lex	lex;

	if (get_args(argc, argv, &lex))
		goto error;

	printf("Hello world.\n");
	return (0);
error:
	return (1);
}
