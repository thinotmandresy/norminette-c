#include <stdlib.h>
#include <string.h>
#include "source.h"

static size_t	line_trim_cr(const char *start, size_t len, int has_nl)
{
	if (has_nl && len > 0 && start[len - 1] == '\r')
		return (len - 1);
	return (len);
}

int	src_split_lines(t_source *src)
{
	size_t		pos;
	size_t		raw;
	t_line		line;
	const char	*nl;

	vec_init(&src->lines, sizeof(t_line));
	pos = 0;
	while (pos < src->len)
	{
		line.start = src->text + pos;
		nl = memchr(line.start, '\n', src->len - pos);
		raw = src->len - pos;
		if (nl != NULL)
			raw = (size_t)(nl - line.start);
		line.len = line_trim_cr(line.start, raw, nl != NULL);
		if (vec_push(&src->lines, &line) != 0)
		{
			vec_free(&src->lines);
			return (-1);
		}
		pos = pos + raw + (nl != NULL);
	}
	return (0);
}

int	src_load(t_source *src, const char *path)
{
	src->len = 0;
	src->text = read_file(path, &src->len);
	if (src->text == NULL)
		return (-1);
	if (src_split_lines(src) != 0)
	{
		free(src->text);
		src->text = NULL;
		return (-1);
	}
	return (0);
}

void	src_free(t_source *src)
{
	free(src->text);
	src->text = NULL;
	src->len = 0;
	vec_free(&src->lines);
}

int	line_visual_col(const t_line *ln, size_t idx)
{
	int		col;
	size_t	i;

	if (idx > ln->len)
		idx = ln->len;
	col = 0;
	i = 0;
	while (i < idx)
	{
		if (ln->start[i] == '\t')
			col = col + 4 - (col % 4);
		else
			col++;
		i++;
	}
	return (col);
}
