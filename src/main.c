#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

int	main(int argc, char *argv[])
{
	char	*text;
	size_t	len;

	if (argc < 2)
	{
		fprintf(stderr, "Missing arg\n");
		return (2);
	}
	text = read_file(argv[1], &len);
	if (text == NULL)
	{
		fprintf(stderr, "Could not read file '%s'\n", argv[1]);
		return (1);
	}
	fwrite(text, 1, len, stdout);
	free(text);
	return (0);
}
