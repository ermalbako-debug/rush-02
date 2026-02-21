#include "rush02.h"

char	*sb_append_word(char *out, char *word)
{
	char	*newout;
	int		ol;
	int		wl;
	int		i;

	if	(!word)
		return (free(out), NULL);
	ol = 0;
	if (out)
		ol = ft_strlen(out);
	wl = ft_strlen(word);
	newout = (char *)malloc(ol + wl + (out != NULL) + 1);
	if (!newout)
		return (free(out), NULL);
	i = 0;
	while (i < ol)
	{
		newout[i] = out[i];
		i++;
	}
	if (out)
		newout[i++] = ' ';
	ft_memcpy(newout + i, word, wl);
	newout[i + wl] = '\0';
	free(out);
	return (newout);
}