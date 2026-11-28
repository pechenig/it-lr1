#include "calc.h"

#include <math.h>

double absolute(double x) {
	return x < 0 ? -x : x;
}

double power(double base, double exponent) {
	if (exponent != floor(exponent) || absolute(exponent) > 100000.0) {
		return pow(base, exponent);
	}

	double result = 1.0;
	double factor = base;
	long n = (long)absolute(exponent);

	while (n > 0) {
		if (n % 2 == 1) {
			result *= factor;
		}
		factor *= factor;
		n /= 2;
	}

	return exponent < 0 ? 1.0 / result : result;
}

double factorial(double n) {
	double result = 1.0;

	for (double i = 2.0; i <= n; i += 1.0) {
		result *= i;
	}

	return result;
}

double squareRoot(double x) {
	return sqrt(x);
}

/* ---------- Варіант 1 ---------- */

double sumFactorials(double n) {
	double sum = 0.0;
	double term = 1.0;

	for (double d = 0.0; d <= n; d += 1.0) {
		if (d > 0.0) {
			term *= d;
		}
		sum += term;
	}

	return sum;
}

double calculateQ1(double a, double b, double c) {
	return a * b / (b + power(c, 2)) + sumFactorials(b);
}

/* ---------- Варіант 2 ---------- */

double sumPowersOfTwo(double n) {
	double sum = 0.0;
	double term = 1.0;

	for (double d = 0.0; d <= n; d += 1.0) {
		sum += term;
		term *= 2.0;
	}

	return sum;
}

double calculateQ2(double a, double b, double c) {
	return absolute(a * c - b) / power(c, 3) * sumPowersOfTwo(a);
}

/* ---------- Варіант 3 ---------- */

double sumShiftedFactorials(double a, double n) {
	double sum = 0.0;
	double term = factorial(a);

	for (double d = 0.0; d <= n; d += 1.0) {
		if (d > 0.0) {
			term *= a + d;
		}
		sum += term;
	}

	return sum;
}

double calculateQ3(double a, double b, double c) {
	return a * squareRoot(b + c) / b + sumShiftedFactorials(a, c);
}

/* ---------- Варіант 4 ---------- */

double sumShiftedPowersOfTwo(double a) {
	double sum = 0.0;
	double term = power(2.0, a);

	for (double d = 0.0; d <= a; d += 1.0) {
		sum += term;
		term *= 2.0;
	}

	return sum;
}

double calculateQ4(double a, double b, double c) {
	return (a + b + c) / (100.0 - b - c) + sumShiftedPowersOfTwo(a);
}

/* ---------- Варіант 5 ---------- */

double calculateQ5(double a, double b, double c) {
	return (power(a, 2) + power(b, 2)) / (b + power(5.0, c)) + factorial(b);
}

/* ---------- Варіант 6 ---------- */

double calculateQ6(double a, double b) {
	return factorial(a) / absolute(2.0 * a + b);
}
