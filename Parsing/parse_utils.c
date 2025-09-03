/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 18:31:58 by thkumara          #+#    #+#             */
/*   Updated: 2025/09/03 18:32:01 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

// VALIDATORS

bool	valid_coord(t_vec3d loc, float min, float max)
{
	if (loc.x != loc.x || loc.y != loc.y || loc.z != loc.z)
		return false;
	return (loc.x >= min && loc.x <= max &&
            loc.y >= min && loc.y <= max &&
            loc.z >= min && loc.z <= max);
}


bool 	valid_int_range(int thing, int min, int max)
{
	return (thing <= max && thing >= min);
}

// TOKEN INTERFACE

t_vec3d	get_vec3d(t_token t)
{
	t_vec3d result;

	if (t.type == TOKEN_LOCATION)
	{
	result.x = t.val.triplet[0].num.flt;
	result.y = t.val.triplet[1].num.flt;
	result.z = t.val.triplet[2].num.flt;
	if (valid_coord(result, MIN_COORD, MAX_COORD) == false)
		error_exit("Camera location must be between -1000 and 1000.");
	}
	return result;
}


t_vec3d	get_unitvec3d(t_token t)
{
	t_vec3d result;

	if (t.type == TOKEN_DIRECTION)
	{
	result.x = t.val.triplet[0].num.flt;
	result.y = t.val.triplet[1].num.flt;
	result.z = t.val.triplet[2].num.flt;
	if (!valid_coord(result, MIN_DIR, MAX_DIR))
		error_exit("Camera location must be between -1000 and 1000.");
	}
	return result;
}


int	get_fov(t_token t)
{
	int result;

	if (t.type != TOKEN_SINGLE)
		error_exit("Camera requires correct FOV");
	result = t.val.num.num.integer;
 	if (!valid_int_range(result, MIN_FOV, MAX_FOV))
		error_exit("Camera FOV must be between 0 and 180."); 
	return result;
}

