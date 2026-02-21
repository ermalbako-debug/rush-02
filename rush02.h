#ifndef RUSH02_H
# define RUSH02_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>

typedef	struct s_dict
{
	char			*key;
	char			*value;
	struct s_dict	*next;
}	t_dict;

//* core //
int		is_valid_number(char *str);
void	print_error(void);
void	print_dict_error(void);

//conersion helpers /
char	*sb_append_word(char *out, char *word);
char	*convert_group(int n, t_dict *dict);
char	*convert_number(char *numb, t_dict *dict);
//* dictionary list//
void	free_dict(t_dict *dict);
char	*dict_lookup(t_dict *dict, char *key);
int		dict_key_exists(t_dict *dict, char *key);
int		dict_add_front(t_dict **dict, char *key, char *value);

//* utilities //
int		is_space(char c);
int		is_printable(char c);
int		ft_strlen(const char *s);
void	ft_memcpy(char *dst, const char *src,int n);
int		ft_streq(const char *a, const char *b);
char	*trimdup_range(const char *s, int start,int end);

//dictionary parsing
char	*read_all_file(char *path);
int		parse_dict_line(char *line, t_dict **dict);
t_dict	*parse_dict(char *path);

#endif