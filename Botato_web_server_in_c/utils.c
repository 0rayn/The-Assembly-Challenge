#include "botato_web_server.h"

void put_message(int fd, char *err_message)
{
  write(fd, err_message, strlen(err_message));
}

static long	ft_length_sign(int n, int *len, int *sign)
{
	long	l;

	*len = 0;
	*sign = 1;
	l = n;
	if (l < 0)
	{
		l = l * -1;
		(*len)++;
		*sign = 0;
	}
	if (n == 0)
		*len = 1;
	while (n)
	{
		n = n / 10;
		(*len)++;
	}
	return (l);
}

char	*ft_itoa(int n)
{
	char		*res;
	int			len;
	int			i;
	int			sign;
	long		l;

	l = ft_length_sign(n, &len, &sign);
	res = (char *)malloc(sizeof(char) * (len + 1));
	if (!res)
		return (NULL);
	i = len - 1;
	while (l)
	{
		res[i] = l % 10 + 48;
		l = l / 10;
		i--;
	}
	if (sign == 0)
		res[i] = '-';
	if (n == 0)
		res[0] = '0';
	res[len] = '\0';
	return (res);
}

