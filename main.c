#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>

#define SCREENW 60
#define SCREENH 40
#define MAXN 50

typedef double (*TFun)(double);

double funy(double x);
double funv(double x);
double funs(double x);
int outrez(TFun f, double xn, double xk, double h);
int plot(double x0, double x1, TFun f);
double calculate(TFun prtf, double *x, int n);

int main()
{
    int punkt, fchoice, n, i;
    double a, b, h, xval, res;
    double arr[MAXN];
    TFun fptr;

    setlocale(LC_ALL, ".UTF8");

    do
    {
        printf("\nМЕНЮ:\n");
        printf("1 - вычислить значение функции\n");
        printf("2 - табулировать функцию\n");
        printf("3 - построить график функции\n");
        printf("4 - Задание 3 (произведение для 0 < y < 3.2)\n");
        printf("0 - выход\n");
        printf("Выберите пункт: ");
        scanf("%d", &punkt);

        if (punkt >= 1 && punkt <= 4)
        {
            printf("Выберите функцию (1 - Y(x), 2 - V(x), 3 - S(x)): ");
            scanf("%d", &fchoice);

            if (fchoice == 1)
            {
                fptr = funy;
            }
            else if (fchoice == 2)
            {
                fptr = funv;
            }
            else if (fchoice == 3)
            {
                fptr = funs;
            }
            else
            {
                printf("Ошибка: неверный выбор функции\n");
                punkt = -1;
            }
        }

        switch (punkt)
        {
            case -1:
                break;
            case 1:
                printf("Введите x: ");
                scanf("%lf", &xval);
                res = fptr(xval);
                printf("Результат: %.4lf\n", res);
                break;
            case 2:
                printf("Введите a, b и шаг h: ");
                scanf("%lf %lf %lf", &a, &b, &h);
                if (h <= 0.0 || a > b)
                {
                    printf("Ошибка: неверный интервал или шаг\n");
                }
                else
                {
                    outrez(fptr, a, b, h);
                }
                break;
            case 3:
                printf("Введите границы графика (x0 x1): ");
                scanf("%lf %lf", &a, &b);
                if (a >= b)
                {
                    printf("Ошибка: должно быть x0 < x1\n");
                }
                else
                {
                    plot(a, b, fptr);
                }
                break;
            case 4:
                printf("Введите размер массива n (1..%d): ", MAXN);
                scanf("%d", &n);
                if (n < 1 || n > MAXN)
                {
                    printf("Ошибка: неверный размер массива\n");
                }
                else
                {
                    printf("Введите %d элементов массива x:\n", n);
                    for (i = 0; i < n; i++)
                    {
                        scanf("%lf", &arr[i]);
                    }
                    res = calculate(fptr, arr, n);
                    printf("Произведение (0 < y < 3.2): %.4lf\n", res);
                }
                break;
            case 0:
                printf("Выход.\n");
                break;
            default:
                printf("Ошибка: неверный пункт меню\n");
                break;
        }
    } while (punkt != 0);
    return 0;
}

double funy(double x)
{
    if (x <= 0.0)
    {
        return 0.0;
    }
    return log(fabs(sqrt(pow(x, 3))));
}

double funv(double x)
{
    double t;

    if (x > 1.0)
    {
        t = tan(x * x - 1.0);
        if (t < 0.0)
        {
            return 0.0;
        }
        return sqrt(t);
    }
    else if (x >= 0.0)
    {
        return -2.0 * x;
    }
    else
    {
        return exp(cos(x));
    }
}

double funs(double x)
{
    double t;

    if (x == -1.0)
    {
        return 0.0;
    }
    t = (x - 1.0) / (x + 1.0);
    return t + pow(t, 3) / 3.0 + pow(t, 5) / 5.0 + pow(t, 7) / 7.0;
}

int outrez(TFun f, double xn, double xk, double h)
{
    double x;

    for (x = xn; x <= xk + 0.0001; x += h)
    {
        printf("| x = %5.2lf | y = %8.4lf |\n", x, f(x));
    }
    return 0;
}

int plot(double x0, double x1, TFun f)
{
    char screen[SCREENW][SCREENH];
    double x, y[SCREENW];
    double ymin, ymax, hx, hy;
    int i, j, xz, yz;

    hx = (x1 - x0) / (SCREENW - 1);
    ymin = f(x0);
    ymax = ymin;

    for (i = 0, x = x0; i < SCREENW; i++, x += hx)
    {
        y[i] = f(x);
        if (y[i] < ymin)
        {
            ymin = y[i];
        }
        if (y[i] > ymax)
        {
            ymax = y[i];
        }
    }

    hy = (ymax - ymin) / (SCREENH - 1);
    if (hy == 0.0)
    {
        hy = 1.0;
    }
    yz = (int)floor(ymax / hy + 0.5);
    xz = (int)floor((0.0 - x0) / hx + 0.5);

    for (j = 0; j < SCREENH; j++)
    {
        for (i = 0; i < SCREENW; i++)
        {
            if (j == yz && i == xz)
            {
                screen[i][j] = '+';
            }
            else if (j == yz)
            {
                screen[i][j] = '-';
            }
            else if (i == xz)
            {
                screen[i][j] = '|';
            }
            else
            {
                screen[i][j] = ' ';
            }
        }
    }

    for (i = 0; i < SCREENW; i++)
    {
        j = (int)floor((ymax - y[i]) / hy + 0.5);
        if (j >= 0 && j < SCREENH)
        {
            screen[i][j] = '*';
        }
    }

    for (j = 0; j < SCREENH; j++)
    {
        for (i = 0; i < SCREENW; i++)
        {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
    return 0;
}

double calculate(TFun prtf, double *x, int n)
{
    int i, count;
    double y, prod;

    prod = 1.0;
    count = 0;
    for (i = 0; i < n; i++)
    {
        y = prtf(x[i]);
        if (y > 0.0 && y < 3.2)
        {
            prod *= y;
            count++;
        }
    }

    if (count == 0)
    {
        return 0.0;
    }
    return prod;
}