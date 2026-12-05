#ifndef REPORT_H
# define REPORT_H

# include "utils.h"

typedef struct s_error
{
	int			line;
	int			col;
	const char	*code;
	char		*msg;
}	t_error;

typedef struct s_report
{
	t_vec	errors;
}	t_report;

void	rep_init(t_report *r);
int		rep_add(t_report *r, int line, int col,
			const char *code, const char *fmt, ...);
void	rep_sort(t_report *r);
void	rep_print(const t_report *r, const char *path);
void	rep_free(t_report *r);

#endif
