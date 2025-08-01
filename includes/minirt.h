/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 16:05:29 by thkumara          #+#    #+#             */
/*   Updated: 2025/08/01 11:47:25 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# include <unistd.h>
# include <stdlib.h>
#include "types.h"
# include "minilibx-linux/mlx.h"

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

enum e_shape{
    SHAPE_SPHERE,
    SHAPE_CYLINDER,
    SHAPE_PLANE,
};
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

typedef union u_shape{
    t_sphere sphere;
    t_plane plane;
    t_cylinder cylinder;
}t_shape;

typedef struct s_scene{
    
} t_scene;

#endif