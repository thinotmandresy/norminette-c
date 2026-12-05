#ifndef UTILS_H
# define UTILS_H

#include <stddef.h>

typedef struct s_vec
{
	void	*data;
	size_t	len;
	size_t	cap;
	size_t	elem_size;
}	t_vec;

typedef struct s_strbuf
{
	char	*buf;
	size_t	len;
	size_t	cap;
}	t_strbuf;

void	vec_init(t_vec *v, size_t elem_size);
int		vec_push(t_vec *v, const void *elem);
void	*vec_at(const t_vec *v, size_t i);
void	vec_free(t_vec *v);

void	strbuf_init(t_strbuf *sb);
int		strbuf_append(t_strbuf *sb, const char *s, size_t n);
int		strbuf_appendf(t_strbuf *sb, const char *ftm, ...);
char	*strbuf_take(t_strbuf *sb);
void	strbuf_free(t_strbuf *sb);

char	*read_file(const char *path, size_t *out_len);

#endif
