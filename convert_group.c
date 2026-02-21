#include "rush02.h"

static	void	set_key(char key[3], int n)
{
	if (n < 10)
	{
		key[0] = '0' + n;
		key[1] = '\0';
		return ;
	}
	key[0] = '0' + (n / 10);
	key[1] = '0' + (n % 10);
	key[2] = '\0';
}

static	char	*convert_two(int n, t_dict *dict, char *out)
{
	char	key[3];

	if (n < 20)
	{
		set_key(key, n);
		return (sb_append_word(out, dict_lookup(dict, key)));
	}
		set_key(key, (n / 10) * 10);
	out = sb_append_word(out, dict_lookup(dict, key));
	if (!out)
		return (NULL);
	if (n % 10)
	{
		set_key(key, n % 10);
		out = sb_append_word(out, dict_lookup(dict, key));
	}
	return (out);
}

char	*convert_group(int n, t_dict *dict)
{
	char	key[3];
	char	*out;
	int		h;
	int		r;

	out = NULL;
	h = n / 100;
	r = n % 100;
	if (h)
	{
		set_key(key, h);
		out = sb_append_word(out, dict_lookup(dict, key));
		out = sb_append_word(out, dict_lookup(dict, "100"));
		if (!out)
		return (NULL);
	}
	if (r)
		out = convert_two(r, dict, out);
	return (out);
}