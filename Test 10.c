#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#define BUFFER_SIZE 32

int		ft_strlen_endl(char const *s)
{
	int i;

	i = 0;
	while (s && s[i] && s[i] != '\n')
		i++;
	return (i);
}

int		ft_strchr_pos(const char *s, int c)
{
	int pos;

	pos = 0;
	while (s && s[pos] && (s[pos] != c))
		pos++;
	if (s && s[pos] != c)
		pos = -1;
	return (pos);
}

char	*ft_strjoin_to_eol(char *s1, char *buf)
{
	char	*tab;
	int		i;
	int		j;

	i = 0;
	j = 0;
	if (!(tab = malloc(ft_strlen_endl(s1) + ft_strlen_endl(buf) + 1)))
		return (NULL);
	while (s1 && s1[j])
		tab[i++] = s1[j++];
	while (buf && *buf && *buf != '\n')
		tab[i++] = *buf++;
	tab[i] = 0;
	free(s1);
	return (tab);
}

int		get_next_line(char **line)
{
	static char		buf[BUFFER_SIZE + 1];
	int				ret;
	int				i;

	ret = 1;
	*line = ft_strjoin_to_eol(NULL, buf);
	while (ft_strchr_pos(buf, '\n') == -1 && ret && ret != -1)
	{
		ret = read(0, buf, BUFFER_SIZE);
		buf[ret] = 0;
		*line = ft_strjoin_to_eol(*line, buf);
	}
	if (buf[0] == 0)
		return (0);
	i = 0;
	ret = ft_strchr_pos(buf, '\n') + 1;
	while (buf[ret] != '\0' && ret)
		buf[i++] = buf[ret++];
	buf[i] = 0;
	return (1);
}

void	ft_bzero(void *b, size_t len)
{
	while (len > 0)
	{
		*(char *)b++ = '0';
		len--;
	}
}

int place_to(char *schedule, int start, int end)
{
	int i;

	i = start;
	while (i < end)
	{
		if (schedule[i++] != '0')
			return (0);
	}
	while (start < end)
	{
		schedule[start++] = '1';
	}
	return (1);
}

void assign(int tasks)
{
	int 	i;
	char	t[tasks + 1];
	char	*j;
	char	*c;
	char	*line;
	char	*tmp;
	int		start;
	int		end;

	j = (char*)malloc(sizeof(char) * 1442);
	c = (char*)malloc(sizeof(char) * 1442);
	ft_bzero(j, 1442);
	ft_bzero(c, 1442);
	ft_bzero(t, tasks + 1);
	i = 0;
	while (i < tasks)
	{
		get_next_line(&line);
		tmp = line;
		start = atoi(line);
		while(*line <= '9' && *line >= '0')
			*line++;
		end = atoi(line);
		free(tmp);
		if (place_to(c, start, end))
			t[i] = 'C';
		else if (place_to(j, start, end))
			t[i] = 'J';
		else
		{
			printf("IMPOSSIBLE");
			free(j);
			free(c);
			j = NULL;
			c = NULL;
			return ;
		}
		i++;
	}
	i = 0;
	while (t[i] == 'C' || t[i] == 'J')
	{
	   	printf("%c", t[i++]);
	}
	free(j);
	j = NULL;
	free(c);
	c = NULL;
}

void cases(int count)
{
	char	*line;
	int		i;

	i = 0;
	while (i < count)
	{
		get_next_line(&line);
		printf("Case #%d: ", i + 1);
		assign(atoi(line));
		i++;
		if (i < count)
			printf("\n");
		free(line);
	}
}

int main()
{
	char *line;

	get_next_line(&line);
	cases(atoi(line));
	free(line);
	return 0;
}
