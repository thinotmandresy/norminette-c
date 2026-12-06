#include "line_codes.h"
#include "rules.h"

#define MAX_COLS 80

void	rule_line_too_long(const t_source *s, t_report *r)
{
	size_t			i;
	const t_line	*l;
	int				width;

	i = 0;
	while (i < s->lines.len)
	{
		l = vec_at(&s->lines, i);
		width = line_visual_col(l, l->len);
		if (width > MAX_COLS)
		{
			if (line_is_comment(l))
				rep_add(r, (int)i + 1, 1, C_TOO_LONG, M_TOO_LONG);
			rep_add(r, (int)i + 1, width + 1, C_TOO_LONG, M_TOO_LONG);
		}
		i++;
	}
}
