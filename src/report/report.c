#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "report.h"

void	rep_init(t_report *r)
{
	vec_init(&r->errors, sizeof(t_error));
}

static char	*rep_vformat(const char *fmt, va_list ap)
{
	va_list	probe;
	int		n;
	char	*out;

	va_copy(probe, ap);
	n = vsnprintf(NULL, 0, fmt, probe);
	va_end(probe);
	if (n < 0)
		return (NULL);
	out = malloc(((size_t)n + 1) * sizeof(char));
	if (out == NULL)
		return (NULL);
	vsnprintf(out, (size_t)n + 1, fmt, ap);
	return (out);
}

int	rep_add(t_report *r, int line, int col,
		const char *code, const char *fmt, ...)
{
	va_list	ap;
	t_error	e;

	va_start(ap, fmt);
	e.msg = rep_vformat(fmt, ap);
	va_end(ap);
	if (e.msg == NULL)
		return (-1);
	e.line = line;
	e.col = col;
	e.code = code;
	if (vec_push(&r->errors, &e) != 0)
	{
		free(e.msg);
		return (-1);
	}
	return (0);
}

void	rep_free(t_report *r)
{
	size_t	i;
	t_error	*e;

	i = 0;
	while (i < r->errors.len)
	{
		e = vec_at(&r->errors, i);
		free(e->msg);
		i++;
	}
	vec_free(&r->errors);
}
