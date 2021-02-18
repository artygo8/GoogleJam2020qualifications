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
		{
			printf("%d", matrix[i][j++]);
			if (j != size)
				printf(" ");
		}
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
		if (matrix[i][col] != 0)
			box[matrix[i][col]] = 1;
		i++;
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
		if (line[i] != 0)
			box[line[i]] = 1;
		i++;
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

// void	place_next_trace(int **matrix, int size, int trace)
// {
// 	int i;
//
// 	i = 0;
// 	while (i < size) {
// 		matrix[i][i] =
// 	}
// }
//

int	is_safe(int **matrix, int size, int trace, int y, int x)
{
	if (repetition_in_line(matrix[y], size))
		return (0);
	if (repetition_in_col(matrix, x, size))
		return (0);
	if (x == size - 1 && y == size - 1)
	{
		if (!(trace_matrix(matrix, size) == trace))
			return (0);
	}
	return (1);
}

int	is_safe_trace(int **matrix, int size, int trace, int y, int x)
{
	if (x == size - 1 && y == size - 1)
	{
		if (!(trace_matrix(matrix, size) == trace))
			return (0);
	}
	return (1);
}

int	find_unassigned_location(int **matrix, int size)
{
	int y;
	int x;

	y = 0;
	while (y < size)
	{
		x = 0;
		while (x < size)
		{
			if (matrix[y][x] == 0)
				return (1);
			x++;
		}
		y++;
	}
	return (0);
}

int	find_unassigned_trace(int **matrix, int size)
{
	int x;

	x = 0;
	while (x < size)
	{
		if (matrix[x][x] == 0)
			return (1);
		x++;
	}
	return (0);
}

int	solve(int **matrix, int size, int trace)
{
	int x = 0;
	int y = 0;
	int n = 1;

	if (!find_unassigned_location(matrix, size))
		return (1);
	while (y < size)
	{
		x = 0;
		while (x < size)
		{
			if (matrix[y][x] == 0)
			{
				while (n <= size)
				{
					matrix[y][x] = n++;
					if (is_safe(matrix, size, trace, y, x))
					{
						if (solve(matrix, size, trace))
							return (1);
					}
					matrix[y][x] = 0;
				}
			}
			x++;
		}
		y++;
	}
	return (0);
}



int	solve_for_trace(int **matrix, int size, int trace)
{
	int x = 0;
	int n = 1;

	if (!find_unassigned_trace(matrix, size))
		return (1);
	while (x < size)
	{
		if (matrix[x][x] == 0)
		{
			while (n <= size)
			{
				matrix[x][x] = n++;
				if (is_safe_trace(matrix, size, trace, x, x))
				{
					if (solve(matrix, size, trace))
						return (1);
				}
				matrix[x][x] = 0;
			}
		}
		x++;
	}
	return (0);
}

void generate_matrix(int size, int trace)
{
	int		**matrix;
	int		i;
	int		j;

	i = 0;
	if (!(matrix = (int**)malloc(sizeof(int *) * size)))
		return ;
	while (i < size)
	{
		if (!(matrix[i] = (int*)malloc(sizeof(int) * size)))
			return ;
		j = 0;
		while (j < size)
			matrix[i][j++] = 0;
		i++;
	}
	if (solve_for_trace(matrix, size, trace))
	{
		if (solve(matrix, size, trace))
		{
			printf("POSSIBLE\n");
			put_matrix(matrix, size);
			free_matrix(matrix, size);
			matrix = NULL;
			return ;
		}
	}
	free_matrix(matrix, size);
	matrix = NULL;
	printf("IMPOSSIBLE\n");
}

void indicium(int fd, int t)
{
	char *line;
	char *tmp;
	int	size;
	int	trace;
	int	i;

	i = 0;
	while (i < t)
	{
		get_next_line(fd, &line);
		size = atoi(line);
		tmp = line;
		while (*line >= '0' && *line <= '9')
			line++;
		while (*line == 32)
			line++;
		trace = atoi(line);
		printf("Case #%d: ", i + 1);
		generate_matrix(size, trace);
		free(tmp);
		tmp = NULL;
		line = NULL;
		i++;
	}
}

int main()
{
	char	*line;
	int		t;

	get_next_line(0, &line);
	t = atoi(line);
	free(line);
	line = NULL;
	indicium(0, t);
	return (0);
}
