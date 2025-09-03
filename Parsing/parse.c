/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 18:31:27 by thkumara          #+#    #+#             */
/*   Updated: 2025/09/03 18:35:59 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "libft.h"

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
        if (ft_strcmp(p, g_rules[i].key) == 0)
			return g_rules[i];
	}
    t_rule empty = {0};
    return empty;
}
void strip_newline(char *s) 
{
    char *nl = ft_strchr(s, '\n');
    if (nl) *nl = '\0';
}

t_payload parse_scene_file(const char *filename, t_scene *s, t_camera *c)
{
	t_payload payload = {0};
	bool flag;

	char buffer[MAX_LINE_LEN] = {0};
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
		strip_newline(buffer);
		if (buffer[0] == '\0')
            continue;
        parser.current_token = 0;
        parser.token_count = 0;
		flag = tokenize_line(buffer, &parser, line_num);
		if (!flag)
			continue;
		// Debug: Print tokens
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
		if (flag == 0)
			break;
		rule = get_rule(parser.tokens[0].raw);
		if (!rule.fn)
		{
			error_exit("Invalid scene file provided.");
			continue;
		}
		if (payload.thing_count >= MAX_THINGS)
            error_exit("Too many scene objects");
		payload.things[payload.thing_count++] = rule.fn(&parser);
	ft_memset(buffer, 0, sizeof(buffer));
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

