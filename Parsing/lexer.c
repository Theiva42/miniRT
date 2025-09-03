/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 18:40:41 by thkumara          #+#    #+#             */
/*   Updated: 2025/09/03 16:04:20 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static enum e_token_type classify_token(const char *s)
{
	if (!s || *s == '\0')
        return TOKEN_UNKNOWN;
    if (strcmp(s, "A") == 0 || strcmp(s, "C") == 0 || strcmp(s, "L") == 0 || strcmp(s, "sp") == 0 || strcmp(s, "pl") == 0 || strcmp(s, "cy") == 0)
        return TOKEN_IDENTIFIER;
    if (strchr(s, ','))
        return TOKEN_TRIPLE;
	if (strchr(s, '.'))
		return TOKEN_FLOAT;
    if (isdigit(*s) || *s == '-' || *s == '+')
        return TOKEN_INTEGER;
    return TOKEN_UNKNOWN;
}
static enum e_token_type classify_each_token (const char *identifier, int token_index, enum e_token_type base_type)
{
    if (strcmp(identifier, "A") == 0)
    {
        if (token_index == 1) return TOKEN_INTENSITY;
        if (token_index == 2) return TOKEN_COLOR;
    }
    if (strcmp(identifier, "C") == 0)
    {
        if (token_index == 1) return TOKEN_LOCATION;
        if (token_index == 2) return TOKEN_DIRECTION;
        if (token_index == 3) return TOKEN_FOV;
    }        
    if (strcmp(identifier, "L") == 0)
    {
        if (token_index == 1) return TOKEN_LOCATION;
        if (token_index == 2) return TOKEN_INTENSITY;
        if (token_index == 3) return TOKEN_COLOR;
    }
    if (strcmp(identifier, "pl") == 0)
    {
        if (token_index == 1) return TOKEN_LOCATION;
        if (token_index == 2) return TOKEN_DIRECTION;
        if (token_index == 3) return TOKEN_COLOR;
    }
    if (strcmp(identifier, "sp") == 0)
    {
        if (token_index == 1) return TOKEN_LOCATION;
        if (token_index == 2) return TOKEN_RADIUS;
        if (token_index == 3) return TOKEN_COLOR;
    }
    if (strcmp(identifier, "cy") == 0)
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
    
    while (*ptr && (*ptr == ' ' || *ptr == '\t'))
        {
            ptr++;
            col++;
        }
        if (!*ptr)
            return false; // empty or whitespace-only line
        t_token *id_token = &p->tokens[p->token_count++];
        id_token->raw = ptr;
        int start_col = col;
        while (*ptr && *ptr != ' ' && *ptr != '\t')
        {
            ptr++;
            col++;
        }
        if (*ptr) // null terminate token
            *ptr++ = '\0';
       id_token->value = id_token->raw;
        id_token->line = line_no;
        id_token->col = start_col;
        id_token->type = classify_token(id_token->raw);
		id_token->type = classify_each_token(p->tokens[0].raw, p->token_count - 1, id_token->type);
        if (strcmp(p->tokens[0].raw, "sp") == 0)
        {
            id_token->val.num.num.flt= atof(id_token->raw);
        }
     while (*ptr)
    {
        while (*ptr && (*ptr == ' ' || *ptr == '\t'))
        {
            ptr++;
            col++;
        }
        if (!*ptr)
            break;
        if (!lex_num(&ptr, p, line_no, start_col))
                break;
    }
    *ptr = '\0'; // null terminate line
    p->total_tokens = p->token_count;
    return (p->token_count > 0);
}
// t_parser tokenize_line(char *line, t_token *tokens[MAX_TOKENS])
// {
// 	int i = 0;
// 	t_parser parser = {0};

// 	printf("Tokenizing line: '%s'\n", line);
// 	if (!sc(&line))
// 			return parser;
// 	//thing_id(&line, &parser);
// 	while (*line && i < MAX_TOKENS)
// 	{
// 		if (!sc(&line)) 
// 			return parser;
// 		if (!lex_num(&line, &parser))
// 			return parser;
// 		i++;
// 		line++;
// 	}
// 	//printf("Parser value: token_count=%d\n", parser.token_count);
// 	return parser;
// }



bool lex_num(char **line, t_parser *p, int line_no, int start_col)
{
    t_num values[3] = {0};
    int idx = 0;
    t_token t;

    if (!line || !*line || !**line)
        return false;

    // while (**line && isalpha(**line))
    //     (*line)++;
    
    while (**line && isspace(**line))
        (*line)++;
    char *start_pos = *line;
    // if (!isdigit(**line) && **line != '-' && **line != '+')
    //     error_exit("Expected a number in lex_num");
    values[idx++] = get_atomic_num(line, p);
    while (**line == ',' && idx < 3) {
        (*line)++;
        while (**line && isspace(**line))
            (*line)++;
        // if (!isdigit(**line) && **line != '-' && **line != '+')
        //     error_exit("Expected a number after comma in lex_num");
        values[idx++] = get_atomic_num(line, p);
    }    
    if (!(idx == 1 || idx == 3))
        error_exit("Invalid number of numeric values in lex_num");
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

// t_token	build_token(t_num values[], int idx, t_parser *p) //might error
// {
// 	t_token tok = {0};
// 	t_num num;
	
// 	if (1 == idx)
// 		tok.val.num = get_num(values[0], &tok);
// 	else if (3 == idx)
// 	{
// 		tok.val.triplet[0] = get_num(values[0], &tok);
// 		tok.val.triplet[1] = get_num(values[1], &tok);
// 		tok.val.triplet[2] = get_num(values[2], &tok);
// 		tok.type = TOKEN_TRIPLE;
// 	}
	
// 	// Add the created token to the parser
// 	if (p->token_count < MAX_TOKENS) {
// 		p->tokens[p->token_count] = tok;
// 		p->token_count++;
// 	} else {
// 		error_exit("Exceeded maximum token count in build_token");
// 	}
// 	printf("Token built: type=%d, count=%d value=%c\n", tok.type, p->token_count, tok.val.num);
	
// 	return (tok);
// }
t_token build_token(t_num values[], int idx, t_parser *p, char *raw_str)
{
	t_token tok = {0};
    tok.raw = raw_str;
    tok.value = raw_str;

    // Debug: Validate parser
    if (p == NULL) {
        error_exit("Parser is NULL in build_token");
    }

    // Debug: Print token count before building
    //printf("Building token with idx=%d, current token_count=%d\n", idx, p->token_count);

	if (idx == 1) {
		tok.val.num = get_num(values[0], &tok);
		tok.type = TOKEN_SINGLE;
	} else if (idx == 3) {
        // Assign triplet values
        int i = 0;
        while(i < 3)
        {
            tok.val.triplet[i] = values[i];
            // if (values[i].num.integer)
            //     tok.val.triplet[i] = values[i].num.integer;
            // if (values[i].num.flt)
            //     tok.val.triplet[i].num.flt = values[i].num.flt;
            i++;
        }
        tok.type = TOKEN_TRIPLE;
        printf("Triplet token: ");
        for (int i = 0; i < 3; i++) {
            if (tok.val.triplet[i].type == FLOAT)
                printf("%f ", tok.val.triplet[i].num.flt);
            else
                printf("%d ", tok.val.triplet[i].num.integer);
        }
        printf("\n");
    } else {
        error_exit("Unsupported idx in build_token");
    }

    // Debug: Check token count bounds
    if (p->token_count >= MAX_TOKENS) {
        error_exit("Exceeded maximum token count in build_token");
    }

    //Add the created token to the parser
    // p->tokens[p->token_count] = tok;

    // p->token_count++;

 
    return tok;
}


t_num	get_atomic_num(char **line, t_parser *p)
{
	char buf[MAX_NUMARS] = {0};
	t_num num = {0};
	int idx = 0;

	while (**line && (isspace(**line) || **line == ',')) 
    {
        printf("Skipping delimiter: '%c'\n", **line);
        (*line)++;
    }
    while (**line && (isdigit(**line) || **line == '.' || **line == '-' || **line == '+')) {
        if (idx >= MAX_NUMARS - 1) {
            error_exit("Buffer overflow in get_atomic_num");
        }
        buf[idx++] = **line;
        (*line)++;
    }
    buf[idx] = '\0';

    if (strlen(buf) == 0) {
        error_exit("Failed to parse a valid number in get_atomic_num");
    }

    if (strchr(buf, '.')) {
        num.type = FLOAT;
        num.num.flt = atof(buf);
    } else {
        num.type = INTEGER;
        num.num.integer = atoi(buf);
    }
    return num;
}

// skip whitespace, false if at end
// bool sc(char **line)
// {
// 	if (line == NULL || *line == NULL)
// 		return false;
// 	while (**line == ' ' || **line == '\t')
// 		*line++;
// 	if (**line == '\0')
// 		return false;
// 	return true;
// }
