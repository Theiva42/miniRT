/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 17:19:47 by thkumara          #+#    #+#             */
/*   Updated: 2025/08/12 18:47:09 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

#include <fcntl.h>
#include "types.h"
#include "lexer.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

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


typedef t_thing (*t_parse_fn)(t_parser *p);
typedef struct s_rule 
{
	const char  *key;
	t_parse_fn  fn;
} t_rule;

// PARSER

typedef struct s_parser
{
	int token_count;
	int current_token;
	t_token tokens[MAX_TOKENS];
} t_parser;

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

// TOKEN TYPES

enum e_token_type
{
	TOKEN_EOF,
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
	TOKEN_NULL
};

// PARSERS

t_thing parse_ambient(char **tokens, t_scene *s, t_camera *c);
t_thing parse_camera(char **tokens, t_scene *s, t_camera *c);
t_thing parse_light(char **tokens, t_scene *s, t_camera *c);
t_thing parse_sphere(char **tokens, t_scene *s, t_camera *c);
t_thing parse_plane(char **tokens, t_scene *s, t_camera *c);
t_thing parse_cylinder(char **tokens, t_scene *s, t_camera *c);

void parse_scene_file(const char *filename, t_scene *s, t_camera *c);
void error_exit(const char *msg);

// PARSER UTILS

t_token p_consume_advance(t_parser p);
t_token p_peek(t_parser p);

// VALIDATORS

bool	valid_coord(t_vec3d loc);
bool 	valid_int_range(int thing, int min, int max);

// TOKEN INTERFACE

t_vec3d	get_vec3d(t_token token);
t_vec3d get_unitvec3d(t_token token); //TODO get t_uvec3d def
int 	get_fov(t_token token);


// OUTPUT

typedef struct s_payload {
	int thing_count;
	t_thing things[MAX_THINGS];
}	t_payload;

#endif
