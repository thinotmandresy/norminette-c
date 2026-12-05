#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

static char	*read_stream(FILE *f, size_t size)
{
	char	*buf;

	buf = malloc(size + 1);
	if (buf == NULL)
		return (NULL);
	if (fread(buf, 1, size, f) != size)
	{
		free(buf);
		return (NULL);
	}
	buf[size] = '\0';
	return (buf);
}

char	*read_file(const char *path, size_t *out_len)
{
	FILE	*f;
	long	size;
	char	*buf;

	f = fopen(path, "rb");
	if (f == NULL)
		return (NULL);
	if (fseek(f, 0, SEEK_END) != 0)
	{
		fclose(f);
		return (NULL);
	}
	size = ftell(f);
	if (size < 0 || fseek(f, 0, SEEK_SET) != 0)
	{
		fclose(f);
		return (NULL);
	}
	buf = read_stream(f, (size_t)size);
	fclose(f);
	if (buf != NULL && out_len != NULL)
		*out_len = (size_t)size;
	return (buf);
}
