#include "rush02.h"

static	int	parse_content(char *content, t_dict **dict)
{
	int		i;
	int		start;
	char	save;

	i = 0;
	start = 0;
	while (content[i])
	{
		if (content[i] == '\n')
		{
			save = content[i];
			content[i] = '\0';
			if (!parse_dict_line(content + start, dict))
				return (0);
			content[i] = save;
			start = i + 1;
		}
		i++;
	}
	if (content[start] != '\0')
	{
		if (!parse_dict_line(content + start, dict))
			return (0);
	}
	return (1);
}

t_dict *parse_dict(char *path)
{
	char	*content;
	t_dict	*dict;

	dict = NULL;
	content = read_all_file(path);
	if (!content)
		return (NULL);
	if (!parse_content(content, &dict))
	{
		free(content);
		free_dict(dict);
		return (NULL);
	}
	free (content);
	return (dict);
}