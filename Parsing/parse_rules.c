/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_rules.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 11:32:04 by thkumara          #+#    #+#             */
/*   Updated: 2025/08/12 18:42:28 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

void error_exit(const char *msg)
{
	printf("Error: %s\n", msg);
	exit(1);
}


// token 1: vec3d, token 2: unit-vec3d, token 3: fov-int
t_thing parse_camera(t_parser *p)
{
	t_thing new_camera = {.type = CAMERA, .thing = {0}};

	new_camera.thing.camera.loc = get_vec3d(p_consume_advance(p));
	new_camera.thing.camera.dir = get_unitvec3d(p_consume_advance(p));
	new_camera.thing.camera.fov = get_fov(p_consume_advance(p));

	return (new_camera);
}


	//error_exit("Light requires position, color and intensity");
t_thing parse_light(t_parser *p)
{
	t_thing light = {.type = LIGHT, .thing = {0}};
	
	light.thing.light.loc = get_vec3d(p_consume_advance(p));
	light.thing.light.color = get_color(p_consume_advance(p));
	light.thing.light.intensity = p_consume_advance(p).val.intensity;
	
	return (light);
}

	//	error_exit("Sphere requires position, radius and color");
t_thing parse_sphere(t_parser *p)
{
	t_thing new_sphere = {.type = SPHERE, .thing = {0}};
	
	new_sphere.thing.sphere.loc = get_vec3d(p_consume_advance(p));
	new_sphere.thing.sphere.radius = p_consume_advance(p).val.radius;
	new_sphere.thing.sphere.color = get_color(p_consume_advance(p));
	
	return (new_sphere);
}


t_thing parse_plane(t_parser *p)
{
	t_thing new_plane = {.type = PLANE, .thing = {0}};
	//TODO

}

t_thing parse_cylinder(t_parser *p)
{
	t_thing new_cylinder = {.type = CYL, .thing = {0}};
	//TODO	
}

t_thing parse_ambient(t_parser *p)
{
	t_thing new_ambient = {.type = AMBIENT, .thing = {0}};
	//TODO	
	
}
