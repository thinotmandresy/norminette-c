#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "report.h"

#define REP_NAME_W 20

static int	rep_cmp(const void *a, const void *b)
{
	const t_error	*x;
	const t_error	*y;

	x = a;
	y = b;
	if (x->line != y->line)
		return ((x->line > y->line) - (x->line < y->line));
	if (x->col != y->col)
		return ((x->col > y->col) - (x->col < y->col));
	return (strcmp(x->code, y->code));
}

void	rep_sort(t_report *r)
{
	if (r->errors.len > 1)
		qsort(r->errors.data, r->errors.len, sizeof(t_error), rep_cmp);
}

static const char	*rep_basename(const char *path)
{
	const char	*base;

	base = path;
	while (*path != '\0')
	{
		if (*path == '/' || *path == '\\')
			base = path + 1;
		path++;
	}
	return (base);
}

void	rep_print(const t_report *r, const char *path)
{
	size_t			i;
	const t_error	*e;

	path = rep_basename(path);
	if (r->errors.len == 0)
		printf("%s: OK!\n", path);
	else
		printf("%s: Error!\n", path);
	i = 0;
	while (i < r->errors.len)
	{
		e = vec_at(&r->errors, i);
		printf("Error: %-*s (line: %3d, col: %3d):\t%s\n",
				REP_NAME_W, e->code, e->line, e->col, e->msg);
		i++;
	}
}
