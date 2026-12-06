#include "line_codes.h"
#include "rules.h"

static int	first_code_line(const t_source *s)
{
	size_t			i;
	const t_line	*l;

	i = 0;
	while (i < s->lines.len)
	{
		l = vec_at(&s->lines, i);
		if (l->len != 0 && !line_is_comment(l))
			return ((int)i);
		i++;
	}
	return (-1);
}

static int	first_code_col(const t_line *l)
{
	size_t	j;

	j = 0;
	while (j < l->len && (l->start[j] == ' ' || l->start[j] == '\t'))
		j++;
	return (line_visual_col(l, j) + 1);
}

void	rule_42_header(const t_source *s, t_report *r)
{
	int				at;
	const t_line	*l;

	if (s->lines.len == 0 || header_is_valid(s))
		return ;
	l = vec_at(&s->lines, 0);
	if (l->len == 0)
	{
		rep_add(r, 1, 1, C_BAD_HEADER, M_BAD_HEADER);
		return ;
	}
	at = first_code_line(s);
	if (at < 0)
		return ;
	l = vec_at(&s->lines, (size_t)at);
	rep_add(r, at + 1, first_code_col(l), C_BAD_HEADER, M_BAD_HEADER);
}
