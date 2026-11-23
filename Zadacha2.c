#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <locale.h>

double Y(double x);
double V(double x);
double* tabl_func(double (*f)(double), double a, double b, double h);
void sort_func(double* mas, int n, char c);

int main(void)
{
    setlocale(LC_ALL, "RUS");
    double a, b, h;
    double* mas;
    double (*f)(double);
    int choice, n, i;
    char c;

    printf("1 - Y(x)\n");
    printf("2 - V(x)\n");
    printf("Выберите функцию: ");

    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Неверный выбор!\n");
        return 1;
    }

    f = (choice == 1) ? Y : V;

    printf("Введите начало интервала: ");
    if (scanf("%lf", &a) != 1)
        return 1;

    printf("Введите конец интервала: ");
    if (scanf("%lf", &b) != 1)
        return 1;

    printf("Введите шаг: ");
    if (scanf("%lf", &h) != 1)
        return 1;

    if (a >= b || h <= 0 || (choice == 1 && a <= 0)) {
        printf("Неверные значения!\n");
        return 1;
    }

    n = (int)((b - a) / h) + 1;

    if (n <= 0 || n > 1000) {
        printf("Неверное количество элементов!\n");
        return 1;
    }

    mas = tabl_func(f, a, b, h);

    if (mas == NULL) {
        printf("Ошибка выделения памяти!\n");
        return 1;
    }

    printf("\nИсходный массив:\n");
    for (i = 0; i < n; i++)
        printf("%.5lf ", mas[i]);

    printf("\n\nВыберите сортировку:\n");
    printf("a - по возрастанию\n");
    printf("d - по убыванию\n");
    printf("Ваш выбор: ");

    if (scanf(" %c", &c) != 1 || (c != 'a' && c != 'd')) {
        printf("Неверный выбор!\n");
        free(mas);
        return 1;
    }

    sort_func(mas, n, c);

    printf("\nОтсортированный массив:\n");
    for (i = 0; i < n; i++)
        printf("%.5lf ", mas[i]);

    printf("\n");
    free(mas);

    return 0;
}


double Y(double x)
{
    if (x <= 0)
        return NAN;

    return exp((sin(x) * sin(x)) / cbrt(0.2 * pow(x, 8)))
        * log(5.0 * x);
}


double V(double x)
{
    if (x <= 0)
        return (1.0 + x) / cbrt(1.0 + x * x);
    else if (x < 1)
        return 2.0 * exp(-2.0 * x);
    else
        return cbrt(fabs(2.0 - x));
}

double* tabl_func(double (*f)(double), double a, double b, double h)
{
    int n = (int)((b - a) / h) + 1;
    double* mas = malloc(n * sizeof(double));

    if (mas == NULL)
        return NULL;

    for (int i = 0; i < n; i++)
        mas[i] = f(a + i * h);

    return mas;
}


void sort_func(double* mas, int n, char c)
{
    double temp;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if ((c == 'a' && mas[j] > mas[j + 1]) ||
                (c == 'd' && mas[j] < mas[j + 1])) {
                temp = mas[j];
                mas[j] = mas[j + 1];
                mas[j + 1] = temp;
            }
        }
    }
}