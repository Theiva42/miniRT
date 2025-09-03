/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 17:19:47 by thkumara          #+#    #+#             */
/*   Updated: 2025/09/03 18:53:32 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

#include <fcntl.h>
#include "types.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <stdlib.h>

#define MAX_TOKENS 15
#define MAX_COORD 1000.0f
#define MIN_COORD -1000.0f
#define MAX_FOV 180
#define MIN_FOV 0
#define MAX_INTENSITY 1.0f
#define MIN_INTENSITY 0.0f
#define MAX_COLOR 255
#define MIN_COLOR 0
#define MIN_DIR -1.0f
#define MAX_DIR 1.0f
#define MAX_THINGS 100

#define MAX_NUMARS 10
#define MAX_ATOMVALS 3
#define MAX_LINE_LEN 1024

enum e_shape{
    SHAPE_SPHERE,
    SHAPE_CYLINDER,
    SHAPE_PLANE,
};

typedef struct s_ambient{
    float intensity;
    t_color color;    
}t_ambient;

typedef struct s_camera{
    t_vec3d loc;
    t_vec3d dir;
    int     fov;
}t_camera;

typedef struct s_light{
    t_vec3d loc;
    float intensity;
    t_color color;
}t_light;

typedef struct s_sphere{
    t_vec3d loc;
    float radius;
    t_color color;
}t_sphere;

typedef struct s_plane{
    t_vec3d loc;
    t_vec3d dir;
    t_color color;
}t_plane;

typedef struct s_cylinder{
    t_vec3d loc;
    t_vec3d dir;
    float   dia;
    float   height;
    t_color color;
}t_cylinder;



// OTHER STUFF

typedef union u_shape{
    t_sphere sphere;
    t_plane plane;
    t_cylinder cylinder;
}   t_shape;

typedef union u_thing {
    t_sphere sphere;
    t_plane plane;
    t_cylinder cylinder;
    t_light light;
    t_ambient ambient;
    t_camera camera;
}   t_u_thing;

typedef enum e_thing_type{
    AMBIENT,
    CAMERA,
    LIGHT,
    SPHERE,
    CYL,
    PLANE,
} t_thing_type;

typedef struct {
    t_thing_type type;
    t_u_thing thing;
} t_thing;


typedef struct s_scene{
    t_ambient ambient;
    t_camera camera;
    t_light *light;
    t_shape *shapes;      
    
} t_scene;
enum e_numtyp {
	INTEGER,
	FLOAT
};

// // generic numeric 
typedef struct s_num
{
	enum e_numtyp type;
	union u_num
	{
		int integer;
		float flt;
	} num;
}	t_num;
typedef struct s_payload {
	int thing_count;
	t_thing things[MAX_THINGS];
}	t_payload;

// TOKEN TYPES

enum e_token_type
{
	TOKEN_EOF,
    TOKEN_NULL,
    TOKEN_INTEGER,
    TOKEN_FLOAT,
    TOKEN_TRIPLE,
	TOKEN_ERROR,
	TOKEN_AMBIENT,
	TOKEN_CAMERA,
	TOKEN_LIGHT,
	TOKEN_SPHERE,
	TOKEN_PLANE,
	TOKEN_CYLINDER,
	TOKEN_INTENSITY,
	TOKEN_COLOR,
	TOKEN_LOCATION,
	TOKEN_DIRECTION,
	TOKEN_RADIUS,
	TOKEN_DIAMETER,
	TOKEN_HEIGHT,
	TOKEN_FOV,
    TOKEN_UNKNOWN,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_SINGLE,
    
};

// TOKEN STRUCTURE
typedef struct s_token
{
    enum e_token_type type;
    int line;
    int col;
    char *raw;
    char *value;
    union u_value
    {
        t_num triplet[3]; // for location, direction, color ...
        t_num num;
    } val;
} t_token;

// PARSER STRUCTURE
typedef struct s_parser
{
    int current_token;
    int total_tokens;
    int token_count; // Added to track the number of tokens
    t_token tokens[MAX_TOKENS];
} t_parser;

// RULE STRUCTURE
typedef struct s_rule {
    const char *key;
    t_thing (*fn)(t_parser *p);
} t_rule;

// PARSERS

t_thing parse_ambient(t_parser *p);
t_thing parse_camera(t_parser *p);
t_thing parse_light(t_parser *p);
t_thing parse_sphere(t_parser *p);
t_thing parse_plane(t_parser *p);
t_thing parse_cylinder(t_parser *p);

t_payload parse_scene_file(const char *filename, t_scene *s, t_camera *c);
int error_exit(const char *msg);

// PARSER UTILS

bool tokenize_line(char *line, t_parser *p, int line_no);
t_token p_consume_advance(t_parser *p);
t_token init_token(int null_token);

// VALIDATORS

bool	valid_coord(t_vec3d loc, float min, float max);
bool 	valid_int_range(int thing, int min, int max);

// PAYLOAD LOADERS

t_vec3d	get_vec3d(t_token token);
t_vec3d get_unitvec3d(t_token token); //TODO get t_uvec3d def
int 	get_fov(t_token token);
t_num get_atomic_num(char **line, t_parser *p);


// OUTPUT

bool lex_num(char **line, t_parser *p, int line_no, int start_col);

// TOKEN BUILDER

t_token build_token(t_num values[], int idx, t_parser *p, char *raw_str);

//Helper functions
double ft_atof(const char *str);
int ft_isspace(int c);

#endif
