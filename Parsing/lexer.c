/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 18:40:41 by thkumara          #+#    #+#             */
/*   Updated: 2025/09/03 18:54:51 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "libft.h"

static enum e_token_type classify_token(const char *s)
{
	if (!s || *s == '\0')
        return TOKEN_UNKNOWN;
    if (ft_strcmp(s, "A") == 0 || ft_strcmp(s, "C") == 0 || ft_strcmp(s, "L") == 0 || ft_strcmp(s, "sp") == 0 || ft_strcmp(s, "pl") == 0 || ft_strcmp(s, "cy") == 0)
        return TOKEN_IDENTIFIER;
    if (ft_strchr(s, ','))
        return TOKEN_TRIPLE;
	if (ft_strchr(s, '.'))
		return TOKEN_FLOAT;
    if (ft_isdigit(*s) || *s == '-' || *s == '+')
        return TOKEN_INTEGER;
    return TOKEN_UNKNOWN;
}
static enum e_token_type classify_each_token (const char *identifier, int token_index, enum e_token_type base_type)
{
    if (ft_strcmp(identifier, "A") == 0)
    {
        if (token_index == 1) return TOKEN_INTENSITY;
        if (token_index == 2) return TOKEN_COLOR;
    }
    if (ft_strcmp(identifier, "C") == 0)
    {
        if (token_index == 1) return TOKEN_LOCATION;
        if (token_index == 2) return TOKEN_DIRECTION;
        if (token_index == 3) return TOKEN_FOV;
    }        
    if (ft_strcmp(identifier, "L") == 0)
    {
        if (token_index == 1) return TOKEN_LOCATION;
        if (token_index == 2) return TOKEN_INTENSITY;
        if (token_index == 3) return TOKEN_COLOR;
    }
    if (ft_strcmp(identifier, "pl") == 0)
    {
        if (token_index == 1) return TOKEN_LOCATION;
        if (token_index == 2) return TOKEN_DIRECTION;
        if (token_index == 3) return TOKEN_COLOR;
    }
    if (ft_strcmp(identifier, "sp") == 0)
    {
        if (token_index == 1) return TOKEN_LOCATION;
        if (token_index == 2) return TOKEN_RADIUS;
        if (token_index == 3) return TOKEN_COLOR;
    }
    if (ft_strcmp(identifier, "cy") == 0)
    {
        if (token_index == 1) return TOKEN_LOCATION;
        if (token_index == 2) return TOKEN_DIRECTION;
        if (token_index == 3) return TOKEN_DIAMETER;
        if (token_index == 4) return TOKEN_HEIGHT;
        if (token_index == 5) return TOKEN_COLOR;
    }
    return base_type;
}

bool tokenize_line(char *line, t_parser *p, int line_no)
{
    char *ptr = line;
    int col = 0;
    p->token_count = 0;
    
    while (*ptr && ft_isspace(*ptr) != 0)
        {
            ptr++;
            col++;
        }
        if (!*ptr)
            return false;
        t_token *id_token = &p->tokens[p->token_count++];
        id_token->raw = ptr;
        int start_col = col;
        while (*ptr && ft_isspace(*ptr) == 0)
        {
            ptr++;
            col++;
        }
        if (*ptr)
            *ptr++ = '\0';
       id_token->value = id_token->raw;
        id_token->line = line_no;
        id_token->col = start_col;
        id_token->type = classify_token(id_token->raw);
		id_token->type = classify_each_token(p->tokens[0].raw, p->token_count - 1, id_token->type);
        if (ft_strcmp(p->tokens[0].raw, "sp") == 0)
        {
            id_token->val.num.num.flt= ft_atof(id_token->raw);
        }
     while (*ptr)
    {
        while (*ptr && ft_isspace(*ptr) != 0)
        {
            ptr++;
            col++;
        }
        if (!*ptr)
            break;
        if (!lex_num(&ptr, p, line_no, start_col))
                break;
    }
    *ptr = '\0';
    p->total_tokens = p->token_count;
    return (p->token_count > 0);
}

bool lex_num(char **line, t_parser *p, int line_no, int start_col)
{
    t_num values[3] = {0};
    int idx = 0;
    t_token t;

    if (!line || !*line || !**line)
        return false;
    while (**line && ft_isspace(**line))
        (*line)++;
    char *start_pos = *line;
    if (!ft_isdigit(**line) && **line != '-' && **line != '+')
        error_exit("Expected a number in lex_num");
    values[idx++] = get_atomic_num(line, p);
    while (**line == ',' && idx < 3) {
        (*line)++;
        while (**line && ft_isspace(**line))
            (*line)++;
        if (!ft_isdigit(**line) && **line != '-' && **line != '+')
            error_exit("Expected a number after comma in lex_num");
        values[idx++] = get_atomic_num(line, p);
    }    
    if (!(idx == 1 || idx == 3))
        error_exit("Invalid number of numeric values");
    t = build_token(values, idx, p, start_pos);
    t.line = line_no;
    t.col = start_col;
    if (p->token_count >= MAX_TOKENS)
        error_exit("Exceeded maximum token count in lex_num");
    p->tokens[p->token_count++] = t;
    return true;
} 


t_num	get_num(t_num value, t_token *tok)
{
    if (!tok)
        return (value);
	if (value.type == INTEGER)
	{
		tok->type = TOKEN_INTEGER;
		return (value);
	}
	else if (value.type == FLOAT)
	{	
		tok->type = TOKEN_FLOAT;
		return (value);
	}
	return (value);
}
t_token build_token(t_num values[], int idx, t_parser *p, char *raw_str)
{
	t_token tok = {0};
    tok.raw = raw_str;
    tok.value = raw_str;
    int i = 0;

    if (p == NULL)
        error_exit("Parser is NULL in build_token");
	if (idx == 1) 
    {
		tok.val.num = get_num(values[0], &tok);
		tok.type = TOKEN_SINGLE;
	} 
    else if (idx == 3) 
    {
        while(i < 3)
        {
            tok.val.triplet[i] = values[i];
            i++;
        }
        tok.type = TOKEN_TRIPLE;
    } 
    else
        error_exit("Unsupported idx in build_token");
    if (p->token_count >= MAX_TOKENS)
        error_exit("Exceeded maximum token count in build_token");
    return tok;
}
t_num	get_atomic_num(char **line, t_parser *p)
{
	char buf[MAX_NUMARS] = {0};
	t_num num = {0};
	int idx = 0;

	while (**line && (ft_isspace(**line) || **line == ',')) 
    {
        printf("Skipping delimiter: '%c'\n", **line);
        (*line)++;
    }
    while (**line && (ft_isdigit(**line) || **line == '.' || **line == '-' || **line == '+'))
    {
        if (idx >= MAX_NUMARS - 1)
            error_exit("Buffer overflow in get_atomic_num");
        buf[idx++] = **line;
        (*line)++;
    }
    buf[idx] = '\0';
    if (ft_strlen(buf) == 0)
        error_exit("Failed to parse a invalid number in input");
    if (ft_strchr(buf, '.'))
    {
        num.type = FLOAT;
        num.num.flt = ft_atof(buf);
    }
    else 
    {
        num.type = INTEGER;
        num.num.integer = ft_atoi(buf);
    }
    return num;
}