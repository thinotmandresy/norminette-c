#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"

void	vec_init(t_vec *v, size_t elem_size)
{
	v->data = NULL;
	v->len = 0;
	v->cap = 0;
	v->elem_size = elem_size;
}

static int	vec_grow(t_vec *v)
{
	size_t	new_cap;
	void	*new_data;

	if (v->elem_size == 0)
		return (-1);
	new_cap = 8;
	if (v->cap != 0)
		new_cap = v->cap * 2;
	if (new_cap < v->cap || new_cap > SIZE_MAX / v->elem_size)
		return (-1);
	new_data = realloc(v->data, new_cap * v->elem_size);
	if (new_data == NULL)
		return (-1);
	v->data = new_data;
	v->cap = new_cap;
	return (0);
}

int	vec_push(t_vec *v, const void *elem)
{
	if (v == NULL || elem == NULL || v->elem_size == 0)
		return (-1);
	if (v->len == v->cap && vec_grow(v) != 0)
		return (-1);
	memcpy((char *)v->data + v->len * v->elem_size, elem, v->elem_size);
	v->len++;
	return (0);
}

void	*vec_at(const t_vec *v, size_t i)
{
	if (i >= v->len)
		return (NULL);
	return ((char *)v->data + i * v->elem_size);
}

void	vec_free(t_vec *v)
{
	free(v->data);
	v->data = NULL;
	v->len = 0;
	v->cap = 0;
}
