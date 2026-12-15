#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#include <time.h>

double task1(double x);
double task2(double x);
int graph(double (*f)(double), double a, double b, int type,
    char pic[21][61], double* min_y, double* max_y);
double* tabl_func(double (*f)(double), const double* args, int n);
void sort_func(double* mas, int n, char c);

int main(void)
{
    setlocale(LC_ALL, "RUS");
    srand((unsigned int)time(NULL));

    int choice;
    int read_count;
    double (*f)(double) = NULL;

    printf("Доброго времени суток! Выберите начальную функцию для расчётов:\n");
    printf("1. Y(x) = exp((sin(x) * sin(x) / cbrt(0.2 * x^8)) * ln(5 * x)), x > 0\n");
    printf("2. V(x): (1 + x) / cbrt(1 + x^2), x <= 0;\n");
    printf("   2 * exp(-2 * x), 0 < x < 1; cbrt(|2 - x|), x >= 1\n");
    printf("Ваш выбор: ");
    read_count = scanf("%d", &choice);
    if (read_count != 1 || (choice != 1 && choice != 2))
    {
        printf("Ошибка! Некорректный выбор. Завершаю программу.\n");
        return 1;
    }
    f = (choice == 1) ? task1 : task2;

    do
    {
        printf("\n----------------------- НАВИГАЦИЯ -----------------------\n");
        printf("Активная функция: %s\n", (f == task1) ? "Y(x)" : "V(x)");
        if (f == task1)
            printf("Y(x) = exp((sin(x) * sin(x) / cbrt(0.2 * x^8)) * ln(5 * x)), x > 0\n");
        else
            printf("V(x) = (1 + x) / cbrt(1 + x^2), x <= 0; 2 * exp(-2 * x), 0 < x < 1; cbrt(|2 - x|), x >= 1\n");
        printf("1. Вычислить значение функции в одной точке\n");
        printf("2. Табулировать функцию и построить график\n");
        printf("3. Сформировать массив результатов (3 режима) и отсортировать\n");
        printf("4. Переключить функцию (Y <-> V)\n");
        printf("5. Выход из программы\n");
        printf("--------------------------------------------------------\n");
        printf("Выберите действие: ");
        read_count = scanf("%d", &choice);
        if (read_count != 1)
            break;

        switch (choice)
        {
        case 1:
        {
            double x;
            printf("\n--- Вычисление в одной точке ---\n");
            printf("Введите значение аргумента x: ");
            read_count = scanf("%lf", &x);
            if (read_count != 1)
            {
                printf("Ошибка: введите число!\n");
                return 1;
            }

            double res = f(x);
            if (isnan(res))
                printf("Результат: точка x = %.4lf не входит в ОДЗ!\n", x);
            else
                printf("Результат: f(%.4lf) = %.6lf\n", x, res);
            break;
        }
        case 2:
        {
            double a, b, h;
            int type;
            printf("\n--- Табулирование и построение графика (ПЗ1) ---\n");
            printf("Выберите тип промежутка:\n");
            printf("1. Замкнутый отрезок [a, b]\n");
            printf("2. Открытый интервал (a, b)\n");
            printf("3. Полуинтервал [a, b)\n");
            printf("4. Полуинтервал (a, b]\n");
            printf("Ваш выбор: ");
            read_count = scanf("%d", &type);
            if (read_count != 1)
            {
                printf("Ошибка ввода типа промежутка.\n");
                return 1;
            }

            printf("Введите начало интервала (a): ");
            read_count = scanf("%lf", &a);
            if (read_count != 1)
            {
                printf("Ошибка ввода a.\n");
                return 1;
            }
            printf("Введите конец интервала (b): ");
            read_count = scanf("%lf", &b);
            if (read_count != 1)
            {
                printf("Ошибка ввода b.\n");
                return 1;
            }
            printf("Введите шаг табулирования (h): ");
            read_count = scanf("%lf", &h);
            if (read_count != 1)
            {
                printf("Ошибка ввода h.\n");
                return 1;
            }if (type < 1 || type > 4 || a >= b || h <= 0 ||
                !isfinite(a) || !isfinite(b) || !isfinite(h) ||
                (f == task1 && (a < 0 || (a == 0 && (type == 1 || type == 3)))))
            {
                printf("Ошибка: неверно задан интервал или нарушена ОДЗ!\n");
                break;
            }

            int start_i = (type == 2 || type == 4) ? 1 : 0;
            double tol = 1e-9;

            printf("\n%12s | %16s\n", "x", "f(x)");
            printf("----------------------------------------\n");
            for (int i = start_i; ; i++)
            {
                double cur_x = a + i * h;
                if (type == 2 || type == 3)
                {
                    if (cur_x >= b - tol)
                        break;
                }
                else
                {
                    if (cur_x > b + tol)
                        break;
                    if (fabs(cur_x - b) < tol)
                        cur_x = b;
                }

                double res = f(cur_x);
                if (isnan(res))
                    printf("%12.4lf | %16s\n", cur_x, "вне ОДЗ");
                else
                    printf("%12.4lf | %16.6lf\n", cur_x, res);
            }

            printf("\n--- Символьный график функции ---\n");
            char pic[21][61];
            double min_y, max_y;
            int graph_ok = graph(f, a, b, type, pic, &min_y, &max_y);
            if (graph_ok)
            {
                printf("Диапазон значений: y от %.3lf до %.3lf\n", min_y, max_y);
                for (int i = 0; i < 21; i++)
                {
                    if (i == 0) printf("%10.3lf | ", max_y);
                    else if (i == 20) printf("%10.3lf | ", min_y);
                    else printf("           | ");
                    for (int j = 0; j < 61; j++)
                        putchar(pic[i][j]);
                    putchar('\n');
                }
            }
            else
                printf("Нет допустимых значений для построения графика.\n");
            break;
        }
        case 3:
        {
            int mode, n = 0;
            double* args = NULL;
            printf("\n--- Формирование массива аргументов (ПЗ2) ---\n");
            printf("Выберите режим задания аргументов:\n");
            printf("1. Ввести набор значений x вручную\n");
            printf("2. Задать x_min и шаг h (ровно 10 значений)\n");
            printf("3. Сгенерировать N случайных значений на [x_min, x_max]\n");
            printf("Ваш выбор: ");
            read_count = scanf("%d", &mode);
            if (read_count != 1)
            {
                printf("Ошибка ввода режима.\n");
                return 1;
            }

            if (mode == 1)
            {
                printf("Введите количество элементов n: ");
                read_count = scanf("%d", &n);
                if (read_count != 1)
                {
                    printf("Ошибка ввода количества.\n");
                    return 1;
                }
                if (n <= 0)
                {
                    printf("Ошибка: количество элементов должно быть больше нуля.\n");
                    break;
                }

                args = (double*)malloc(n * sizeof(double));
                if (args == NULL)
                {
                    printf("Ошибка: не удалось выделить память для массива.\n");
                    break;
                }
                printf("Введите %d значений x через пробел: ", n);
                for (int i = 0; i < n; i++)
                {
                    read_count = scanf("%lf", &args[i]);
                    if (read_count != 1)
                    {
                        printf("Ошибка ввода числа.\n");
                        free(args);
                        return 1;
                    }
                }
            }
            else if (mode == 2)
            {
                double xmin, step;
                n = 10;
                printf("Введите x_min и шаг h: ");
                read_count = scanf("%lf %lf", &xmin, &step);
                if (read_count != 2)
                {
                    printf("Ошибка ввода x_min или шага.\n");
                    return 1;
                }
                if (!isfinite(xmin) || !isfinite(step) || step <= 0)
                {
                    printf("Ошибка: некорректный x_min или шаг.\n");
                    break;
                }

                args = (double*)malloc(n * sizeof(double));
                if (args == NULL)
                {
                    printf("Ошибка: не удалось выделить память для массива.\n");
                    break;
                }
                for (int i = 0; i < n; i++)
                    args[i] = xmin + i * step;
            }
            else if (mode == 3)
            {
                double xmin, xmax;
                printf("Введите x_min, x_max и количество N: ");
                read_count = scanf("%lf %lf %d", &xmin, &xmax, &n);
                if (read_count != 3)
                {
                    printf("Ошибка ввода границ или количества.\n");
                    return 1;
                }
                if (!isfinite(xmin) || !isfinite(xmax) || xmin >= xmax || n <= 0)
                {
                    printf("Ошибка: нужны x_min < x_max и N > 0.\n");
                    break;
                }

                args = (double*)malloc(n * sizeof(double));
                if (args == NULL)
                {
                    printf("Ошибка: не удалось выделить память для массива.\n");
                    break;
                }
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
                        printf("x = %8.3lf -> вне ОДЗ\n", args[i]);
                    else
                        printf("x = %8.3lf -> f(x) = %10.5lf\n", args[i], mas[i]);
                }

                char sort_c;
                printf("\nВыберите сортировку (a - по возрастанию, d - по убыванию): ");
                read_count = scanf(" %c", &sort_c);
                if (read_count != 1)
                {
                    printf("Ошибка ввода сортировки.\n");
                    free(mas);
                    free(args);
                    return 1;
                }

                sort_func(mas, n, sort_c);
                printf("Отсортированный массив результатов:\n");
                for (int i = 0; i < n; i++)
                {
                    if (isnan(mas[i])) printf("вне_ОДЗ ");
                    else printf("%.5lf ", mas[i]);
                }
                printf("\n");
                free(mas);
            }
            free(args);
            break;
        }
        case 4:
            f = (f == task1) ? task2 : task1;
            printf("\nАктивная функция успешно изменена на %s!\n", (f == task1) ? "Y(x)" : "V(x)");
            break;
        case 5:
            printf("\nСпасибо за использование программы! До свидания.\n");
            break;
        default:
            printf("\nНеверный пункт меню, попробуйте снова.\n");
        }
    } while (choice != 5);

    return 0;
}

double task1(double x)
{
    if (x <= 0) return NAN;
    return exp(sin(x) * sin(x) / cbrt(0.2 * pow(x, 8)) * log(5.0 * x));
}

double task2(double x)
{
    if (x <= 0) return (1.0 + x) / cbrt(1.0 + x * x);
    if (x < 1.0) return 2.0 * exp(-2.0 * x);
    return cbrt(fabs(2.0 - x));
}

int graph(double (*f)(double), double a, double b, int type,
    char pic[21][61], double* min_y, double* max_y) {
    double y[61], min, max, x;
    int i, j, row, col;
    int first_valid = -1;

    for (i = 0; i < 61; i++)
    {
        x = a + (b - a) * i / 60.0;

        if ((i == 0 && (type == 2 || type == 4)) ||
            (i == 60 && (type == 2 || type == 3)))
            y[i] = NAN;
        else
            y[i] = f(x);

        if (first_valid == -1 && isfinite(y[i]))
            first_valid = i;
    }

    if (first_valid == -1)
        return 0;

    min = max = y[first_valid];
    for (i = first_valid + 1; i < 61; i++)
    {
        if (isfinite(y[i]))
        {
            if (y[i] < min) min = y[i];
            if (y[i] > max) max = y[i];
        }
    }

    for (i = 0; i < 21; i++)
        for (j = 0; j < 61; j++)
            pic[i][j] = ' ';

    if (max - min > 1e-9)
    {
        if (min <= 0 && max >= 0)
        {
            row = (int)(max / (max - min) * 20);
            if (row >= 0 && row <= 20)
                for (j = 0; j < 61; j++)
                    pic[row][j] = '-';
        }

        if (a <= 0 && b >= 0)
        {
            col = (int)((-a) / (b - a) * 60);
            if (col >= 0 && col <= 60)
                for (i = 0; i < 21; i++)
                    pic[i][col] = '|';
        }

        for (i = 0; i < 61; i++)
        {
            if (isfinite(y[i]))
            {
                row = (int)((max - y[i]) / (max - min) * 20);
                if (row >= 0 && row <= 20)
                    pic[row][i] = '*';
            }
        }
    }
    else
    {
        for (i = 0; i < 61; i++)
            if (isfinite(y[i]))
                pic[10][i] = '*';
    }

    *min_y = min;
    *max_y = max;
    return 1;
}

double* tabl_func(double (*f)(double), const double* args, int n)
{
    double* m = (double*)malloc(n * sizeof(double));
    if (m == NULL)
        return NULL;

    for (int i = 0; i < n; i++)
        m[i] = f(args[i]);

    return m;
}

void sort_func(double* m, int n, char c)
{
    int valid_n = 0;

    for (int i = 0; i < n; i++)
    {
        if (!isnan(m[i]))
        {
            double t = m[valid_n];
            m[valid_n] = m[i];
            m[i] = t;
            valid_n++;
        }
    }

    for (int i = 0; i < valid_n - 1; i++)
    {
        for (int j = 0; j < valid_n - i - 1; j++)
        {
            if ((c == 'a' && m[j] > m[j + 1]) ||
                (c == 'd' && m[j] < m[j + 1]))
            {
                double t = m[j];
                m[j] = m[j + 1];
                m[j + 1] = t;
            }
        }
    }
}