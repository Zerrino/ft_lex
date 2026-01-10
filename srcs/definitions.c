/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   definitions.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexafer <alexafer@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 08:39:28 by alexafer          #+#    #+#             */
/*   Updated: 2026/01/10 10:14:11 by alexafer         ###   ########.fr       */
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

int		check_double(t_lex *lex, char *name)
{
	t_list		*lst;
	t_sub_str	*substr;

	lst = lex->definitions.sub_str;
	while (lst)
	{
		substr = lst->content;
		if (ft_strcmp(substr->name, name) == 0)
			return (1);
		lst = lst->next;
	}
	return (0);
}

void	parse_definitions(t_lex *lex, char *line)
{
	char		*cpy[2];
	t_list		*lst;
	t_sub_str	tmp;
	t_sub_str	*substr;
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
	if (check_double(lex, tmp.name))
	{
		fprintf(stderr, "<stdin>:%d name defined twice\n", lex->line);
		return ;
	}
	substr = (t_sub_str	*)malloc(sizeof(t_sub_str) * 1);
	if (!substr)
		return ;
	cpy[0] = ft_strdup(tmp.name);
	if (!cpy[0])
		return ;
	cpy[1] = ft_strdup(tmp.substitue);
	if (!cpy[1])
		return ;
	substr->name = cpy[0];
	substr->substitue = cpy[1];

	lst = ft_lstnew((void *)substr);
	if (!lst)
		return ;
	ft_lstadd_front(&lex->definitions.sub_str, lst);
}
