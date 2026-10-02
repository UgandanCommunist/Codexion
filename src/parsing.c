#include "codexion.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	int	i;

	i = 0;
	while ((s1[i] || s2[i]))
	{
		if ((unsigned char)s1[i] != (unsigned char)s2[i])
			return ((unsigned char)s1[i] - (unsigned char)s2[i]);
		i++;
	}
	return (0);
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while(s[i])
		i++;
	return (i);
}

int	ft_atoi(const char *num)
{
	int	res;
	int	i;

	res = 0;
	i = 0;
	if (num[i] == '-')
		return (-1);
	while(num[i] == '+')
		i++;
	while(num[i])
	{
		if (!(num[i] >= '0' && num[i] <= '9'))
			return (-1);
		else
		{
			res = (res * 10) + (num[i] - '0');
			i++;
		}
	}
	return (res);
}

static int	check_zero(char **av)
{
	int	i;

	i = 1;
	while (i < 8)
	{
		if (ft_atoi(av[i]) == -1)
			return (0);
		if (ft_atoi(av[i]) == 0 && (i == 1 || i == 2))
			return (0);
		i++;
	}
	return (1);
}

int	check_args(char **av, t_list **collector)
{
	int	i;
	int	cmp;

	i = 1;
	/*This will check every arg except scheduler in order.*/
	if (!check_zero(av))
		return (-1);
	while(i < 8)
	{
		if (ft_strlen(ft_strtrim(av[i], "+0", collector)) > 10)
			return (-1);
		else if (ft_strlen(ft_strtrim(av[i], "+0", collector)) == 10 )
		{
			cmp = ft_strcmp("2147483647", ft_strtrim(av[i], "+0", collector));
			if (cmp < 0)
				return (-1);
		}
		i++;
	}
	if (ft_strcmp(av[8], "fifo") == 0)
		return (1);
	else if (ft_strcmp(av[8], "edf") == 0)
		return (1);
	else
		return (-1);
}
