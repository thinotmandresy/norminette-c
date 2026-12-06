#ifndef RULES_H
# define RULES_H

# include "report.h"
# include "source.h"

typedef void	(*t_rule_fn)(const t_source *, t_report *);

extern const t_rule_fn	g_rules[];

void	run_rules(const t_source *s, t_report *r);

int		line_is_comment(const t_line *l);
void	rule_line_too_long(const t_source *s, t_report *r);
int		header_is_valid(const t_source *s);
void	rule_42_header(const t_source *s, t_report *r);
void	rule_trailing_ws(const t_source *s, t_report *r);
void	rule_space_instead_of_tab(const t_source *s, t_report *r);
void	rule_consec_empty_lines(const t_source *s, t_report *r);
void	rule_empty_line_start_eof(const t_source*s, t_report *r);

#endif
