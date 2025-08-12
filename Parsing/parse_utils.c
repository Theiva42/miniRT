#include "parser.h"

// VALIDATORS

bool	valid_coord(t_vec3d loc, float min, float max)
{
	// TODO check loc is populated;
	return (loc.x < min || loc.x > max ||
		loc.y < min || loc.y > max ||
		loc.z < min || loc.z > max);
}


bool 	valid_int_range(int thing, int min, int max)
{
	return (thing <= max && thing >= min);
}




// TOKEN INTERFACE

t_vec3d	get_vec3d(t_token token)
{
	//TODO
	(void)token;
}


t_vec3d	get_vec3d(t_token t)
{
	t_vec3d result;

	if (t.type != TOKEN_LOCATION)
		error_exit("Error: camera requires correct location.");
	result.x = t.val.vec3d.x;
	result.y = t.val.vec3d.y;
	result.z = t.val.vec3d.z;
	if (!valid_coord(result, MIN_COORD, MAX_COORD))
		error_exit("Error: Camera location must be between -1000 and 1000.");
	return result;
}


t_vec3d	get_unitvec3d(t_token t)
{
	t_vec3d result;

	if (t.type != TOKEN_LOCATION)
		error_exit("Error: camera requires correct location.");
	result.x = t.val.vec3d.x;
	result.y = t.val.vec3d.y;
	result.z = t.val.vec3d.z;
	if (!valid_coord(result, MIN_DIR, MAX_DIR))
		error_exit("Error: Camera location must be between -1000 and 1000.");
	return result;
}


int	get_fov(t_token t)
{
	int result;

	if (t.type != TOKEN_FOV)
		error_exit("Error: camera requires correct FOV");
	result = atoi(t.raw);
 	if (!valid_int_range(result, MIN_FOV, MAX_FOV))
		error_exit("Error: Camera FOV must be between 0 and 180."); 
	return result;
}

