/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 18:40:41 by thkumara          #+#    #+#             */
/*   Updated: 2025/08/12 18:51:13 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "minirt.h"

t_parser tokenize_line(char *line, t_token *tokens[MAX_TOKENS])
{
	int i = 0;
	t_parser parser = {0};

	while (*line && i < MAX_TOKENS)
	{
		while (*line == ' ' || *line == '\t')
			line++;

		if (*line == '\0')
			break;

		tokens[i++] = line;

		while (*line && *line != ' ' && *line != '\t')
			line++;

		if (*line)
			*line++ = '\0';
	}
	parser.tokens[i] = NULL;
	return parser;
}