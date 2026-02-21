#include "rush02.h"

#define	BUF_SIZE 4096

char	*append_chunk(char *buf, int len, char *tmp, int r)
{
	char	*newbuf;
	int		i;

	newbuf = (char *)malloc(len + r + 1);
	if (!newbuf)
		return(NULL);
	i = 0;
	while (i < len)
	{
		newbuf[i] = buf[i];
		i++;
	}
	i = 0;
	while (i < r)
	{
		newbuf[len + i] = tmp[i];
		i++;
	}
	newbuf[len + r] = '\0';
	free(buf);
	return (newbuf);
}

char	*read_all_file(char *path)
{
	int		fd;
	char	tmp[BUF_SIZE];
	char	*buf;
	int		len;
	int		r;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return(NULL);
	buf = (char *)malloc(1);
	if (!buf)
		return (close(fd), NULL);
	buf[0] = '\0';
	len = 0;
	r = 1;
	while (r > 0)
	{
		r = read(fd, tmp, BUF_SIZE);
		if (r < 0)
		{
			free(buf);
			close(fd);
			return (NULL);
		}
		if (r > 0)
		{
			buf = append_chunk(buf, len, tmp, r);
			if (!buf)
				return (close(fd), NULL);
			len += r;
		}
	}
	close(fd);
	return (buf);
}
