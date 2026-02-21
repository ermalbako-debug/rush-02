#include "rush02.h"

static	int	skip_zeros(char *s)
{
	int	i;

	i = 0;
	while (s[i] == '0')
		i++;
	return (i);
}

static	int	group_value(char *num, int start, int size)
{
	int	i;
	int	v;

	i = 0;
	v = 0;
	while (i < size)
	{
		v = (v * 10) + (num[start + i] - '0');
		i++;
	}
	return (v);
}

static	char	*pow10_key(int zeros)
{
	char	*k;
	int		i;

	k = (char *)malloc(zeros + 2);
	if (!k)
		return (NULL);
	k[0] = '1';
	i = 1;
	while (i <= zeros)
	{
		k[i] = '0';
		i++;
	}
	k[i] = '\0';
	return (k);
}

static	char	*append_magnitude(char *out, int zeros, t_dict *dict)
{
	char	*k;
	char	*w;

	k = pow10_key(zeros);
	if (!k)
		return (free(out), NULL);
	w = dict_lookup(dict, k);
	free(k);
	return (sb_append_word(out, w));
}

char	*convert_number(char *num, t_dict *dict)
{
	char	*out;
	char	*grp;
	int		i;
	int		len;
	int		groups;
	int		first;
	int		g;
	int		start;
	int		size;

	i = skip_zeros(num);
	if (num[i] == '\0')
		return (sb_append_word(NULL, dict_lookup(dict, "0")));
	len = ft_strlen(num + i);
	groups = (len + 2) / 3;
	first = len % 3;
	if (first == 0)
		first = 3;
	out = NULL;
	g = 0;
	while (g < groups)
	{
		start = i + (g == 0) * 0 + (g > 0) * (first + (g - 1) * 3);
		size = (g == 0) * first + (g > 0) * 3;
		grp = convert_group(group_value(num, start, size), dict);
		if (grp)
		{
			out = sb_append_word(out, grp);
			free(grp);
			if (!out)
				return (NULL);
			if (((groups - 1 - g) * 3) > 0)
				out = append_magnitude(out, (groups - 1 - g) * 3, dict);
			if (!out)
				return (NULL);
		}
		g++;
	}
	return (out);
}