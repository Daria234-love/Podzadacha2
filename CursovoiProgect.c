#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

double task1(double x);
double task2(double x);
void graph(double (*f)(double), double a, double b);
double* tabl_func(double (*f)(double), const double* args, int n);
void sort_func(double* mas, int n, char c);

int main(void)
{
    setlocale(LC_ALL, "RUS");
    int choice;
    double (*f)(double) = NULL;

    printf(" Доброго времени суток!Выберите начальную функцию для расчётов:\n");
    printf("1. Функция Y(x) \n");
    printf("2. Функция V(x) \n");
    printf("Ваш выбор: ");

    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2))
    {
        printf("Ошибка!Некорректный выбор.Завершаю программу.\n");
        return 1;
    }
    f = (choice == 1) ? task1 : task2;

    do
    {
        printf("\n----------------------- НАВИГАЦИЯ ----------------------\n");
        printf(" Активная функция: %s\n", (f == task1) ? "Y(x)" : "V(x)");
        printf(" 1. Вычислить значение функции в одной точке\n");
        printf(" 2. Табулировать функцию и построить график\n");
        printf(" 3. Сформировать массив результатов (3 режима) и отсортировать\n");
        printf(" 4. Переключить функцию (Y <-> V)\n");
        printf(" 5. Выход из программы\n");
        printf("--------------------------------------------------------\n");
        printf("Выберите действие: ");

        if (scanf("%d", &choice) != 1) break;

        switch (choice)
        {
        case 1:
        {
            double x;
            printf("\n--- Вычисление в одной точке ---\n");
            printf("Введите значение аргумента x: ");
            scanf("%lf", &x);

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
            printf("  1. Замкнутый отрезок [a, b]\n");
            printf("  2. Открытый интервал (a, b)\n");
            printf("  3. Полуинтервал [a, b)\n");
            printf("  4. Полуинтервал (a, b]\n");
            printf("Ваш выбор: ");
            scanf("%d", &type);

            printf("Введите начало интервала (a): ");
            scanf("%lf", &a);
            printf("Введите конец интервала (b): ");
            scanf("%lf", &b);
            printf("Введите шаг табулирования (h): ");
            scanf("%lf", &h);

            if (a >= b || h <= 0 || (f == task1 && a <= 0))
            {
                printf("Ошибка: неверно задан интервал или нарушена ОДЗ!\n");
                break;
            }

            int start_i = (type == 2 || type == 4) ? 1 : 0;
            double limit = (type == 2 || type == 3) ? (b - h * 0.01) : (b + h * 0.01);

            printf("\n%12s | %16s\n", "x", "f(x)");
            printf("------------------------------------\n");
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
            graph(f, a, b);
            break;
        }

        case 3:
        {
            int mode, n = 0;
            double* args = NULL;

            printf("\n--- Формирование массива аргументов(ПЗ2) ---\n");
            printf("Выберите режим задания аргументов:\n");
            printf("  1. Ввести набор значений x вручную\n");
            printf("  2. Задать x_min и шаг h (ровно 10 значений)\n");
            printf("  3. Сгенерировать N случайных значений на [x_min, x_max]\n");
            printf("Ваш выбор: ");
            scanf("%d", &mode);

            if (mode == 1)
            {
                printf("Введите количество элементов n: ");
                scanf("%d", &n);
                args = (double*)malloc(n * sizeof(double));
                printf("Введите %d значений x через пробел: ", n);
                for (int i = 0; i < n; i++) scanf("%lf", &args[i]);
            }
            else if (mode == 2)
            {
                double xmin, step;
                n = 10;
                args = (double*)malloc(n * sizeof(double));
                printf("Введите x_min и шаг h: ");
                scanf("%lf %lf", &xmin, &step);
                for (int i = 0; i < n; i++) args[i] = xmin + i * step;
            }
            else if (mode == 3)
            {
                double xmin, xmax;
                printf("Введите x_min, x_max и количество N: ");
                scanf("%lf %lf %d", &xmin, &xmax, &n);
                args = (double*)malloc(n * sizeof(double));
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
                scanf(" %c", &sort_c);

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
    return exp((sin(x) * sin(x)) / cbrt(0.2 * pow(x, 8))) * log(5.0 * x);
}

double task2(double x)
{
    if (x <= 0) return (1.0 + x) / cbrt(1.0 + x * x);
    if (x < 1.0) return 2.0 * exp(-2.0 * x);
    return cbrt(fabs(2.0 - x));
}

void graph(double (*f)(double), double a, double b)
{
    char pic[21][61];
    double y[61], min, max, x;
    int i, j, row, col;

    for (i = 0; i < 61; i++)
    {
        x = a + (b - a) * i / 60.0;
        y[i] = f(x);
    }

    min = max = y[0];
    for (i = 1; i < 61; i++)
    {
        if (y[i] < min) min = y[i];
        if (y[i] > max) max = y[i];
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
            row = (int)((max - y[i]) / (max - min) * 20);
            if (row >= 0 && row <= 20) pic[row][i] = '*';
        }
    }
    else
    {
        for (i = 0; i < 61; i++) pic[10][i] = '*';
    }

    for (i = 0; i < 21; i++)
    {
        for (j = 0; j < 61; j++) putchar(pic[i][j]);
        putchar('\n');
    }
}

double* tabl_func(double (*f)(double), const double* args, int n)
{
    double* m = (double*)malloc(n * sizeof(double));
    if (!m) return NULL;
    for (int i = 0; i < n; i++) m[i] = f(args[i]);
    return m;
}

void sort_func(double* m, int n, char c)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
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