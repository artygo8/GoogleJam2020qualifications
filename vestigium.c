#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#ifndef BUFFER_SIZE
# define BUFFER_SIZE 500
#endif

void	ft_bzero(void *b, size_t len)
{
	while (len > 0)
	{
		*(char *)b++ = 0;
		len--;
	}
}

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
	while (s && s[pos])
	{
		if (s[pos] == c)
			return (pos);
		pos++;
	}
	if (s && s[pos] == c)
		return (pos);
	return (-1);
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

int		get_next_line(int fd, char **line)
{
	static char		buf[FOPEN_MAX][BUFFER_SIZE + 1];
	int				ret;
	int				i;

	if (BUFFER_SIZE < 1 || fd < 0 || fd > FOPEN_MAX || !line
					|| !(*line = ft_strjoin_to_eol(NULL, buf[fd])))
		return (-1);
	ret = 1;
	while (ft_strchr_pos(buf[fd], '\n') == -1 && ret && ret != -1)
	{
		ret = read(fd, buf[fd], BUFFER_SIZE);
		buf[fd][ret] = 0;
		if (!(*line = ft_strjoin_to_eol(*line, buf[fd])))
			return (-1);
	}
	i = 0;
	ret = ft_strchr_pos(buf[fd], '\n') + 1;
	if (buf[fd][0] == 0)
		return (0);
	while (buf[fd][ret] != '\0' && ret)
		buf[fd][i++] = buf[fd][ret++];
	buf[fd][i] = 0;
	return (1);
}

void	put_matrix(int **matrix, int size)
{
	int		i;
	int		j;

	i = 0;
	while (i < size)
	{
		j = 0;
		while (j < size)
			printf("%d ", matrix[i][j++]);
		i++;
		printf("\n");
	}
}

void	free_matrix(int **matrix, int size)
{
	int		i;

	i = 0;
	while (i < size)
	{
		free(matrix[i]);
		i++;
	}
	free(matrix);
}

int		repetition_in_col(int **matrix, int col, int size)
{
	char	box[size + 1];
	int i;
	int j;

	i = 0;
	ft_bzero(box, size + 1);
	while (i < size)
	{
		if (box[matrix[i][col]])
			return (1);
		box[matrix[i++][col]] = 1;
	}
	return (0);
}

int		col_repeat(int **matrix, int size)
{
	int i;
	int total;

	i = 0;
	total = 0;
	while (i < size)
	{
		if (repetition_in_col(matrix, i, size))
			total++;
		i++;
	}
	return (total);
}

int		repetition_in_line(int *line, int size)
{
	char	box[size + 1];
	int i;
	int j;

	i = 0;
	ft_bzero(box, size + 1);
	while (i < size)
	{
		if (box[line[i]] != 0)
			return (1);
		box[line[i++]] = 1;
	}
	return (0);
}

int		line_repeat(int **matrix, int size)
{
	int i;
	int total;

	i = 0;
	total = 0;
	while (i < size)
	{
		if (repetition_in_line(matrix[i], size))
			total++;
		i++;
	}
	return (total);
}

int		trace_matrix(int **matrix, int size)
{
	int i;
	int total;

	total = 0;
	while (i < size)
	{
		total += matrix[i][i];
		i++;
	}
	return (total);
}

void	process_matrix(int fd, int size)
{
	int		**matrix;
	char	*line;
	char	*tmp;
	int		i;
	int		j;

	i = 0;
	matrix = (int**)malloc(sizeof(int *) * size);
	while (i < size)
	{
		get_next_line(fd, &line);
		tmp = line;
		matrix[i] = (int*)malloc(sizeof(int) * size);
		j = 0;
		while (j < size)
		{
			matrix[i][j++] = atoi(line);
			while (*line >= '0' && *line <= '9')
				line++;
			while (*line == 32)
				line++;
		}
		i++;
		free(tmp);
	}
	printf("%d ", trace_matrix(matrix, size));
	printf("%d ", line_repeat(matrix, size));
	printf("%d", col_repeat(matrix, size));
	free_matrix(matrix, size);
}

void vestigium(int fd, int t)
{
	char *line;
	int i;

	i = 0;
	while (i < t)
	{
		get_next_line(fd, &line);
		printf("Case #%d:", i + 1);
		process_matrix(fd, atoi(line));
		printf("\n");
		free(line);
		i++;
	}
}

int main(int argc, char const *argv[])
{
	char	*line;
	int		t;

	get_next_line(0, &line);
	t = atoi(line);
	free(line);
	vestigium(0, t);
	return (0);
}
