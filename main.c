/*
* Курсовой проект «Разработка программы табулирования функции»
 * Подзадача 1. Вариант 26 (Самохина В.Е., 6ИД-261)
 *
 * Y(x) = x * arctg(x) - ln(sqrt(1 + x^2))
 *
 *        | (1 + |x|) / cbrt(1 + x + x^2),             x <= -1
 * V(x) = | 2 * ln(1 + x^2) + x * (1 + cos^4(x)),      -1 < x < 0
 *        | (1 + x)^(3/5),                             x >= 0
 */

#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <float.h>

#define EPS 1e-9
#define GRAPH_WIDTH 60
#define MAX_POINTS 500

double func_y(double x);
double func_v(double x);
double func_value(int choice, double x);
int count_points(double xmin, double xmax, double dx);
void print_table(int choice, double xmin, double xmax, double dx);
void print_graph(int choice, double xmin, double xmax, double dx);

int main(void)
{
    int choice, action;
    double xmin, xmax, dx;
    int n, ch;

    setlocale(LC_CTYPE, "RUS");

    do
    {
        printf("\nТабулирование функции (Вариант 26)\n");
        printf("1 - Y(x)\n");
        printf("2 - V(x)\n");
        printf("0 - выход\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Ошибка: нужно ввести число.\n");
            while ((ch = getchar()) != '\n');
            continue;
        }

        if (choice == 0)
        {
            printf("Работа программы завершена.\n");
            break;
        }

        if (choice != 1 && choice != 2)
        {
            printf("Нет такого пункта меню.\n");
            continue;
        }

        printf("\nЧто сделать с функцией %s?\n",
               (choice == 1) ? "Y(x)" : "V(x)");
        printf("1 - таблица значений\n");
        printf("2 - график\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &action) != 1)
        {
            printf("Ошибка: нужно ввести число.\n");
            while ((ch = getchar()) != '\n');
            continue;
        }

        if (action < 1 || action > 2)
        {
            printf("Нет такого пункта меню.\n");
            continue;
        }

        printf("Введите начало, конец и шаг (xmin xmax dx): ");

        if (scanf("%lf %lf %lf", &xmin, &xmax, &dx) != 3)
        {
            printf("Ошибка: нужно ввести три числа.\n");
            while ((ch = getchar()) != '\n');
            continue;
        }

        if (xmin >= xmax)
        {
            printf("Ошибка: xmin должен быть меньше xmax.\n");
            continue;
        }

        if (dx <= 0.0)
        {
            printf("Ошибка: шаг должен быть больше нуля.\n");
            continue;
        }

        n = count_points(xmin, xmax, dx);

        if (n > MAX_POINTS)
        {
            printf("Слишком много точек. Увеличьте шаг.\n");
            continue;
        }

        if (action == 1)
            print_table(choice, xmin, xmax, dx);
        else
            print_graph(choice, xmin, xmax, dx);

    } while (choice != 0);

    return 0;
}

double func_y(double x)
{
    return x * atan(x) - log(sqrt(1.0 + x * x));
}

double func_v(double x)
{
    double result;
    double num, den, cos_val;

    if (x <= -1.0)
    {
        num = 1.0 + fabs(x);
        den = cbrt(1.0 + x + x * x);
        result = num / den;
    }
    else if (x < 0.0)
    {
        cos_val = cos(x);
        result = 2.0 * log(1.0 + x * x) + x * (1.0 + pow(cos_val, 4.0));
    }
    else
    {
        result = pow(1.0 + x, 3.0 / 5.0);
    }

    return result;
}

double func_value(int choice, double x)
{
    if (choice == 1)
        return func_y(x);
    else
        return func_v(x);
}

int count_points(double xmin, double xmax, double dx)
{
    double steps;
    int n;

    steps = (xmax - xmin) / dx + EPS;

    if (steps >= MAX_POINTS)
        n = MAX_POINTS + 1;
    else
        n = (int)steps + 1;

    return n;
}

void print_table(int choice, double xmin, double xmax, double dx)
{
    double x, y;
    int i, n;

    n = count_points(xmin, xmax, dx);

    printf("\nТаблица значений функции %s\n",
           (choice == 1) ? "Y(x)" : "V(x)");
    printf("+------------+-----------------+\n");
    printf("|      x     |      %s       |\n",
           (choice == 1) ? "Y(x)" : "V(x)");
    printf("+------------+-----------------+\n");

    for (i = 0; i < n; i++)
    {
        x = xmin + i * dx;
        y = func_value(choice, x);

        printf("| %10.4f | %15.6f |\n", x, y);
    }

    printf("+------------+-----------------+\n");
}

void print_graph(int choice, double xmin, double xmax, double dx)
{
    double x, y, ymin, ymax;
    int i, n, col, point_col, axis_col;

    n = count_points(xmin, xmax, dx);

    ymin = DBL_MAX;
    ymax = -DBL_MAX;

    for (i = 0; i < n; i++)
    {
        x = xmin + i * dx;
        y = func_value(choice, x);

        if (y < ymin) ymin = y;
        if (y > ymax) ymax = y;
    }

    if (ymin > 0.0 || ymax < 0.0)
        axis_col = -1;
    else if (ymax - ymin < EPS)
        axis_col = GRAPH_WIDTH / 2;
    else
        axis_col = (int)((0.0 - ymin) / (ymax - ymin)
                         * (GRAPH_WIDTH - 1) + 0.5);

    printf("\nГрафик %s\n", (choice == 1) ? "Y(x)" : "V(x)");
    printf("y от %.4f до %.4f\n\n", ymin, ymax);

    for (i = 0; i < n; i++)
    {
        x = xmin + i * dx;
        y = func_value(choice, x);

        if (ymax - ymin < EPS)
            point_col = GRAPH_WIDTH / 2;
        else
            point_col = (int)((y - ymin) / (ymax - ymin)
                              * (GRAPH_WIDTH - 1) + 0.5);

        printf("%10.4f :", x);

        for (col = 0; col < GRAPH_WIDTH; col++)
        {
            if (col == point_col)
                putchar('*');
            else if (col == axis_col)
                putchar('|');
            else
                putchar(' ');
        }

        printf("\n");
    }
}