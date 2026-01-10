/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lex.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexafer <alexafer@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 09:06:34 by alexafer          #+#    #+#             */
/*   Updated: 2026/01/10 09:15:07 by alexafer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_LEX_H
# define FT_LEX_H

# include "../libft/libft.h"
# include "get_next_line.h"
# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <fcntl.h>

typedef unsigned char	uint8_t;
typedef unsigned short	uint16_t;
typedef unsigned int	uint32_t;

# define SET_N_OP(op) (op |= (1 << 0))
# define SET_T_OP(op) (op |= (1 << 1))
# define SET_V_OP(op) (op |= (1 << 2))
# define SET_F_OP(op) (op |= (1 << 3))
# define SET_I_OP(op) (op |= (1 << 4))

# define CLR_N_OP(op) (op &= ~(1 << 0))
# define CLR_T_OP(op) (op &= ~(1 << 1))
# define CLR_V_OP(op) (op &= ~(1 << 2))
# define CLR_F_OP(op) (op &= ~(1 << 3))
# define CLR_I_OP(op) (op &= ~(1 << 4))

# define GET_N_OP(op) (op & (1 << 0))
# define GET_T_OP(op) (op & (1 << 1))
# define GET_V_OP(op) (op & (1 << 2))
# define GET_F_OP(op) (op & (1 << 3))
# define GET_I_OP(op) (op & (1 << 4))

typedef struct s_sub_str
{
	char	*name;
	char	*substitue;
}	t_sub_str;

typedef struct s_def
{
	t_list	*sub_str;
}	t_def;

typedef struct s_lex
{
	t_def	*definitions;
	t_list	*files;
	int		line;
	int		mode;
	uint8_t	options;
}	t_lex;

void	parse_definitions(t_lex *lex, char *line);

#endif
