#include "rush02.h"

static	void	putstr(char *s)
{
	int	len;

	if(!s)
		return ;
	len = ft_strlen(s);
	write(1, s, len);
}

int	main(int argc, char **argv)
{
	t_dict	*dict;
	char	*dict_path;
	char	*num;
	char	*out;

	if (argc != 2 && argc != 3)
		return (print_error(), 1);

	if (argc == 2)
	{
		dict_path = "numbers.dict";
		num = argv[1];
	}
	else
	{
		dict_path = argv[1];
		num = argv[2];
	}
	if (!is_valid_number(num))
		return (print_error(), 1);
	dict = parse_dict(dict_path);
	if (!dict)
		return (print_dict_error(), 1);
	out = convert_number(num, dict);
	if (!out)
	{
		free_dict(dict);
		return (print_dict_error(), 1);
	}
	putstr (out);
	write (1, "\n", 1);
	free (out);
	free_dict (dict);
	return (0);
}