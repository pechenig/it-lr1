#include <stdio.h>

#include "input.h"
#include "variants.h"

typedef void (*VariantFunction)(void);

static const VariantFunction variants[VARIANT_COUNT] = {
	runVariant1,
	runVariant2,
	runVariant3,
	runVariant4,
	runVariant5,
	runVariant6
};

static void printMenu(void) {
	printf("Варіанти завдань:\n");
	for (int i = 1; i <= VARIANT_COUNT; i++) {
		printf("  %d - %s\n", i, variantFormula(i));
	}
	printf("  0 - вихід\n");
}

int main(void) {
	setupConsole();

	printf("Лабораторна робота №1. Алгоритми множення та ділення\n");
	printf("Дробові числа можна вводити через крапку або кому.\n\n");

	long variant;

	do {
		printMenu();
		variant = readInteger("Оберіть номер варіанта (ціле число від 0 до 6): ", 0, VARIANT_COUNT);

		if (0 != variant) {
			printf("\nВаріант %ld: %s\n", variant, variantFormula((int)variant));
			variants[variant - 1]();
		}
	} while (0 != variant);

	printf("Роботу програми завершено.\n");
	return 0;
}
