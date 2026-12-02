#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define MAXR 30
#define BUF (2 * MAXR + 3)

// Задание 1 (вариант 22)
// F1(x) = x^2 - 3x + 9 при x <= 3;  1 / (x^3 + 3) при x > 3
double f1(double x) {
    if (x <= 3)
        return x * x - 3 * x + 9;
    return 1.0 / (x * x * x + 3);
}

// F2(x) = x * e^(sin(x^2))
double f2(double x) {
    return x * exp(sin(x * x));
}

void Task1() {
    double x, a, b;
    int n;

    printf("\nЗадание 1\n");
    printf("Введите x: ");
    scanf("%lf", &x);

    a = f1(x);
    b = f2(x);

    do {
        printf("\n1 - первая функция");
        printf("\n2 - вторая функция");
        printf("\n3 - произведение");
        printf("\n4 - разность квадратов");
        printf("\n5 - удвоенная сумма");
        printf("\n0 - назад\n");
        scanf("%d", &n);

        switch (n) {
        case 1: printf("f1 = %lf\n", a); break;
        case 2: printf("f2 = %lf\n", b); break;
        case 3: printf("произведение = %lf\n", a * b); break;
        case 4: printf("разность квадратов = %lf\n", a * a - b * b); break;
        case 5: printf("удвоенная сумма = %lf\n", 2 * (a + b)); break;
        }
    } while (n != 0);
}

// Задание 2
double SinN(double x, int n) {
    double sum = 0;
    double a;

    x = remainder(x, 2 * 3.141592653589793);
    a = x;

    for (int i = 0; i < n; i++) {
        sum += a;
        a = -a * x * x / ((2 * i + 2) * (2 * i + 3));
    }

    return sum;
}

double SinEps(double x, double eps) {
    double sum = 0;
    double a;

    x = remainder(x, 2 * 3.141592653589793);
    a = x;

    for (int i = 0; i < 1000; i++) {
        if (fabs(a) < eps)
            break;

        sum += a;
        a = -a * x * x / ((2 * i + 2) * (2 * i + 3));
    }

    return sum;
}

void Task2() {
    double x, eps;
    int n;

    printf("\nЗадание 2\n");
    printf("Введите x в радианах: ");
    scanf("%lf", &x);

    printf("Введите N: ");
    scanf("%d", &n);

    printf("Введите точность: ");
    scanf("%lf", &eps);

    if (n < 1 || n > 1000 || eps <= 0) {
        printf("Неверные данные\n");
        return;
    }

    printf("\nБиблиотечный sin = %.8lf", sin(x));
    printf("\nРяд из N членов = %.8lf", SinN(x, n));
    printf("\nРяд с точностью = %.8lf\n", SinEps(x, eps));
}

// Задание 3 (вариант 22): дельтоид, только контур, параметры R и a
// Диагональ дельтоида - диаметр окружности, боковые углы прямые:
// b = sqrt(4R^2 - a^2), S = a * b

double SideB(int R, int a) {
    return sqrt(4.0 * R * R - (double)a * a);
}

void Line(char buf[BUF][BUF], int x0, int y0, int x1, int y1, char c) {
    int dx = x1 - x0, dy = y1 - y0;
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

    if (steps == 0) {
        buf[y0][x0] = c;
        return;
    }
    for (int i = 0; i <= steps; i++) {
        int x = (int)lround(x0 + (double)dx * i / steps);
        int y = (int)lround(y0 + (double)dy * i / steps);
        buf[y][x] = c;
    }
}

void DZ(char symbol, int R, int a) {
    static char buf[BUF][BUF];
    double b = SideB(R, a);
    double h = a * b / (2.0 * R);
    int hr = (int)lround(h);
    int ix = (int)lround(a * (double)a / (2.0 * R));
    int rows = 2 * hr + 1;
    int cols = 2 * R + 1;

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            buf[i][j] = ' ';

    Line(buf, 0, hr, ix, 0, symbol);
    Line(buf, ix, 0, cols - 1, hr, symbol);
    Line(buf, cols - 1, hr, ix, rows - 1, symbol);
    Line(buf, ix, rows - 1, 0, hr, symbol);

    printf("\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            printf("%c ", buf[i][j]);
        printf("\n");
    }
}

double Area(int R, int a) {
    return a * SideB(R, a);
}

int Compare(int R1, int a1, int R2, int a2) {
    return (int)lround(Area(R1, a1) - Area(R2, a2));
}

int Correct(int R, int a) {
    return R >= 1 && R <= MAXR && a >= 1 && a < 2 * R;
}

void Task3() {
    int R, a, n;
    char symbol;

    printf("\nЗадание 3. Дельтоид\n");
    printf("Введите R: ");
    scanf("%d", &R);
    printf("Введите a: ");
    scanf("%d", &a);

    if (!Correct(R, a)) {
        printf("Неверные размеры\n");
        return;
    }

    do {
        printf("\n1 - найти площадь");
        printf("\n2 - определение фигуры");
        printf("\n3 - нарисовать фигуру");
        printf("\n4 - сравнить с другим дельтоидом");
        printf("\n0 - назад\n");
        scanf("%d", &n);

        switch (n) {
        case 1:
            printf("b = %.3lf\n", SideB(R, a));
            printf("Площадь = %.3lf\n", Area(R, a));
            break;

        case 2:
            printf("Дельтоид - четырёхугольник с двумя парами равных ");
            printf("соседних сторон,\nвписанный в окружность радиуса R. ");
            printf("Его диагональ равна диаметру,\nа два угла прямые: ");
            printf("b = sqrt(4R^2 - a^2), S = a * b.\n");
            break;

        case 3:
            printf("Введите символ: ");
            scanf(" %c", &symbol);
            DZ(symbol, R, a);
            break;

        case 4: {
            int R2, a2, d;
            printf("Введите R второй фигуры: ");
            scanf("%d", &R2);
            printf("Введите a второй фигуры: ");
            scanf("%d", &a2);
            if (!Correct(R2, a2)) {
                printf("Неверные размеры\n");
                break;
            }
            d = Compare(R, a, R2, a2);
            if (d > 0)
                printf("Первая фигура больше на %d\n", d);
            else if (d < 0)
                printf("Вторая фигура больше на %d\n", -d);
            else
                printf("Площади равны\n");
            break;
        }
        }
    } while (n != 0);
}

int main() {
    int n;

#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    setlocale(LC_ALL, "RU");

    do {
        printf("\nПрактическая работа №10");
        printf("\n1 - Задание 1");
        printf("\n2 - Задание 2");
        printf("\n3 - Задание 3");
        printf("\n0 - выход\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &n) != 1)
            return 1;

        switch (n) {
        case 1: Task1(); break;
        case 2: Task2(); break;
        case 3: Task3(); break;
        case 0: printf("Выход\n"); break;
        default: printf("Нет такого пункта\n");
        }

    } while (n != 0);

    return 0;
}
