/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   definitions.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexafer <alexafer@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 08:39:28 by alexafer          #+#    #+#             */
/*   Updated: 2026/01/10 09:18:30 by alexafer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_lex.h"

int		ft_strlen_sub(char *str)
{
	int	i;

	i = 0;
	while (str[i] > ' ')
		i++;
	return (i);
}

void	parse_definitions(t_lex *lex, char *line)
{
	t_sub_str	tmp;
	int		len_name;
	int		len_substitue;
	int		i;

	if (line[0] == '\0' || line[0] == '\n' || line[0] == ' ')
		return ;
	if (line[0] == '%' && line[1] == '%')
	{
		lex->mode = 1;
		return ;
	}
	if (line[0] == '%')
	{
		// cmds
		return ;
	}
	len_name = ft_strlen_sub(line);
	if (len_name == 0)
	{
		fprintf(stderr, "<stdin>:%d incomplete name definition\n", lex->line);
		return ;
	}
	tmp.name = line;
	i = 0;
	while (line[len_name + i] == ' ')
		i++;
	tmp.name[len_name] = '\0';
	len_substitue = ft_strlen_sub(&line[len_name + i]);
	if (len_substitue == 0)
	{
		fprintf(stderr, "<stdin>:%d incomplete name definition\n", lex->line);
		return ;
	}
	tmp.substitue = &line[len_name + i];
	tmp.substitue[len_substitue] = '\0';
	printf("name %s, substitue %s\n", tmp.name, tmp.substitue);
}
