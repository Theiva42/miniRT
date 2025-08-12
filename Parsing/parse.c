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


t_rule get_rule(t_parser p)
{
    t_rule rule;
    int flag = 0;

    for (int i = 0; g_rules[i].key; i++)
    {
        if (p_peek(p).type == g_rules[i].key)
        {
            rule = g_rules[i];
            flag = 1;
            break;
        }
    }
    return rule;
}


void	parse_scene_file(const char *filename, t_scene *s, t_camera *c)
{
	int		fd;
	t_payload payload[MAX_THINGS] = {0};
	int		flag;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		error_exit("Failed to open .rt scene file");

	char buffer[1024]; // max line length
    FILE *fp = fopen(filename, "r");

    if (!fp) {
        perror("fopen");
        return ;
    }
    int i = 0;
    while (fgets(buffer, sizeof(buffer), fp)) 
    {
        t_parser parser;
        t_token tokens[MAX_TOKENS];
        t_rule rule;

        printf("Line: %s", buffer);
		getchar();
		parser = tokenize_line(buffer, tokens);
        // wipe buffer?
		if (parser.token_count == 0)
			break;
        rule = get_rule(parser);
        payload[i++] = rule.fn(&parser);
	}
	close(fd);
    return (payload);
}

/*
typedef struct s_token
{
	int type;
	int line;
	int col;
	char *raw;
	char *value;
	union u_value
	{
		t_vec3d vec3d; // for location, direction, etc.
		t_color color; // for color values
		float intensity; // for light intensity
		int fov; // for camera field of view
	} val;
} t_token;
 
*/

// PARSE AcTIONS

t_token p_consume_advance(t_parser p);
{
	//TODO
	(void)p;
}


t_token p_peek(t_parser p)
{
	const t_token t = p.tokens[p.current_token];
    return (t);
}
    
