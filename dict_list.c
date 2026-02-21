#include "rush02.h"

char	*dict_lookup(t_dict *dict,char *key)
{
	while (dict)
	{
		if (ft_streq(dict->key, key))
			return (dict->value);
		dict = dict->next;
	}
	return (NULL);
}

int	dict_key_exists(t_dict *dict, char *key)
{
	if (dict_lookup(dict, key))
		return (1);
	return (0);
}

int	dict_add_front(t_dict **dict, char *key, char *value)
{
	t_dict	*node;

	node = (t_dict *)malloc(sizeof(t_dict));
	if (!node)
		return (0);
	node->key = key;
	node->value = value;
	node->next = *dict;
	*dict = node;
	return (1);
}