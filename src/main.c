#include <stdio.h>
#include <stdlib.h>
#include "source.h"

static void	print_line(const t_line *ln, size_t n)
{
	printf("%4zu | vis %3d | ", n, line_visual_col(ln, ln->len));
	fwrite(ln->start, 1, ln->len, stdout);
	putchar('\n');
}

static int	process_file(const char *path)
{
	t_source	src;
	size_t		i;

	if (src_load(&src, path) != 0)
	{
		fprintf(stderr, "Could not read file '%s'\n", path);
		return (1);
	}
	i = 0;
	while (i < src.lines.len)
	{
		print_line(vec_at(&src.lines, i), i + 1);
		i++;
	}
	src_free(&src);
	return (0);
}

int	main(int argc, char *argv[])
{
	if (argc < 2)
	{
		fprintf(stderr, "Missing arg\n");
		return (2);
	}
	return (process_file(argv[1]));
}
