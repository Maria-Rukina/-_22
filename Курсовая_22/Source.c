#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <locale.h>
#define _USE_MATH_DEFINES
#include <math.h>
double f(double x);
double inflection_point(double x);
double x_of_y(double x, double y);

void main()
{
	setlocale(LC_ALL, "Rus");

	double x;
	double y;
	int c;
	double q = 1;

	printf("Функция:\n");
	printf("        ___\n");
	printf("       | ln(1 - x),       x < -1\n");
	printf("       |\n");
	printf("       | x^3 + 8\n");
	printf("       | -------,         -1 <= x < 1\n");
	printf("f(x) = |  x + 2\n");
	printf("       |\n");
	printf("       |  17    x^n\n");
	printf("       | E    ------- ,   x >= 1\n");
	printf("       | n=0  n^2 + 1\n");
	printf("       |___\n");

	printf("\nВведите x для вычесления функции f(x): ");
	scanf("%lf", &x);

	printf("\nВведите y для нахождения x: ");
	scanf("%lf", &y);

	do
	{
		printf("\nВыберите операцию:\n 1 - для вычисления f(x)\n 2 - для выведения таблицы\n 3 - для поиска точек перегиба\n 4 - для поиска х от у\n 5 - поиск производной от f(x)\n 0 - выход из программы\n");
		scanf("%d", &c);

		switch (c)
		{
		case 1:
			printf("f(%.1lf) = %lf\n", x, f(x));
			break;
		case 2:
			printf("---------------------------\n|      x     |    f(n)    |\n---------------------------\n");
			for (x = -1; x <= 1; x += q)
				printf("|  %8.1lf  |  %8.3lf  |\n", x, f(x));
			break;
		case 3:
			printf("Точка перегиба: %lf\n", inflection_point(x));
			break;
		case 4:
			printf("x от y = %lf\n", x_of_y(x, y));
			break;
		case 5:
			printf("f(x) = f'(%lf)\n", f(f(x)));
			break;

		default:
			printf("\nНеизвестный символ");
			break;
		}
	} while (c != 0);
}

double f(double x)
{
	double y;

	if (x < -1)//1
	{
		y = log(1 - x);
	}

	else if (x >= -1 && x < 1)//2
	{
		y = (pow(x, 3) + 8) / (x + 2);
	}

	else if (x >= 1)//3
	{
		double sum = 0;
		for (int n = 0; n <= 17; n++)
		{
			double h = pow(x, n);
			double z = pow(n, 2) + 1;
			sum += h / z;
		}
		y = sum;
	}

	return y;
}

double inflection_point(double x)
{
	//точки перегиба
	//сравнивать разницу первого и второго числа, когда меняется знак - точка перегиба
	double min = 0;
	double min2 = 0;
	double q = 1;
	for (x = -1; x <= 1; x += q)
	{
		min = x - (x + q);
		min2 = (x + q) - (x + q + q);
		if (min < 0 && min2 > 0 || min > 0 && min2 < 0) return x;
		else (min = min2);
	}
}

double x_of_y(double x, double y)
{
	if (y < (f(x) + 1) && y >(f(x) - 1)) return x;
}