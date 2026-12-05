#include "rules.h"

const t_rule_fn	g_rules[] = {
	rule_line_too_long,
	NULL
};

void	run_rules(const t_source *s, t_report *r)
{
	size_t	i;

	i = 0;
	while (g_rules[i] != NULL)
	{
		g_rules[i](s, r);
		i++;
	}
}
