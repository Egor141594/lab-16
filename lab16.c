#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

double *full_elements(double *a, int n)
{
    for (int i = 0; i < n; i++)
        if (scanf("%lf", &a[i]) != 1) return NULL;
    return a;
}

int put_elements(double *a, int n)
{
    for (int i = 0; i < n; i++)
        printf("%g ", a[i]);
    puts("");
    return n;
}

int operation(void)
{
    int k;
    puts("1. Удвоить             2. Прибавить 1 к каждому второму");
    puts("3. Обнулить минусы     4. Возвести в квадрат");
    puts("5. Разделить на 10     6. Сменить знак");
    puts("7. Вычесть число       8. Отбросить дробную часть");
    puts("9. Чётные заменить на 1   10. Округлить вверх");
    puts("11. Прибавить последний   12. Заменить нули номерами");
    printf("Номер операции: ");
    if (scanf("%d", &k) != 1 || k < 1 || k > 12) return 0;
    return k;
}

double change(double x, int i, int k, double c)
{
    switch (k)
    {
    case 1:
        return 2 * x;
    case 2:
        return x + i % 2;
    case 3:
        return x < 0 ? 0 : x;
    case 4:
        return x * x;
    case 5:
        return x / 10;
    case 6:
        return -x;
    case 7:
        return x - c;
    case 8:
        return trunc(x);
    case 9:
        return fmod(x, 2) == 0 ? 1 : x;
    case 10:
        return ceil(x);
    case 11:
        return x + c;
    case 12:
        return x == 0 ? i + 1 : x;
    }
    return x;
}

double *calc_elements(double *a, int n)
{
    int k = operation();
    double c = a[n - 1];
    if (!k) return NULL;
    if (k == 7)
    {
        printf("Вычитаемое: ");
        if (scanf("%lf", &c) != 1) return NULL;
    }
    for (int i = 0; i < n; i++)
        a[i] = change(a[i], i, k, c);
    return a;
}

double *random_array(int n, double range)
{
    double *a = malloc(n * sizeof(double));
    if (a)
        for (int i = 0; i < n; i++)
            a[i] = range * (2.0 * rand() / RAND_MAX - 1);
    return a;
}
int maximum(double *a, int n)
{
    int k = 0;
    for (int i = 1; i < n; i++)
        if (a[i] > a[k]) k = i;
    return k;
}
int delete_k(double *a, int n, int k)
{
    for (int i = k; i < n - 1; i++)
        a[i] = a[i + 1];
    return n - 1;
}
void edit(int n)
{
    double *a = random_array(n, 1);
    if (!a) return;
    puts("Исходный массив");
    put_elements(a, n);
    for (int i = 0; i < 2; i++)
        n = delete_k(a, n, maximum(a, n));
    puts("После удаления двух максимальных");
    put_elements(a, n);
    int k = maximum(a, n);
    for (int i = n; i > k; i--)
        a[i] = a[i - 1];
    a[k] = -999;
    puts("Вставка перед максимумом");
    put_elements(a, n + 1);
    free(a);
}
double *join(double *a, int n, double *b, int m, double *c, int l, int *h)
{
    double *d = malloc((n + m + l) * sizeof(double));
    if (!d) return NULL;
    int k = 0;
    for (int i = 0; i < n; i++)
        d[k++] = a[i] - trunc(a[i]);
    for (int i = 0; i < m; i++)
        d[k++] = trunc(b[i]);
    for (int i = 0; i < l; i++)
        if (c[i] < 0) d[k++] = c[i];
    *h = k;
    return d;
}
void homework(void)
{
    int n = 10 + rand() % 41, m = 10 + rand() % 41, l = 10 + rand() % 41, h = 0;
    double *a = random_array(n, 10), *b = random_array(m, 10), *c = random_array(l, 10);
    if (a && b && c)
    {
        double *d = join(a, n, b, m, c, l, &h);
        puts("A");
        put_elements(a, n);
        puts("B");
        put_elements(b, m);
        puts("C");
        put_elements(c, l);
        if (d)
        {
            puts("D");
            put_elements(d, h);
            free(d);
        }
    }
    free(a);
    free(b);
    free(c);
}
int main(void)
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    srand((unsigned)time(NULL));
    int k, n;
    while (1)
    {
        puts("1. Преобразование  2. Удаление и вставка (5)  3. ДЗ (23)  0. Выход");
        if (scanf("%d", &k) != 1 || !k) break;
        if (k == 3)
        {
            homework();
            continue;
        }
        if (k != 1 && k != 2) continue;
        printf("Размер массива: ");
        if (scanf("%d", &n) != 1 || n < 1 || n > 100000) return 1;
        if (k == 2)
        {
            if (n < 3)
                puts("Нужно хотя бы три элемента");
            else
                edit(n);
            continue;
        }
        double *a = malloc(n * sizeof(double)), *b = malloc(n * sizeof(double));
        puts("Введите элементы");
        if (a && b && full_elements(a, n))
        {
            memcpy(b, a, n * sizeof(double));
            if (calc_elements(b, n))
            {
                puts("Исходный массив");
                put_elements(a, n);
                puts("Результат");
                put_elements(b, n);
            }
        }
        free(a);
        free(b);
    }
    return 0;
}
