/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 18:40:41 by thkumara          #+#    #+#             */
/*   Updated: 2025/09/01 16:09:08 by thkumara         ###   ########.fr       */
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
        return TOKEN_COLOR;
	if (strchr(s, '.'))
		return TOKEN_FLOAT;
    if (isdigit(*s) || *s == '-' || *s == '+')
        return TOKEN_INTEGER;
    return TOKEN_UNKNOWN;
}
static enum e_token_type classify_sphere_token(const char *identifier, int token_index, enum e_token_type base_type)
{
    if (strcmp(identifier, "sp") == 0)
    {
        if (token_index == 1) return TOKEN_LOCATION;
        if (token_index == 2) return TOKEN_RADIUS;
        if (token_index == 3) return TOKEN_COLOR;
    }
    return base_type;
}

static enum e_token_type classify_camera_token(const char *identifier, int token_index, enum e_token_type base_type)
{
    if (strcmp(identifier, "C") == 0)
    {
        if (token_index == 1) return TOKEN_LOCATION;
        if (token_index == 2) return TOKEN_DIRECTION;
        if (token_index == 3) return TOKEN_FOV;
    }
    return base_type;
}
// --- tokenize line into parser struct ---
bool tokenize_line(char *line, t_parser *p, int line_no)
{
    char *ptr = line;
    int col = 0;

    p->token_count = 0;
    while (*ptr && p->token_count < MAX_TOKENS)
    {
        // Skip whitespace
        while (*ptr == ' ' || *ptr == '\t')
        {
            ptr++;
            col++;
        }
        if (*ptr == '\0')
            break;

        // Start of token
        char *start = ptr;
        int start_col = col;

        while (*ptr && *ptr != ' ' && *ptr != '\t')
        {
            ptr++;
            col++;
        }

        if (*ptr) // null terminate token
            *ptr++ = '\0';

        // Fill token struct
        t_token *token = &p->tokens[p->token_count++];
        token->raw = start;
        token->value = start;
        token->line = line_no;
        token->col = start_col;
        token->type = classify_token(start);
		token->type = classify_camera_token(p->tokens[0].raw, p->token_count - 1, token->type);
        token->type = classify_sphere_token(p->tokens[0].raw, p->token_count - 1, token->type);
        if (strcmp(p->tokens[0].raw, "sp") == 0)
        {
            token->val.num.num.flt= atof(token->raw);
            printf("Debug: Parsed radius value: %f, token raw is %s\n", token->val.num.num.flt, token->raw);
        }
    }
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



// bool	lex_num(char **line, t_parser *p)
// {
// 	t_num values[MAX_ATOMVALS] = {0};
// 	int idx = 0;
// 	t_token t;

// 	printf("Lexing number from line: '%s'\n", *line);
// 	if (line == NULL || *line == NULL || **line == 0)
// 		return false;

// 	// Skip alphabetic characters at the start of the line
// 	while (**line && isalpha(**line)) 
// 	{
// 		(*line)++;
// 	}

// 	// Parse the first numeric value
// 	if (idx >= MAX_ATOMVALS) {
// 		error_exit("Exceeded maximum allowed numeric values in lex_num");
// 	}
// 	values[idx++] = get_atomic_num(line, p);

// 	// Parse comma-separated values
// 	while (**line == ',') 
// 	{
// 		(*line)++;
// 		if (idx >= MAX_ATOMVALS) {
// 			error_exit("Exceeded maximum allowed numeric values in lex_num");
// 		}
// 		values[idx++] = get_atomic_num(line, p);
// 	}

// 	// Validate the number of extracted values
// 	if (!(idx == 1 || idx == 3))
// 		error_exit("Invalid number of numeric values in lex_num");

// 	// Build and store the token
// 	printf("Before build_token: token_count=%d\n", p->token_count);
// 	t = build_token(values, idx, p);
// 	printf("After build_token: token_count=%d\n", p->token_count);
// 	return true;
// }

// t_num	get_num(t_num value, t_token *tok)
// {
// 	if (value.type == INTEGER)
// 	{
// 		tok->type = TOKEN_INTEGER;
// 		return (value);
// 	}
// 	else if (value.type == FLOAT)
// 	{	
// 		tok->type = TOKEN_FLOAT;
// 		return (value);
// 	}
// 	return (value);
// }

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
// t_token build_token(t_num values[], int idx, t_parser *p)
// {
// 	t_token tok = {0};

// 	// printf("Building token with idx=%d\n", idx);
// 	// printf("Current token count: %d\n", p->token_count);
// 	if (p == NULL)
// 		error_exit("Parser is NULL in build_token");

// 	if (idx == 1) {
// 		tok.val.num = get_num(values[0], &tok);
// 		tok.type = TOKEN_NULL;
// 	}
// 	else if (idx == 3) {
// 		tok.val.triplet[0] = get_num(values[0], &tok);
// 		tok.val.triplet[1] = get_num(values[1], &tok);
// 		tok.val.triplet[2] = get_num(values[2], &tok);
// 		tok.type = TOKEN_TRIPLE;
// 	}
// 	else {
// 		error_exit("Unsupported idx in build_token");
// 	}

// 	if (p->token_count >= MAX_TOKENS) {
// 		error_exit("Exceeded maximum token count in build_token");
// 	} else {
// 		p->tokens[p->token_count++] = tok;
// 	}

// 	return tok;
// }


// builds new t_num
// t_num	get_atomic_num(char **line, t_parser *p)
// {
// 	char buf[MAX_NUMARS] = {0};
// 	t_num num = {0};
// 	int idx = 0;

// 	// Skip any leading spaces or delimiters
//     while (**line && (isspace(**line) || **line == ',')) {
//         printf("Skipping delimiter: '%c'\n", **line);
//         (*line)++;
//     }

//     // Parse numeric characters
//     while (**line && (isdigit(**line) || **line == '.')) {
//         if (idx >= MAX_NUMARS - 1) {
//             error_exit("Buffer overflow in get_atomic_num");
//         }
//         buf[idx++] = **line;
//         (*line)++;
//     }

//     // Null-terminate the buffer
//     buf[idx] = '\0';

//     // Determine if the number is a float or integer
//     if (strchr(buf, '.')) {
//         num.type = FLOAT;
//         num.num.flt = atof(buf);
//         printf("Parsed float: %f\n", num.num.flt);
//     } else {
//         num.type = INTEGER;
//         num.num.integer = atoi(buf);
//         printf("Parsed integer: %d\n", num.num.integer);
//     }

//     // Debug: Print remaining line
//     printf("Remaining line after parsing: '%s'\n", *line);

//     // Ensure the pointer is correctly positioned for the next token
//     printf("Pointer positioned at: '%s'\n", *line);

//     return num;
// }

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
