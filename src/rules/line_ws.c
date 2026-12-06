#include "line_codes.h"
#include "rules.h"

static int	is_ws(char c)
{
	return (c == ' ' || c == '\t');
}

static size_t	ws_trim(const t_line *l)
{
	size_t	n;

	n = l->len;
	while (n > 0 && is_ws(l->start[n - 1]))
		n--;
	return (n);
}

static void	report_trailing(t_report *r, size_t i, const t_line *l,
		size_t keep)
{
	int	col;

	col = line_visual_col(l, keep) + 1;
	if (l->start[keep] == '\t')
		rep_add(r, (int)i + 1, col, C_TAB_SPC, M_TAB_SPC);
	else
		rep_add(r, (int)i + 1, col, C_TRAIL_WS, C_TRAIL_WS);
}

void	rule_trailing_ws(const t_source *s, t_report *r)
{
	size_t			i;
	size_t			keep;
	const t_line	*l;

	i = 0;
	while (i < s->lines.len)
	{
		l = vec_at(&s->lines, i);
		keep = ws_trim(l);
		if (keep > 0 && keep < l->len)
			report_trailing(r, i, l, keep);
		else if (keep == 0 && l->len > 0)
			rep_add(r, (int)i + 1, 1, C_EMPTY_WS, M_EMPTY_WS);
		i++;
	}
}

void	rule_space_instead_of_tab(const t_source *s, t_report *r)
{
	size_t			i;
	size_t			j;
	size_t			k;
	const t_line	*l;

	i = 0;
	while (i < s->lines.len)
	{
		l = vec_at(&s->lines, i);
		j = 0;
		while (j < l->len && l->start[j] == '\t')
			j++;
		k = j;
		while (k < l->len && l->start[k] == ' ')
			k++;
		if (k > j && ws_trim(l) > 0)
			rep_add(r, (int)i + 1, line_visual_col(l, k) + 1,
					C_SPC_INDENT, M_SPC_INDENT);
		i++;
	}
}
