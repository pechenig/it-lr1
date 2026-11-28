#include "input.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <errno.h>
#include <limits.h>

#ifdef _WIN32
#include <windows.h>
#endif

/* Налаштування консолі Windows на UTF-8, щоб коректно виводилась кирилиця */
void setupConsole(void) {
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
#endif
}

#ifdef _WIN32
/* Читання рядка з консолі Windows у UTF-8 (fgets некоректно читає кирилицю) */
static int readConsoleLine(char *buffer, size_t size, int *isConsole) {
	HANDLE handle = GetStdHandle(STD_INPUT_HANDLE);
	DWORD mode = 0;

	*isConsole = GetConsoleMode(handle, &mode) ? 1 : 0;
	if (!*isConsole) {
		return INPUT_EOF;
	}

	wchar_t wide[INPUT_LINE_SIZE * 4];
	size_t length = 0;
	int overflow = 0;
	int gotAny = 0;

	for (;;) {
		wchar_t ch = 0;
		DWORD count = 0;

		if (!ReadConsoleW(handle, &ch, 1, &count, NULL) || 0 == count) {
			if (!gotAny) {
				return INPUT_EOF;
			}
			break;
		}
		gotAny = 1;

		if (L'\r' == ch) {
			continue;
		}
		if (L'\n' == ch) {
			break;
		}
		if (26 == ch && 0 == length) {
			return INPUT_EOF;
		}
		if (length < sizeof(wide) / sizeof(wide[0]) - 1) {
			wide[length++] = ch;
		} else {
			overflow = 1;
		}
	}
	wide[length] = L'\0';

	int bytes = WideCharToMultiByte(CP_UTF8, 0, wide, -1, buffer, (int)size, NULL, NULL);
	if (0 == bytes) {
		buffer[0] = '\0';
		overflow = 1;
	}

	return overflow ? INPUT_TOO_LONG : INPUT_OK;
}
#endif

/* Читає один рядок без символу '\n'.
   Повертає INPUT_OK, INPUT_EOF або INPUT_TOO_LONG (залишок рядка відкидається) */
int readLine(char *buffer, size_t size) {
	if (NULL == buffer || 0 == size) {
		return INPUT_EOF;
	}

#ifdef _WIN32
	int isConsole = 0;
	int status = readConsoleLine(buffer, size, &isConsole);
	if (isConsole) {
		return status;
	}
#endif

	if (NULL == fgets(buffer, (int)size, stdin)) {
		return INPUT_EOF;
	}

	size_t length = strlen(buffer);
	if (length > 0 && '\n' == buffer[length - 1]) {
		buffer[--length] = '\0';
		if (length > 0 && '\r' == buffer[length - 1]) {
			buffer[--length] = '\0';
		}
		return INPUT_OK;
	}

	if (feof(stdin)) {
		return INPUT_OK;
	}

	int ch;
	while ((ch = getchar()) != '\n' && ch != EOF);
	return INPUT_TOO_LONG;
}

void trimText(char *text) {
	size_t start = 0;
	size_t length = strlen(text);

	while (start < length && isspace((unsigned char)text[start])) {
		start++;
	}
	while (length > start && isspace((unsigned char)text[length - 1])) {
		length--;
	}

	memmove(text, text + start, length - start);
	text[length - start] = '\0';
}

static void stopOnEof(void) {
	printf("\nВведення перервано. Завершення програми.\n");
	exit(EXIT_FAILURE);
}

/* Зчитує рядок із запрошенням; повертає 1, якщо рядок непорожній */
static int promptLine(const char *prompt, char *line, size_t size) {
	printf("%s", prompt);
	fflush(stdout);

	int status = readLine(line, size);
	if (INPUT_EOF == status) {
		stopOnEof();
	}
	if (INPUT_TOO_LONG == status) {
		printf("Помилка: занадто довгий рядок. Повторіть введення.\n");
		return 0;
	}

	trimText(line);
	if ('\0' == line[0]) {
		printf("Помилка: порожнє введення. Повторіть введення.\n");
		return 0;
	}

	return 1;
}

static int isNumberText(const char *text, int allowReal) {
	for (const char *p = text; *p != '\0'; p++) {
		if (isdigit((unsigned char)*p) || '+' == *p || '-' == *p) {
			continue;
		}
		if (allowReal && ('.' == *p || 'e' == *p || 'E' == *p)) {
			continue;
		}
		return 0;
	}
	return 1;
}

double readDouble(const char *prompt, double min, double max, int integerOnly) {
	char line[INPUT_LINE_SIZE];

	for (;;) {
		if (!promptLine(prompt, line, sizeof(line))) {
			continue;
		}

		for (char *p = line; *p != '\0'; p++) {
			if (',' == *p) {
				*p = '.';
			}
		}

		if (!isNumberText(line, 1)) {
			printf("Помилка: введено не число. Приклад правильного формату: 12.5, -3, 1e-2.\n");
			continue;
		}

		char *end = NULL;
		errno = 0;
		double value = strtod(line, &end);

		if (end == line || *end != '\0') {
			printf("Помилка: введено не число. Приклад правильного формату: 12.5, -3, 1e-2.\n");
			continue;
		}
		if (ERANGE == errno || !isfinite(value)) {
			printf("Помилка: число виходить за межі типу double.\n");
			continue;
		}
		if (value < min || value > max) {
			printf("Помилка: значення має бути в діапазоні [%g; %g].\n", min, max);
			continue;
		}
		if (integerOnly && value != floor(value)) {
			printf("Помилка: потрібно ввести ціле число.\n");
			continue;
		}

		return value;
	}
}

long readInteger(const char *prompt, long min, long max) {
	char line[INPUT_LINE_SIZE];

	for (;;) {
		if (!promptLine(prompt, line, sizeof(line))) {
			continue;
		}

		if (!isNumberText(line, 0)) {
			printf("Помилка: потрібно ввести ціле число без пробілів та інших символів.\n");
			continue;
		}

		char *end = NULL;
		errno = 0;
		long value = strtol(line, &end, 10);

		if (end == line || *end != '\0') {
			printf("Помилка: потрібно ввести ціле число без пробілів та інших символів.\n");
			continue;
		}
		if (ERANGE == errno || value < min || value > max) {
			printf("Помилка: значення має бути цілим числом у діапазоні [%ld; %ld].\n", min, max);
			continue;
		}

		return value;
	}
}
