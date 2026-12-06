#include <string.h>
#include "rules.h"

#define HEADER_LINES  11
#define HEADER_STARS 74

static int	is_star_line(const t_line *l)
{
	size_t	i;

	if (l->len != HEADER_STARS + 6 || memcmp(l->start, "/* ", 3) != 0
			|| memcmp(l->start + 3 + HEADER_STARS, " */", 3) != 0)
		return (0);
	i = 3;
	while (i < 3 + HEADER_STARS)
	{
		if (l->start[i] != '*')
			return (0);
		i++;
	}
	return (1);
}

int	line_is_comment(const t_line *l)
{
	return (l->len >= 4 && memcmp(l->start, "/*", 2) == 0
			&& memcmp(l->start + l->len - 2, "*/", 2) == 0);
}

static int	has_prefix(const t_line *l, const char *prefix)
{
	size_t	n;

	n = strlen(prefix);
	return (l->len >= n && memcmp(l->start, prefix, n) == 0);
}

static int	by_ok(const t_line *l)
{
	size_t	i;

	i = 0;
	while (i + 4 <= l->len)
	{
		if (memcmp(l->start + i, " by ", 4) == 0)
			return (1);
		i++;
	}
	return (0);
}

int	header_is_valid(const t_source *s)
{
	size_t	i;

	if (s->lines.len < HEADER_LINES)
		return (0);
	i = 0;
	while (i < HEADER_LINES)
	{
		if (i % 10 == 0 && !is_star_line(vec_at(&s->lines, i)))
			return (0);
		if (i % 10 != 0 && !line_is_comment(vec_at(&s->lines, i)))
			return (0);
		i++;
	}
	return (has_prefix(vec_at(&s->lines, 5), "/*   By: ")
		&& has_prefix(vec_at(&s->lines, 7), "/*   Created: ")
		&& by_ok(vec_at(&s->lines, 7))
		&& has_prefix(vec_at(&s->lines, 8), "/*   Updated: ")
		&& by_ok(vec_at(&s->lines, 8)));
}
