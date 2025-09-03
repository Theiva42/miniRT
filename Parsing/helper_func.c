/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper_func.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 18:43:37 by thkumara          #+#    #+#             */
/*   Updated: 2025/09/03 18:52:45 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "libft.h"

double ft_atof(const char *str)
{
    double res = 0.0, frac = 0.0, div = 10.0;
    int sign = 1;

    while (*str && ft_isspace(*str)) 
        str++;
    if (*str == '-' || *str == '+')
    {
        if (*str == '-') sign = -1;
            str++; 
    }
    while (*str && ft_isdigit(*str))
    {
        res = res * 10.0 + (*str - '0'); 
        str++; 
    }
    if (*str == '.')
    {
        str++;
        while (*str && ft_isdigit(*str))
        {
            frac += (*str - '0') / div; div *= 10.0;
            str++;
        }
    }
    return sign * (res + frac);
}

int ft_isspace(int c)
{
    return (c == ' '  || c == '\t' || c == '\n' ||
            c == '\v' || c == '\f' || c == '\r');
}
