#ifndef SOURCE_H
# define SOURCE_H

# include <stddef.h>
# include "utils.h"

typedef struct s_line
{
	const char	*start;
	size_t		len;
}	t_line;

typedef struct s_source
{
	char	*text;
	size_t	len;
	t_vec	lines;
}	t_source;

int		src_load(t_source *src, const char *path);
int		src_split_lines(t_source *src);
void	src_free(t_source *src);
int		line_visual_col(const t_line *ln, size_t idx);

#endif
