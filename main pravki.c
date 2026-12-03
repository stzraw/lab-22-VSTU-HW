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
    int punkt, fchoice, n, i, ch, ok;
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

        if (scanf("%d", &punkt) != 1)
        {
            while ((ch = getchar()) != '\n' && ch != EOF);
            punkt = -1;
            printf("Ошибка: введите целое число\n");
            continue;
        }

        if (punkt >= 1 && punkt <= 4)
        {
            printf("Выберите функцию (1 - Y(x), 2 - V(x), 3 - S(x)): ");
            if (scanf("%d", &fchoice) != 1)
            {
                while ((ch = getchar()) != '\n' && ch != EOF);
                fchoice = 0;
            }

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
                if (scanf("%lf", &xval) != 1)
                {
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    printf("Ошибка: некорректный ввод x\n");
                }
                else
                {
                    res = fptr(xval);
                    if (!isfinite(res))
                    {
                        printf("Результат: не определено (x вне ОДЗ)\n");
                    }
                    else
                    {
                        printf("Результат: %.4lf\n", res);
                    }
                }
                break;
            case 2:
                printf("Введите a, b и шаг h: ");
                if (scanf("%lf %lf %lf", &a, &b, &h) != 3)
                {
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    printf("Ошибка: некорректный ввод границ или шага\n");
                }
                else if (h <= 0.0 || a > b)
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
                if (scanf("%lf %lf", &a, &b) != 2)
                {
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    printf("Ошибка: некорректный ввод границ\n");
                }
                else if (a >= b)
                {
                    printf("Ошибка: должно быть x0 < x1\n");
                }
                else
                {
                    if (!plot(a, b, fptr))
                    {
                        printf("Ошибка: на заданном интервале функция не определена\n");
                    }
                }
                break;
            case 4:
                printf("Введите размер массива n (1..%d): ", MAXN);
                if (scanf("%d", &n) != 1 || n < 1 || n > MAXN)
                {
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    printf("Ошибка: неверный размер массива\n");
                }
                else
                {
                    ok = 1;
                    printf("Введите %d элементов массива x:\n", n);
                    for (i = 0; i < n; i++)
                    {
                        if (scanf("%lf", &arr[i]) != 1)
                        {
                            while ((ch = getchar()) != '\n' && ch != EOF);
                            ok = 0;
                            break;
                        }
                    }
                    if (!ok)
                    {
                        printf("Ошибка: некорректный ввод элемента массива\n");
                    }
                    else
                    {
                        res = calculate(fptr, arr, n);
                        printf("Произведение (0 < y < 3.2): %.4lf\n", res);
                    }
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
        return NAN;
    }
    return log(fabs(sqrt(pow(x, 3))));
}

double funv(double x)
{
    double t;

    if (x > 1.0)
    {
        if (fabs(cos(x * x - 1.0)) < 1e-12)
        {
            return NAN;
        }
        t = tan(x * x - 1.0);
        if (t < 0.0)
        {
            return NAN;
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

    if (fabs(x + 1.0) < 1e-12)
    {
        return NAN;
    }
    t = (x - 1.0) / (x + 1.0);
    return t + pow(t, 3) / 3.0 + pow(t, 5) / 5.0 + pow(t, 7) / 7.0;
}

int outrez(TFun f, double xn, double xk, double h)
{
    double x, y;

    for (x = xn; x <= xk + 0.0001; x += h)
    {
        y = f(x);
        if (!isfinite(y))
        {
            printf("| x = %5.2lf | y =  не опр. |\n", x);
        }
        else
        {
            printf("| x = %5.2lf | y = %8.4lf |\n", x, y);
        }
    }
    return 0;
}

int plot(double x0, double x1, TFun f)
{
    char screen[SCREENW][SCREENH];
    double x, y[SCREENW];
    double ymin, ymax, hx, hy;
    int i, j, xz, yz, hasvalid;

    hx = (x1 - x0) / (SCREENW - 1);
    hasvalid = 0;
    ymin = 0.0;
    ymax = 0.0;

    for (i = 0, x = x0; i < SCREENW; i++, x += hx)
    {
        y[i] = f(x);
        if (isfinite(y[i]))
        {
            if (!hasvalid)
            {
                ymin = y[i];
                ymax = y[i];
                hasvalid = 1;
            }
            else
            {
                if (y[i] < ymin)
                {
                    ymin = y[i];
                }
                if (y[i] > ymax)
                {
                    ymax = y[i];
                }
            }
        }
    }

    if (!hasvalid)
    {
        return 0;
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
        if (isfinite(y[i]))
        {
            j = (int)floor((ymax - y[i]) / hy + 0.5);
            if (j >= 0 && j < SCREENH)
            {
                screen[i][j] = '*';
            }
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
    return 1;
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
        if (isfinite(y) && y > 0.0 && y < 3.2)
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
