#include "line_codes.h"
#include "rules.h"

static int	is_empty(const t_source *s, size_t i)
{
	const t_line	*l;

	l = vec_at(&s->lines, i);
	return (l != NULL && l->len == 0);
}

void	rule_consec_empty_lines(const t_source *s, t_report *r)
{
	size_t	i;

	i = 1;
	while (i < s->lines.len)
	{
		if (is_empty(s, i) && is_empty(s, i - 1))
			rep_add(r, (int)i + 1, 1, C_CONSEC_NL, M_CONSEC_NL);
		i++;
	}
}

void	rule_empty_line_start_eof(const t_source *s, t_report *r)
{
	size_t	last;

	if (s->lines.len == 0)
		return ;
	last = s->lines.len - 1;
	if (is_empty(s, 0))
		rep_add(r, 1, 1, C_EMPTY_START, M_EMPTY_START);
	if (last > 0 && is_empty(s, last))
		rep_add(r, (int)last + 1, 1, C_EMPTY_EOF, M_EMPTY_EOF);
}
