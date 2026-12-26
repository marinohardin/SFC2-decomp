// Unit:      unsorted/fn_006C3000.cpp
// Functions: 0x006c3040 to 0x006c3f80, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdlib.h>
#include <string.h>

int fn_006c2fe0(int *buffer, int length);

// FUNCTION: STARFLEETOP 0x006c3040
int fn_006c3040(int *object, const char *text)
{
	if (object[1] == 2)
		return 1;
	int length = strlen(text);
	if (!fn_006c2fe0(object + 0x114 / 4, length + 2))
		return 0;
	memcpy((char *)object[0x114 / 4] + object[0x118 / 4], text, length);
	object[0x118 / 4] += length;
	((char *)object[0x114 / 4])[object[0x118 / 4]] = '\r';
	object[0x118 / 4]++;
	((char *)object[0x114 / 4])[object[0x118 / 4]] = '\n';
	object[0x118 / 4]++;
	return 1;
}

#include <stdarg.h>
#include <stdio.h>

extern char g_00c7cdfc[];

// FUNCTION: STARFLEETOP 0x006c30f0
int fn_006c30f0(int *object, const char *format, ...)
{
	if (object[1] == 2)
		return 1;
	va_list args;
	va_start(args, format);
	int length = vsprintf(g_00c7cdfc, format, args);
	va_end(args);
	if (length != -1)
		g_00c7cdfc[length] = 0;
	else
		g_00c7cdfc[4096] = 0;
	return fn_006c3040(object, g_00c7cdfc);
}

int fn_006c3230(const char *text, int *message);

// FUNCTION: STARFLEETOP 0x006c3150
int fn_006c3150(const char *text, int *message)
{
	char *copy = (char *)malloc(strlen(text) + 1);
	if (!copy)
		return 0;
	strcpy(copy, text);
	char *tail;
	if (*copy == ':') {
		*copy = 0;
		tail = copy + 1;
	}
	else {
		tail = strstr(copy, " :");
		if (tail) {
			*tail = 0;
			tail += 2;
		}
	}
	char *token = strtok(copy, " ");
	while (token) {
		if (!fn_006c3230(token, message)) {
			free(copy);
			return 0;
		}
		token = strtok(NULL, " ");
	}
	if (tail && !fn_006c3230(tail, message)) {
		free(copy);
		return 0;
	}
	free(copy);
	return 1;
}

// FUNCTION: STARFLEETOP 0x006c3230
int fn_006c3230(const char *text, int *message)
{
	char **args = (char **)realloc((void *)message[8], (message[9] + 1) * sizeof(char *));
	if (!args)
		return 0;
	message[8] = (int)args;
	char *copy = (char *)malloc(strlen(text) + 1);
	if (!copy)
		return 0;
	strcpy(copy, text);
	((char **)message[8])[message[9]] = copy;
	message[9]++;
	return 1;
}

int fn_006c3300(int *object);

// FUNCTION: STARFLEETOP 0x006c32c0
int *fn_006c32c0(int *object)
{
	if (object[1] == 2)
		return NULL;
	if (!object[0x10c / 4])
		return NULL;
	if (!fn_006c3300(object))
		return NULL;
	return object + 0x120 / 4;
}

// FUNCTION: STARFLEETOP 0x006c38a0
int fn_006c38a0(char *prefix, int *message)
{
	char *user = NULL, *host = NULL;
	int nickLength = 0, userLength = 0, hostLength = 0;
	if (!prefix || !*prefix)
		return 0;
	char *p = prefix;
	while (*p) {
		if (*p != '!') {
			p++;
			nickLength++;
		}
		else {
			user = ++p;
			while (*p) {
				if (*p != '@') {
					p++;
					userLength++;
				}
				else {
					host = ++p;
					while (*p) {
						p++;
						hostLength++;
					}
				}
			}
		}
	}
	if (nickLength) {
		char *src = prefix;
		message[2] = (int)malloc(nickLength + 1);
		if (message[2]) {
			memcpy((void *)message[2], src, nickLength);
			((char *)message[2])[nickLength] = 0;
		}
	}
	else
		message[2] = 0;
	if (userLength) {
		char *src = user;
		message[3] = (int)malloc(userLength + 1);
		if (message[3]) {
			memcpy((void *)message[3], src, userLength);
			((char *)message[3])[userLength] = 0;
		}
	}
	else
		message[3] = 0;
	if (hostLength) {
		char *src = host;
		message[4] = (int)malloc(hostLength + 1);
		if (message[4]) {
			memcpy((void *)message[4], src, hostLength);
			((char *)message[4])[hostLength] = 0;
		}
	}
	else
		message[4] = 0;
	return 1;
}

struct fn_006c1510_pool;
fn_006c1510_pool *fn_006c1510(unsigned long size, unsigned long count, void (*param)(void *));
void fn_006c3a30(void *entry);

// FUNCTION: STARFLEETOP 0x006c3a00
int fn_006c3a00(int chat)
{
	fn_006c1510_pool *pool = fn_006c1510(24, 128, fn_006c3a30);
	((int *)chat)[0x390 / 4] = (int)pool;
	return pool != NULL;
}

int fn_006cc900(fn_006c1510_pool *pool);
void *fn_006c15c0(fn_006c1510_pool *pool, int index);
void fn_006c1560(fn_006c1510_pool *pool);
void fn_006c3a90(int *entry);

// FUNCTION: STARFLEETOP 0x006c3a40
void fn_006c3a40(int chat)
{
	int *state = (int *)chat;
	if (state[0x390 / 4]) {
		int count = fn_006cc900((fn_006c1510_pool *)state[0x390 / 4]);
		for (int i = 0; i < count; i++)
			fn_006c3a90((int *)fn_006c15c0((fn_006c1510_pool *)state[0x390 / 4], i));
		fn_006c1560((fn_006c1510_pool *)state[0x390 / 4]);
	}
}
