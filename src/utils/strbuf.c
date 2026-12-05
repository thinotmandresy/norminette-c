#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"

void	strbuf_init(t_strbuf *sb)
{
	sb->buf = NULL;
	sb->len = 0;
	sb->cap = 0;
}

static int	strbuf_reserve(t_strbuf *sb, size_t extra)
{
	size_t	need;
	size_t	new_cap;
	char	*p;

	if (sb->len == SIZE_MAX || extra > SIZE_MAX - sb->len - 1)
		return (-1);
	need = sb->len + extra + 1;
	if (need <= sb->cap)
		return (0);
	new_cap = 32;
	if (sb->cap != 0)
		new_cap = sb->cap;
	while (new_cap < need)
	{
		if (new_cap > SIZE_MAX / 2)
			new_cap = need;
		else
			new_cap = new_cap * 2;
	}
	p = realloc(sb->buf, new_cap);
	if (p == NULL)
		return (-1);
	sb->buf = p;
	sb->cap = new_cap;
	return (0);
}

int	strbuf_append(t_strbuf *sb, const char *s, size_t n)
{
	if (strbuf_reserve(sb, n) != 0)
		return (-1);
	memcpy(sb->buf + sb->len, s, n);
	sb->len = sb->len + n;
	sb->buf[sb->len] = '\0';
	return (0);
}

int	strbuf_appendf(t_strbuf *sb, const char *fmt, ...)
{
	va_list	ap;
	va_list	probe;
	int		n;

	va_start(ap, fmt);
	va_copy(probe, ap);
	n = vsnprintf(NULL, 0, fmt, probe);
	va_end(probe);
	if (n < 0 || strbuf_reserve(sb, (size_t)n) != 0)
	{
		va_end(ap);
		return (-1);
	}
	vsnprintf(sb->buf + sb->len, (size_t)n + 1, fmt, ap);
	va_end(ap);
	sb->len = sb->len + (size_t)n;
	return (0);
}

char	*strbuf_take(t_strbuf *sb)
{
	char	*out;

	out = sb->buf;
	if (out == NULL)
	{
		out = malloc(sizeof(char));
		if (out != NULL)
			out[0] = '\0';
	}
	strbuf_init(sb);
	return (0);
}

void	strbuf_free(t_strbuf *sb)
{
	free(sb->buf);
	strbuf_init(sb);
}
