#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Константи розмірностей для варіанту 16 */
#define MATRIX_A_SIZE 16
#define MATRIX_B_ROWS 16
#define MATRIX_B_COLS 5

/*
Математичний рівень:
Робота з двома динамічними матрицями для варіанту 16:
квадратна матриця A розміром 16 x 16 та прямокутна матриця B розміром 16 x 5.

Алгоритмічний рівень:
1. Виділити динамічну пам'ять під матриці A та B.
2. Задати спосіб заповнення елементів для кожної матриці.
3. Вивести початкові матриці на екран.
4. Запустити цикл меню з математичними операціями над матрицями.
5. Після кожної дії повертатися до меню до вибору виходу (0).
6. Перед завершенням звільнити всю виділену динамічну пам'ять.

Програмний рівень:
Усі масиви реалізовані як динамічні двовимірні масиви (int **),
передаються у функції через вказівники; керування здійснюється через
switch, while / do-while, if, scanf() та printf().
*/

/* Прототипи функцій роботи з динамічними матрицями */
int **create_matrix(int rows, int cols);
void free_matrix(int **matrix, int rows);
void fill_matrix_manual(int **matrix, int rows, int cols, const char *name);
void fill_matrix_random(int **matrix, int rows, int cols);
void fill_matrix_formula(int **matrix, int rows, int cols);
void print_matrix(int **matrix, int rows, int cols, const char *name);

int find_max_above_diagonal(int **matrix, int size);
int find_min_above_diagonal(int **matrix, int size);
int **transpose_matrix(int **matrix, int rows, int cols);
int **multiply_matrices(int **A, int rows_a, int cols_a,
                       int **B, int rows_b, int cols_b);
void sort_matrix(int **matrix, int size);
void sort_matrix_row(int **matrix, int size, int row_index);
void print_row_sums(int **matrix, int size);
void print_column_sums(int **matrix, int rows, int cols);

/* Безпечне зчитування цілого числа у заданому діапазоні [min_value; max_value] */
int read_choice(const char *message, int min_value, int max_value)
{
    int value;
    int ch;

    while (1)
    {
        printf("%s", message);

        if (scanf("%d", &value) == 1)
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* прибираємо зайві символи з вхідного буфера */
            }

            if (value >= min_value && value <= max_value)
            {
                return value;
            }
        }
        else
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* скидаємо некоректний ввід користувача */
            }
        }

        printf("Invalid input. Enter a number from %d to %d.\n",
               min_value, max_value);
    }
}

/* Вибір способу формування значень для матриці */
void fill_matrix_by_choice(int **matrix, int rows, int cols, const char *name)
{
    int choice;

    printf("\nChoose filling method for matrix %s:\n", name);
    printf("1 - Manual keyboard input\n");
    printf("2 - Random integers (-20...20)\n");
    printf("3 - Formula using indices and previous value\n");

    choice = read_choice("Your choice: ", 1, 3);

    switch (choice)
    {
        case 1:
            fill_matrix_manual(matrix, rows, cols, name);
            break;
        case 2:
            fill_matrix_random(matrix, rows, cols);
            break;
        case 3:
            fill_matrix_formula(matrix, rows, cols);
            break;
    }
}

int main(void)
{
    int **A = NULL;
    int **B = NULL;
    int **result = NULL;
    int choice;
    int row;

    int max_value;
    int min_value;

    srand((unsigned int)time(NULL));

    printf("LABORATORY WORK 4.2 - DYNAMIC TWO-DIMENSIONAL ARRAYS\n");
    printf("Variant: 16\n");
    printf("Matrix A: %d x %d\n", MATRIX_A_SIZE, MATRIX_A_SIZE);
    printf("Matrix B: %d x %d\n", MATRIX_B_ROWS, MATRIX_B_COLS);

    /* Виділення пам'яті під квадратну матрицю A та прямокутну матрицю B */
    A = create_matrix(MATRIX_A_SIZE, MATRIX_A_SIZE);
    B = create_matrix(MATRIX_B_ROWS, MATRIX_B_COLS);

    if (A == NULL || B == NULL)
    {
        printf("Error: memory allocation failed.\n");
        free_matrix(A, MATRIX_A_SIZE);
        free_matrix(B, MATRIX_B_ROWS);
        return 1;
    }

    /* Заповнення та первинний вивід обох матриць */
    fill_matrix_by_choice(A, MATRIX_A_SIZE, MATRIX_A_SIZE, "A");
    fill_matrix_by_choice(B, MATRIX_B_ROWS, MATRIX_B_COLS, "B");

    print_matrix(A, MATRIX_A_SIZE, MATRIX_A_SIZE, "A");
    print_matrix(B, MATRIX_B_ROWS, MATRIX_B_COLS, "B");

    do
    {
        printf("\n================ MAIN MENU (VARIANT 16) ================\n");
        printf("1 - Show matrices A and B\n");
        printf("2 - Find maximum and minimum above main diagonal in A\n");
        printf("3 - Transpose matrix B\n");
        printf("4 - Multiply matrices A * B\n");
        printf("5 - Sort all elements of matrix A\n");
        printf("6 - Sort one selected row of matrix A\n");
        printf("7 - Calculate row sums of A and column sums of B\n");
        printf("0 - Exit\n");

        choice = read_choice("Your choice: ", 0, 7);

        switch (choice)
        {
            case 1:
                print_matrix(A, MATRIX_A_SIZE, MATRIX_A_SIZE, "A");
                print_matrix(B, MATRIX_B_ROWS, MATRIX_B_COLS, "B");
                break;

            case 2:
                max_value = find_max_above_diagonal(A, MATRIX_A_SIZE);
                min_value = find_min_above_diagonal(A, MATRIX_A_SIZE);

                printf("\nMaximum above the main diagonal: %d\n", max_value);
                printf("Minimum above the main diagonal: %d\n", min_value);
                break;

            case 3:
                /* Транспонування матриці B: розмір змінюється на MATRIX_B_COLS x MATRIX_B_ROWS */
                result = transpose_matrix(B, MATRIX_B_ROWS, MATRIX_B_COLS);

                if (result == NULL)
                {
                    printf("Error: cannot create transposed matrix.\n");
                }
                else
                {
                    print_matrix(result, MATRIX_B_COLS, MATRIX_B_ROWS, "B transposed");
                    free_matrix(result, MATRIX_B_COLS);
                    result = NULL;
                }
                break;

            case 4:
                /* Добуток A (16x16) * B (16x5) дає матрицю 16x5 */
                result = multiply_matrices(A, MATRIX_A_SIZE, MATRIX_A_SIZE,
                                           B, MATRIX_B_ROWS, MATRIX_B_COLS);

                if (result == NULL)
                {
                    printf("Error: matrix multiplication is not possible.\n");
                }
                else
                {
                    print_matrix(result, MATRIX_A_SIZE, MATRIX_B_COLS, "A * B");
                    free_matrix(result, MATRIX_A_SIZE);
                    result = NULL;
                }
                break;

            case 5:
                sort_matrix(A, MATRIX_A_SIZE);
                printf("\nAll elements of matrix A were sorted.\n");
                print_matrix(A, MATRIX_A_SIZE, MATRIX_A_SIZE, "A sorted");
                break;

            case 6:
                row = read_choice("Enter row number (1...16): ", 1, MATRIX_A_SIZE);
                sort_matrix_row(A, MATRIX_A_SIZE, row - 1);
                printf("\nRow %d was sorted.\n", row);
                print_matrix(A, MATRIX_A_SIZE, MATRIX_A_SIZE, "A");
                break;

            case 7:
                print_row_sums(A, MATRIX_A_SIZE);
                print_column_sums(B, MATRIX_B_ROWS, MATRIX_B_COLS);
                break;

            case 0:
                printf("Program finished.\n");
                break;
        }

    } while (choice != 0);

    /* Звільняємо пам'ять перед виходом із програми */
    free_matrix(A, MATRIX_A_SIZE);
    free_matrix(B, MATRIX_B_ROWS);

    return 0;
}

/* Створення динамічного двовимірного масиву rows x cols */
int **create_matrix(int rows, int cols)
{
    int i;
    int j;
    int **matrix;

    if (rows <= 0 || cols <= 0)
    {
        return NULL;
    }

    matrix = (int **)malloc((size_t)rows * sizeof(int *));
    if (matrix == NULL)
    {
        return NULL;
    }

    for (i = 0; i < rows; i++)
    {
        matrix[i] = (int *)malloc((size_t)cols * sizeof(int));
        if (matrix[i] == NULL)
        {
            for (j = 0; j < i; j++)
            {
                free(matrix[j]);
            }
            free(matrix);
            return NULL;
        }
    }

    return matrix;
}

/* Звільнення пам'яті динамічної матриці */
void free_matrix(int **matrix, int rows)
{
    int i;

    if (matrix == NULL)
    {
        return;
    }

    for (i = 0; i < rows; i++)
    {
        free(matrix[i]);
    }
    free(matrix);
}

/* Ручне введення елементів матриці з клавіатури */
void fill_matrix_manual(int **matrix, int rows, int cols, const char *name)
{
    int i;
    int j;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            printf("Enter %s[%d][%d]: ", name, i, j);
            while (scanf("%d", &matrix[i][j]) != 1)
            {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF)
                {
                }
                printf("Invalid number. Re-enter %s[%d][%d]: ", name, i, j);
            }
        }
    }
}

/* Заповнення випадковими цілими числами в діапазоні [-20; 20] */
void fill_matrix_random(int **matrix, int rows, int cols)
{
    int i;
    int j;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            matrix[i][j] = (rand() % 41) - 20;
        }
    }
}

/* Заповнення за формулою з урахуванням індексів та попереднього елемента */
void fill_matrix_formula(int **matrix, int rows, int cols)
{
    int i;
    int j;
    int prev = 2;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            matrix[i][j] = (i * 3 - j * 2 + prev) % 25;
            prev = matrix[i][j];
        }
    }
}

/* Форматований вивід матриці у консоль */
void print_matrix(int **matrix, int rows, int cols, const char *name)
{
    int i;
    int j;

    printf("\nMatrix %s (%d x %d):\n", name, rows, cols);
    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            printf("%5d ", matrix[i][j]);
        }
        printf("\n");
    }
}

/* Пошук максимального елемента вище головної діагоналі квадратної матриці */
int find_max_above_diagonal(int **matrix, int size)
{
    int i;
    int j;
    int max_val = matrix[0][1];

    for (i = 0; i < size; i++)
    {
        for (j = i + 1; j < size; j++)
        {
            if (matrix[i][j] > max_val)
            {
                max_val = matrix[i][j];
            }
        }
    }

    return max_val;
}

/* Пошук мінімального елемента вище головної діагоналі квадратної матриці */
int find_min_above_diagonal(int **matrix, int size)
{
    int i;
    int j;
    int min_val = matrix[0][1];

    for (i = 0; i < size; i++)
    {
        for (j = i + 1; j < size; j++)
        {
            if (matrix[i][j] < min_val)
            {
                min_val = matrix[i][j];
            }
        }
    }

    return min_val;
}

/* Побудова транспонованої матриці розмірності cols x rows */
int **transpose_matrix(int **matrix, int rows, int cols)
{
    int i;
    int j;
    int **transposed = create_matrix(cols, rows);

    if (transposed == NULL)
    {
        return NULL;
    }

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            transposed[j][i] = matrix[i][j];
        }
    }

    return transposed;
}

/* Множення матриць A (rows_a x cols_a) та B (rows_b x cols_b) */
int **multiply_matrices(int **A, int rows_a, int cols_a,
                       int **B, int rows_b, int cols_b)
{
    int i;
    int j;
    int k;
    int **prod;

    if (cols_a != rows_b)
    {
        return NULL;
    }

    prod = create_matrix(rows_a, cols_b);
    if (prod == NULL)
    {
        return NULL;
    }

    for (i = 0; i < rows_a; i++)
    {
        for (j = 0; j < cols_b; j++)
        {
            int sum = 0;
            for (k = 0; k < cols_a; k++)
            {
                sum += A[i][k] * B[k][j];
            }
            prod[i][j] = sum;
        }
    }

    return prod;
}

/* Сортування усіх елементів квадратної матриці за зростанням */
void sort_matrix(int **matrix, int size)
{
    int total = size * size;
    int i;
    int j;

    for (i = 0; i < total - 1; i++)
    {
        for (j = 0; j < total - 1 - i; j++)
        {
            int r1 = j / size;
            int c1 = j % size;
            int r2 = (j + 1) / size;
            int c2 = (j + 1) % size;

            if (matrix[r1][c1] > matrix[r2][c2])
            {
                int temp = matrix[r1][c1];
                matrix[r1][c1] = matrix[r2][c2];
                matrix[r2][c2] = temp;
            }
        }
    }
}

/* Сортування елементів обраного рядка матриці за зростанням */
void sort_matrix_row(int **matrix, int size, int row_index)
{
    int i;
    int j;

    for (i = 0; i < size - 1; i++)
    {
        for (j = 0; j < size - 1 - i; j++)
        {
            if (matrix[row_index][j] > matrix[row_index][j + 1])
            {
                int temp = matrix[row_index][j];
                matrix[row_index][j] = matrix[row_index][j + 1];
                matrix[row_index][j + 1] = temp;
            }
        }
    }
}

/* Обчислення та виведення сум елементів кожного рядка матриці A */
void print_row_sums(int **matrix, int size)
{
    int i;
    int j;

    printf("\nSums of rows for matrix A:\n");
    for (i = 0; i < size; i++)
    {
        int sum = 0;
        for (j = 0; j < size; j++)
        {
            sum += matrix[i][j];
        }
        printf("Row %d sum = %d\n", i + 1, sum);
    }
}

/* Обчислення та виведення сум елементів кожного стовпця матриці B */
void print_column_sums(int **matrix, int rows, int cols)
{
    int i;
    int j;

    printf("\nSums of columns for matrix B:\n");
    for (j = 0; j < cols; j++)
    {
        int sum = 0;
        for (i = 0; i < rows; i++)
        {
            sum += matrix[i][j];
        }
        printf("Column %d sum = %d\n", j + 1, sum);
    }
}
