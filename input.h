#ifndef input_h
#define input_h

#include <stddef.h>

#define INPUT_LINE_SIZE 512

#define INPUT_OK 1
#define INPUT_EOF 0
#define INPUT_TOO_LONG -1

void setupConsole(void);

int readLine(char *buffer, size_t size);
void trimText(char *text);

double readDouble(const char *prompt, double min, double max, int integerOnly);
long readInteger(const char *prompt, long min, long max);

#endif /* input_h */
