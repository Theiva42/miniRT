/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_rules.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 11:32:04 by thkumara          #+#    #+#             */
/*   Updated: 2025/09/01 16:13:22 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int error_exit(const char *msg)
{
	printf("Error: %s\n", msg);
	exit(1);
}


// token 1: vec3d, token 2: unit-vec3d, token 3: fov-int
t_thing parse_camera(t_parser *p)
{
	t_thing new_camera = {.type = CAMERA, .thing = {0}};

	p_consume_advance(p);
	new_camera.thing.camera.loc = get_vec3d(p_consume_advance(p));
	new_camera.thing.camera.dir = get_unitvec3d(p_consume_advance(p));
	new_camera.thing.camera.fov = get_fov(p_consume_advance(p));

	return (new_camera);
}

//extern t_color get_color(t_token t);

t_color get_color(t_token t)
{
	t_color color;

	if (t.type != TOKEN_COLOR)
		error_exit("Error: color requires correct color.");
	color.r = t.val.triplet[0].num.integer;
	color.g = t.val.triplet[1].num.integer;
	color.b = t.val.triplet[2].num.integer;
	if (!valid_int_range(color.r, MIN_COLOR, MAX_COLOR) ||
		!valid_int_range(color.g, MIN_COLOR, MAX_COLOR) ||
		!valid_int_range(color.b, MIN_COLOR, MAX_COLOR))
		error_exit("Error: Color values must be between 0 and 255.");
	return color;
}

float get_intensity(t_token t)
{
	float intensity;

	if (t.type != TOKEN_FLOAT)
		error_exit("Error: light requires correct intensity.");
	intensity = t.val.num.num.flt;
	if (intensity < MIN_INTENSITY || intensity > MAX_INTENSITY)
		error_exit("Error: Light intensity must be between 0.0 and 1.0.");
	return intensity;
}


	//error_exit("Light requires position, color and intensity");
t_thing parse_light(t_parser *p)
{
	t_thing light = {.type = LIGHT, .thing = {0}};
	
	light.thing.light.loc = get_vec3d(p_consume_advance(p));
	light.thing.light.color = get_color(p_consume_advance(p));
	light.thing.light.intensity = get_intensity(p_consume_advance(p));
	
	return (light);
}

float get_radius(t_token t)
{
	float radius;
	//printf("Debug: get_radius received token type %d with raw value '%f'\n", t.type, t.val.num.num.flt);
	if (t.type != TOKEN_RADIUS)
		error_exit("Error: sphere requires correct radius.");
	radius = t.val.num.num.flt;
	if (radius <= 0.0)
		error_exit("Error: Sphere radius must be greater than 0.");
	return (radius);
}

t_thing parse_sphere(t_parser *p)
{
	t_thing new_sphere = {.type = SPHERE, .thing = {0}};
	
	p_consume_advance(p);
	new_sphere.thing.sphere.loc = get_vec3d(p_consume_advance(p));
	new_sphere.thing.sphere.radius = get_radius(p_consume_advance(p));
	new_sphere.thing.sphere.color = get_color(p_consume_advance(p));
	
	return (new_sphere);
}


t_thing parse_plane(t_parser *p)
{
	t_thing new_plane = {.type = PLANE, .thing = {0}};
	
	new_plane.thing.plane.loc = get_vec3d(p_consume_advance(p));
	new_plane.thing.plane.dir = get_unitvec3d(p_consume_advance(p));
	new_plane.thing.plane.color = get_color(p_consume_advance(p));
	return (new_plane);

}

t_thing parse_cylinder(t_parser *p)
{
	t_thing new_cylinder = {.type = CYL, .thing = {0}};
	
	new_cylinder.thing.cylinder.loc = get_vec3d(p_consume_advance(p));
	new_cylinder.thing.cylinder.dir = get_unitvec3d(p_consume_advance(p));
	new_cylinder.thing.cylinder.dia = p_consume_advance(p).val.num.num.flt;
	new_cylinder.thing.cylinder.height = p_consume_advance(p).val.num.num.flt;
	new_cylinder.thing.cylinder.color = get_color(p_consume_advance(p));
	return (new_cylinder);
}

t_thing parse_ambient(t_parser *p)
{
	t_thing new_ambient = {.type = AMBIENT, .thing = {0}};
	
	t_token identifier = p_consume_advance(p); 
	new_ambient.thing.ambient.intensity = get_intensity(p_consume_advance(p));
	new_ambient.thing.ambient.color = get_color(p_consume_advance(p));
	return (new_ambient);	
	
}
