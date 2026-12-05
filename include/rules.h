#ifndef RULES_H
# define RULES_H

# include "report.h"
# include "source.h"

typedef void	(*t_rule_fn)(const t_source *, t_report *);

extern const t_rule_fn	g_rules[];

void	run_rules(const t_source *s, t_report *r);
void	rule_line_too_long(const t_source *s, t_report *r);

#endif
