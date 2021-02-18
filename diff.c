--- indicium.c	2020-04-04 20:25:42.325331300 +0200
+++ indicium_modified.c	2020-04-04 20:22:32.539681500 +0200
@@ -115,9 +115,11 @@
 	while (i < size)
 	{
 		free(matrix[i]);
+		matrix[i] = NULL;
 		i++;
 	}
 	free(matrix);
+	matrix = NULL;
 }
 
 int		repetition_in_col(int **matrix, int col, int size)
@@ -146,7 +148,7 @@
 	total = 0;
 	while (i < size)
 	{
-		if (repetition_in_col(matrix, i, size))
+		if (matrix && *matrix && repetition_in_col(matrix, i, size))
 			total++;
 		i++;
 	}
@@ -161,9 +163,9 @@
 
 	i = 0;
 	ft_bzero(box, size + 1);
-	while (i < size)
+	while (line && i < size)
 	{
-		if (box[line[i]] != 0)
+		if (line && box[line[i]] != 0)
 			return (1);
 		box[line[i++]] = 1;
 	}
@@ -213,20 +215,23 @@
 
 int	is_safe(int **matrix, int size, int trace, int y, int x)
 {
-	if (x == size - 1)
-	{
-		if (repetition_in_line(matrix[y], size))
-			return (0);
-	}
-	if (y == size - 1)
+	if (matrix && *matrix)
 	{
-		if (repetition_in_col(matrix, x, size))
-			return (0);
-	}
-	if (x == size - 1 && y == size - 1)
-	{
-		if (!(trace_matrix(matrix, size) == trace))
-			return (0);
+		if (x == size - 1)
+		{
+			if (repetition_in_line(matrix[y], size))
+				return (0);
+		}
+		if (y == size - 1)
+		{
+			if (repetition_in_col(matrix, x, size))
+				return (0);
+		}
+		if (x == size - 1 && y == size - 1)
+		{
+			if (!(trace_matrix(matrix, size) == trace))
+				return (0);
+		}
 	}
 	return (1);
 }
@@ -237,10 +242,10 @@
 	int x;
 
 	y = 0;
-	while (y < size)
+	while (matrix && *matrix && y < size)
 	{
 		x = 0;
-		while (x < size)
+		while (matrix && *matrix && x < size)
 		{
 			if (matrix[y][x] == 0)
 				return (1);
@@ -257,7 +262,7 @@
 	int y = 0;
 	int n = 1;
 
-	if (!find_unassigned_location(matrix, size))
+	if (!matrix || !*matrix || !find_unassigned_location(matrix, size))
 		return (1);
 	put_matrix(matrix, size);
 	printf("\n");
@@ -293,7 +298,8 @@
 	int		j;
 
 	i = 0;
-	matrix = (int**)malloc(sizeof(int *) * size);
+	if (!(matrix = (int**)malloc(sizeof(int *) * size)))
+		return ;
 	while (i < size)
 	{
 		matrix[i] = (int*)malloc(sizeof(int) * size);
