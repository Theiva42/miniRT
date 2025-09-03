#include "parser.h"

static t_rule g_rules[] = {
	{"A",  parse_ambient},
	{"C",  parse_camera},
	{"L",  parse_light},
	{"sp", parse_sphere},
	{"pl", parse_plane},
	{"cy", parse_cylinder},
	{NULL, NULL}
};


t_rule get_rule(const char *p)
{
    for (int i = 0; g_rules[i].key; i++)
    {
        if (strcmp(p, g_rules[i].key) == 0)
			return g_rules[i];
	}
    t_rule empty = {0};
    return empty;
}
// const char *token_type_to_str(enum e_token_type t)
// {
//     switch (t) {
//         case TOKEN_NULL:        return "NULL";
//         case TOKEN_IDENTIFIER:  return "IDENTIFIER";
//         case TOKEN_INTEGER:         return "INT";
//         case TOKEN_FLOAT:       return "FLOAT";
//         case TOKEN_COLOR:       return "COLOR";
//         case TOKEN_INTENSITY:   return "INTENSITY";
//         // add other token types if needed
//         default:                return "UNKNOWN";
//     }
// }
// char *my_fgets(char *buffer, int n, FILE *stream) {
//     int i = 0;
//     int ch;

//     if (n <= 0 || buffer == NULL || stream == NULL) return NULL;

//     while (i < n - 1) {
//         ch = fgetc(stream);  // Read a single character

//         if (ch == EOF) {
//             if (i == 0) return NULL;  // No characters read
//             break;
//         }

//         buffer[i++] = (char)ch;

//         if (ch == '\n') break;  // Stop at newline
//     }

//     buffer[i] = '\0';  // Null-terminate the string
//     return buffer;
// }

void strip_newline(char *s) 
{
    char *nl = strchr(s, '\n');
    if (nl) *nl = '\0';
}

t_payload parse_scene_file(const char *filename, t_scene *s, t_camera *c)
{
	// int	fd;
	t_payload payload = {0};
	// int	flag;

	// fd = open(filename, O_RDONLY);
	// if (fd < 0)
	// 	error_exit("Failed to open .rt scene file");

	char buffer[MAX_LINE_LEN] = {0}; // max line length
	int line_num = 0;
	FILE *fp = fopen(filename, "r");

	if (!fp) 
		error_exit("Failed to open .rt scene file");
	int i = 0;
	while (fgets(buffer, sizeof(buffer), fp)) 
	{
		t_parser parser = {0};
		t_token tokens[MAX_TOKENS] = {0};
		t_rule rule;

		printf("Line: %s", buffer);
		//getchar();
		strip_newline(buffer);
		if (buffer[0] == '\0') // skip empty lines
            continue;
        parser.current_token = 0;
        parser.token_count = 0;
		bool flag = tokenize_line(buffer, &parser, line_num);
		if (!flag)
			continue;
		if (flag)
{
    printf("Tokens:\n");
    for (i = 0; i < parser.token_count; i++)
    {
        t_token t = parser.tokens[i];
        printf("  Token %d: Type=%d, Line=%d, Col=%d\n",
               i, t.type, t.line, t.col);

        if (t.type == TOKEN_SINGLE) {
            if (t.val.num.type == FLOAT)
                printf("    Value: %f (float)\n", t.val.num.num.flt);
            else
                printf("    Value: %d (int)\n", t.val.num.num.integer);
        }
        else if (t.type == TOKEN_TRIPLE) {
            printf("    Values: ");
            for (int j = 0; j < 3; j++) {
                if (t.val.triplet[j].type == FLOAT)
                    printf("%f ", t.val.triplet[j].num.flt);
                else
                    printf("%d ", t.val.triplet[j].num.integer);
            }
            printf("(triplet)\n");
        }
        else {
            printf("    Raw='%s', Value='%s'\n",
                   t.raw ? t.raw : "(null)",
                   t.value ? t.value : "(null)");
        }
    }
}
		//printf("Token count: %d, flag %d\n", parser.token_count, flag);
		if (flag == 0)
			break;
		rule = get_rule(parser.tokens[0].raw);
		if (!rule.fn)
		{
			error_exit("Error: Invalid scene file provided.");
			continue;
		}
		if (payload.thing_count >= MAX_THINGS)
            error_exit("Too many scene objects");
		payload.things[payload.thing_count++] = rule.fn(&parser);
	memset(buffer, 0, sizeof(buffer));
	line_num++;
}
	fclose(fp);
	return payload;
}

// PARSE AcTIONS
t_token init_token(int null_token)
{
	t_token token = {0};

	token.type = null_token;
	return(token);
}

t_token p_consume_advance(t_parser *p)
{
	if (p->token_count > p->current_token)
	{
		p->current_token++;
		return(p->tokens[p->current_token - 1]);	
	}
	return (init_token(TOKEN_NULL));	
}


t_token p_peek(t_parser *p)
{
    if (p->current_token >= p->total_tokens)
    {
        t_token eof = {0}; // Empty token to represent EOF
        eof.type = TOKEN_EOF; // Define TOK_EOF in your enum
        return eof;
    }
    printf("Peeking at token index: %d\n", p->current_token);
    return p->tokens[p->current_token];
}

