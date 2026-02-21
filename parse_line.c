#include "rush02.h"

static	int	is_all_digits(char *s)
{
	int	i;

	i = 0;
	if (!s || s[0] == '\0')
		return (0);
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static	int	value_ok(char *v)
{
	int	i;

	if (!v || v[0] == '\0')
		return (0);
	i = 0;
	while (v[i])
	{
		if (!is_printable(v[i]))
			return (0);
		i++;
	}
	return (1);
}

int	parse_dict_line(char *line, t_dict **dict)
{
	int		i;
	char	*key;
	char	*val;

	if (!line || line[0] == '\0')
		return (1);

	i = 0;
	while (line[i] && line[i] != ':')
		i++;
	if (line[i] != ':')
		return (0);

	key = trimdup_range(line, 0, i);
	val = trimdup_range(line, i + 1, ft_strlen(line));
	
	if (!key || !val)
		return (free(key), free(val), 0);
	if (!is_all_digits(key) || dict_key_exists(*dict, key))
		return (free(key), free(val), 0);
	if (!value_ok(val))
		return (free(key), free(val), 0);
	if (!dict_add_front(dict, key, val))
		return (free(key), free(val), 0);
	return(1);
}