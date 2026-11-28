#include "variants.h"
#include "calc.h"
#include "input.h"

#include <stdio.h>
#include <math.h>

static const char *formulas[VARIANT_COUNT] = {
	"Q = A*B / (B + C^2) + Σ(D=0..B) D!",
	"Q = |A*C - B| / C^3 * Σ(D=0..A) 2^D",
	"Q = A * sqrt(B + C) / B + Σ(D=0..C) (A + D)!",
	"Q = (A + B + C) / (100 - B - C) + Σ(D=0..A) 2^(D+A)",
	"Q = (A^2 + B^2) / (B + 5^C) + B!",
	"Q = A! / |2*A + B|",
};

const char *variantFormula(int variant) {
	if (variant < 1 || variant > VARIANT_COUNT) {
		return "";
	}
	return formulas[variant - 1];
}

static void printResult(double q) {
	if (isfinite(q)) {
		printf("\nРезультат: Q = %.10g\n\n", q);
	} else {
		printf("\nПомилка: результат виходить за межі типу double.\n\n");
	}
}

void runVariant1(void) {
	double a = readDouble("Введіть A (дійсне число від -1000000 до 1000000): ", -1e6, 1e6, 0);
	double b = readDouble("Введіть B (ціле число від 0 до 170): ", 0, 170, 1);
	double c;

	for (;;) {
		c = readDouble("Введіть C (дійсне число від -1000000 до 1000000): ", -1e6, 1e6, 0);
		if (b + power(c, 2) != 0.0) {
			break;
		}
		printf("Помилка: знаменник B + C^2 дорівнює 0 (при B = 0 значення C не може бути 0).\n");
	}

	double q = calculateQ1(a, b, c);
	printResult(q);
}

void runVariant2(void) {
	double a = readDouble("Введіть A (ціле число від 0 до 1000): ", 0, 1000, 1);
	double b = readDouble("Введіть B (дійсне число від -1000000 до 1000000): ", -1e6, 1e6, 0);
	double c;

	for (;;) {
		c = readDouble("Введіть C (дійсне число від -1000000 до 1000000, C != 0): ", -1e6, 1e6, 0);
		if (power(c, 3) != 0.0) {
			break;
		}
		printf("Помилка: знаменник C^3 дорівнює 0. Введіть C, відмінне від нуля.\n");
	}

	double q = calculateQ2(a, b, c);
	printResult(q);
}

void runVariant3(void) {
	double a = readDouble("Введіть A (ціле число від 0 до 170): ", 0, 170, 1);
	double b;

	for (;;) {
		b = readDouble("Введіть B (дійсне число від -1000000 до 1000000, B != 0): ", -1e6, 1e6, 0);
		if (b != 0.0) {
			break;
		}
		printf("Помилка: B є знаменником і не може дорівнювати 0.\n");
	}

	double c;
	double maxC = 170.0 - a;
	char prompt[128];
	snprintf(prompt, sizeof(prompt), "Введіть C (ціле число від 0 до %.0f, B + C >= 0): ", maxC);

	for (;;) {
		c = readDouble(prompt, 0, maxC, 1);
		if (b + c >= 0.0) {
			break;
		}
		printf("Помилка: підкореневий вираз B + C від'ємний. Потрібно C >= %g.\n", -b);
	}

	double q = calculateQ3(a, b, c);
	printResult(q);
}

void runVariant4(void) {
	double a = readDouble("Введіть A (ціле число від 0 до 500): ", 0, 500, 1);
	double b = readDouble("Введіть B (дійсне число від -1000000 до 1000000): ", -1e6, 1e6, 0);
	double c;

	for (;;) {
		c = readDouble("Введіть C (дійсне число від -1000000 до 1000000, B + C != 100): ", -1e6, 1e6, 0);
		if (100.0 - b - c != 0.0) {
			break;
		}
		printf("Помилка: знаменник 100 - B - C дорівнює 0. Потрібно B + C != 100.\n");
	}

	double q = calculateQ4(a, b, c);
	printResult(q);
}

void runVariant5(void) {
	double a = readDouble("Введіть A (дійсне число від -1000000 до 1000000): ", -1e6, 1e6, 0);
	double b = readDouble("Введіть B (ціле число від 0 до 170): ", 0, 170, 1);
	double c;

	for (;;) {
		c = readDouble("Введіть C (дійсне число від -300 до 300): ", -300, 300, 0);
		if (b + power(5.0, c) != 0.0) {
			break;
		}
		printf("Помилка: знаменник B + 5^C дорівнює 0.\n");
	}

	double q = calculateQ5(a, b, c);
	printResult(q);
}

void runVariant6(void) {
	double a = readDouble("Введіть A (ціле число від 0 до 170): ", 0, 170, 1);
	double b;

	for (;;) {
		b = readDouble("Введіть B (дійсне число від -1000000 до 1000000, 2*A + B != 0): ", -1e6, 1e6, 0);
		if (absolute(2.0 * a + b) != 0.0) {
			break;
		}
		printf("Помилка: знаменник |2*A + B| дорівнює 0. Потрібно B != %g.\n", -2.0 * a);
	}

	double q = calculateQ6(a, b);
	printResult(q);
}
