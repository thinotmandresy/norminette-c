#include <stdio.h>
#include <stdlib.h>
#include "report.h"
#include "source.h"

static int	process_file(const char *path)
{
	t_source	src;
	t_report	rep;
	int			status;

	if (src_load(&src, path) != 0)
	{
		fprintf(stderr, "Could not read file '%s'\n", path);
		return (1);
	}
	rep_init(&rep);
	rep_add(&rep, 1, 1, "INVALID_HEADER", "Missing or invalid 42 header");
	rep_sort(&rep);
	rep_print(&rep, path);
	status = (rep.errors.len != 0);
	rep_free(&rep);
	src_free(&src);
	return (status);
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
