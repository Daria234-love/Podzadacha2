#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

double f(double x);
void graph(double (*func)(double), double a, double b, char pic[21][61], double* min_y, double* max_y);
double* tabl_func(double (*func)(double), const double* args, int n);
void sort_func(double* m, int n, char c);

int main()
{
    setlocale(LC_ALL, "Russian");

    int choice = 0;
    double a, b, h;
    int type;
    int mode, n = 0;
    double* args = NULL;

    while (1)
    {
        
        printf("МЕНЮ ПРОГРАММЫ:\n");
        printf(" 1. Функция Y(x).Табулирование и построение графика\n");
        printf(" 2. Функция V(x).Формирование массива, вычисление и сортировка\n");
        printf(" 0. Выход\n");
        printf("Выберите действие: ");

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n');
            printf("Ошибка ! Попробуйте снова.\n");
            continue;
        }

        if (choice == 0)
        {
            printf("Выход из программы.\n");
            break;
        }

        switch (choice)
        {
        case 1:
        {
            printf("\n--- Табулирование и построение графика ---\n");
            printf("Выберите тип промежутка:\n");
            printf(" 1. Замкнутый отрезок [a, b]\n");
            printf(" 2. Открытый интервал (a, b)\n");
            printf(" 3. Полуинтервал [a, b)\n");
            printf(" 4. Полуинтервал (a, b]\n");
            printf("Ваш выбор: ");

            if (scanf("%d", &type) != 1 || type < 1 || type > 4)
            {
                while (getchar() != '\n');
                printf("Ошибка: выберите число от 1 до 4!\n");
                break;
            }

            printf("Введите начало интервала (a): ");
            if (scanf("%lf", &a) != 1) { while (getchar() != '\n'); break; }
            printf("Введите конец интервала (b): ");
            if (scanf("%lf", &b) != 1) { while (getchar() != '\n'); break; }
            printf("Введите шаг табулирования (h): ");
            if (scanf("%lf", &h) != 1) { while (getchar() != '\n'); break; }

            if (a >= b || h <= 0 || a <= 0)
            {
                printf("Ошибка: неверно задан интервал или нарушена ОДЗ!\n");
                break;
            }

            int start_i = (type == 2 || type == 4) ? 1 : 0;
            double limit = (type == 2 || type == 3) ? (b - 1e-9) : (b + 1e-9);

            printf("\n%12s | %16s\n", "x", "f(x)");
            printf("----------------------------------------\n");

            for (int i = start_i; ; i++)
            {
                double cur_x = a + i * h;
                if (cur_x > limit) break;

                double res = f(cur_x);
                if (isnan(res))
                    printf("%12.4lf | %16s\n", cur_x, "вне ОДЗ");
                else
                    printf("%12.4lf | %16.6lf\n", cur_x, res);
            }

            printf("\n--- Символьный график функции ---\n");
            char pic[21][61];
            double g_min, g_max;
            graph(f, a, b, pic, &g_min, &g_max);
            printf("Диапазон x: [%.2lf; %.2lf], y: [%.2lf; %.2lf]\n", a, b, g_min, g_max);
            for (int i = 0; i < 21; i++)
            {
                if (i == 0) printf("%7.2lf | ", g_max);
                else if (i == 20) printf("%7.2lf | ", g_min);
                else printf("        | ");
                for (int j = 0; j < 61; j++) putchar(pic[i][j]);
                putchar('\n');
            }
            break;
        }
        case 2:
        {
            printf("\n--- Формирование массива аргументов  ---\n");
            printf("Выберите режим задания аргументов:\n");
            printf(" 1. Ввести набор значений x вручную\n");
            printf(" 2. Задать x_min и шаг h (ровно 10 значений)\n");printf(" 3. Сгенерировать N случайных значений на [x_min, x_max]\n");
            printf("Ваш выбор: ");

            if (scanf("%d", &mode) != 1)
            {
                while (getchar() != '\n');
                break;
            }

            if (mode == 1)
            {
                printf("Введите количество элементов n: ");
                if (scanf("%d", &n) != 1 || n <= 0)
                {
                    while (getchar() != '\n');
                    break;
                }
                args = (double*)malloc(n * sizeof(double));
                if (args == NULL) break;

                printf("Введите %d значений x через пробел: ", n);
                int ok = 1;
                for (int i = 0; i < n; i++)
                {
                    if (scanf("%lf", &args[i]) != 1)
                    {
                        while (getchar() != '\n');
                        ok = 0;
                        break;
                    }
                }
                if (!ok) { free(args); break; }
            }
            else if (mode == 2)
            {
                double xmin, step;
                n = 10;
                printf("Введите x_min и шаг h: ");
                if (scanf("%lf %lf", &xmin, &step) != 2 || step <= 0)
                {
                    while (getchar() != '\n');
                    break;
                }
                args = (double*)malloc(n * sizeof(double));
                if (args == NULL) break;

                for (int i = 0; i < n; i++) args[i] = xmin + i * step;
            }
            else if (mode == 3)
            {
                double xmin, xmax;
                printf("Введите x_min, x_max и количество N: ");
                if (scanf("%lf %lf %d", &xmin, &xmax, &n) != 3 || n <= 0 || xmin >= xmax)
                {
                    while (getchar() != '\n');
                    break;
                }
                args = (double*)malloc(n * sizeof(double));
                if (args == NULL) break;

                for (int i = 0; i < n; i++)
                    args[i] = xmin + ((double)rand() / RAND_MAX) * (xmax - xmin);
            }
            else
            {
                printf("Неверный режим!\n");
                break;
            }

            double* mas = tabl_func(f, args, n);
            if (mas != NULL)
            {
                printf("\nИсходный массив вычисленных значений:\n");
                for (int i = 0; i < n; i++)
                {
                    if (isnan(mas[i]))
                        printf("x = %.3lf -> вне ОДЗ\n", args[i]);
                    else
                        printf("x = %.3lf -> f(x) = %.5lf\n", args[i], mas[i]);
                }

                char sort_c;
                printf("\nВыберите сортировку (a - по возрастанию, d - по убыванию): ");
                while (getchar() != '\n');
                scanf("%c", &sort_c);

                sort_func(mas, n, sort_c);

                printf("\nОтсортированный массив результатов:\n");
                for (int i = 0; i < n; i++)
                {
                    if (isnan(mas[i]))
                        printf("вне ОДЗ\n");
                    else
                        printf("%.5lf\n", mas[i]);
                }
                free(mas);
            }
            if (args != NULL) { free(args); args = NULL; }
            break;
        }
        default:
            printf("Неверный выбор! Попробуйте снова.\n");
        }
    }
    return 0;
}

double f(double x)
{
    if (x <= 0) return NAN;
    return sin(x) / x;
}

void graph(double (*func)(double), double a, double b, char pic[21][61], double* min_y, double* max_y)
{
    double y[61], min, max, x;
    int i, j, row, col;

    for (i = 0; i < 61; i++)
    {
        x = a + (b - a) * i / 60.0;
        y[i] = func(x);
    }

    int first_valid = -1;
    for (i = 0; i < 61; i++)
    {
        if (!isnan(y[i])) { first_valid = i; break; }
    }

    if (first_valid == -1) { *min_y = 0; *max_y = 0; return; }

    min = max = y[first_valid];
    for (i = first_valid + 1; i < 61; i++)
    {
        if (!isnan(y[i]))
        {
            if (y[i] < min) min = y[i];
            if (y[i] > max) max = y[i];
        }
    }

    for (i = 0; i < 21; i++)
    {
        for (j = 0; j < 61; j++) pic[i][j] = ' ';
    }

    if (max - min > 1e-9)
    {
        if (min <= 0 && max >= 0)
        {
            row = (int)(max / (max - min) * 20);
            if (row >= 0 && row <= 20)
                for (j = 0; j < 61; j++) pic[row][j] = '-';
        }
        if (a <= 0 && b >= 0)
        {
            col = (int)((-a) / (b - a) * 60);
            if (col >= 0 && col <= 60)
                for (i = 0; i < 21; i++) pic[i][col] = '|';
        }
        for (i = 0; i < 61; i++)
        {
            if (!isnan(y[i]))
            {
                row = (int)((max - y[i]) / (max - min) * 20);
                if (row >= 0 && row <= 20) pic[row][i] = '*';
            }
        }
    }
    else
    {
        for (i = 0; i < 61; i++) pic[10][i] = '*';
    }

    *min_y = min;
    *max_y = max;
}

double* tabl_func(double (*func)(double), const double* args, int n)
{
    double* m = (double*)malloc(n * sizeof(double));
    if (!m) return NULL;
    for (int i = 0; i < n; i++)
    {
        m[i] = func(args[i]);
    }
    return m;
}

void sort_func(double* m, int n, char c)
{
    int k = 0;
    for (int i = 0; i < n; i++)
    {
        if (!isnan(m[i]))
        {
            double t = m[k];
            m[k] = m[i];
            m[i] = t;
            k++;
        }
    }

    for (int i = 0; i < k - 1; i++)
    {
        for (int j = 0; j < k - i - 1; j++)
        {
            if ((c == 'a' && m[j] > m[j + 1]) || (c == 'd' && m[j] < m[j + 1]))
            {
                double t = m[j];
                m[j] = m[j + 1];
                m[j + 1] = t;
            }
        }
    }
}