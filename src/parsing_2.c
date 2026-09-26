#include "codexion.h"

static int	char_check(char const c, char const *set)
{
	int	i;

	i = 0;
	while (set[i])
	{
		if (c == set[i])
			return (1);
		i++;
	}
	return (0);
}

static int	ft_char_count(char const *s1, char const *set)
{
	int	i;
	int	counter;

	i = 0;
	counter = 0;
	while (char_check(s1[i], set) == 1)
	{
		i++;
		counter++;
	}

	if (counter > (int)ft_strlen(s1))
		counter = (int)ft_strlen(s1);
	return (counter);
}

char	*ft_strtrim(char const *s1, char const *set, t_list **collector)
{
	size_t		i;
	int		j;
	char	*res;

	i = 0;
	j = 0;
	if (!s1 || !set)
		return ((void *)0);
	res = ft_malloc((ft_strlen(s1) - ft_char_count(s1, set)) + 1, collector);
	if (res == (void *)0)
		return (0);
	while (s1[i] && char_check(s1[i], set) == 1)
		i++;
	while (i < ft_strlen(s1))
	{
		res[j] = s1[i];
		i++;
		j++;
	}
	res[j] = '\0';
	return (res);
}