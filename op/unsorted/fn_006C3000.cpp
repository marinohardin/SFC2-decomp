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

int fn_006c3500(char *text, int *message);
void fn_006c2dd0(int *buffer, int count);

// HYPOTHESIS: +0x108 is the input buffer and its length, +0x120 the ten words of the message last
// parsed: eight strings, then an array of strings and its count. Parses one complete line.
// FUNCTION: STARFLEETOP 0x006c3300
int fn_006c3300(int *object)
{
	int *buffer = object + 0x108 / 4;
	char *start = (char *)buffer[0];
	if (*start) {
		while (*start == '\r' || *start == '\n')
			start++;
		if (*start) {
			char *end = start;
			char *last = start;
			while (*end != '\n' && *end != '\r' && *end) {
				if (*end != ' ')
					last = end;
				end++;
			}
			if (*end) {
				last++;
				char saved = *last;
				*last = 0;
				if (object[0x120 / 4]) {
					free((void *)object[0x120 / 4]);
					object[0x120 / 4] = 0;
				}
				if (object[0x124 / 4]) {
					free((void *)object[0x124 / 4]);
					object[0x124 / 4] = 0;
				}
				if (object[0x128 / 4]) {
					free((void *)object[0x128 / 4]);
					object[0x128 / 4] = 0;
				}
				if (object[0x12c / 4]) {
					free((void *)object[0x12c / 4]);
					object[0x12c / 4] = 0;
				}
				if (object[0x130 / 4]) {
					free((void *)object[0x130 / 4]);
					object[0x130 / 4] = 0;
				}
				if (object[0x134 / 4]) {
					free((void *)object[0x134 / 4]);
					object[0x134 / 4] = 0;
				}
				if (object[0x138 / 4]) {
					free((void *)object[0x138 / 4]);
					object[0x138 / 4] = 0;
				}
				if (object[0x13c / 4]) {
					free((void *)object[0x13c / 4]);
					object[0x13c / 4] = 0;
				}
				for (int i = 0; i < object[0x144 / 4]; i++) {
					if (((char **)object[0x140 / 4])[i]) {
						free(((char **)object[0x140 / 4])[i]);
						((char **)object[0x140 / 4])[i] = NULL;
					}
				}
				if (object[0x140 / 4]) {
					free((void *)object[0x140 / 4]);
					object[0x140 / 4] = 0;
				}
				object[0x144 / 4] = 0;
				memset(object + 0x120 / 4, 0, 10 * sizeof(int));
				if (!fn_006c3500(start, object + 0x120 / 4))
					memset(object + 0x120 / 4, 0, 10 * sizeof(int));
				else {
					*last = saved;
					fn_006c2dd0(buffer, end - (char *)buffer[0]);
					return 1;
				}
			}
		}
	}
	return 0;
}

int fn_006c38a0(char *prefix, int *message);

// HYPOTHESIS: the ten words are the whole line, the prefix and its three parts, the command, the
// middle parameters, the last one, then the array of parameters and its count.
// FUNCTION: STARFLEETOP 0x006c3500
int fn_006c3500(char *text, int *message)
{
	int prefixLength = 0, commandLength = 0, middleLength = 0, trailingLength = 0;
	if (!text || !*text)
		return 0;
	int length = strlen(text);
	message[0] = (int)malloc(length + 1);
	if (!message[0])
		return 0;
	memcpy((void *)message[0], text, length);
	((char *)message[0])[length] = 0;
	char *p = text;
	while (*p == '\n' || *p == '\r')
		p++;
	if (*p == ':') {
		p++;
		message[1] = (int)p;
		if (*p) {
			while (*p != ' ' && *p) {
				prefixLength++;
				p++;
			}
		}
	}
	while (*p == ' ')
		p++;
	if (*p) {
		message[5] = (int)p;
		while (*p != ' ' && *p) {
			commandLength++;
			p++;
		}
	}
	while (*p == ' ')
		p++;
	if (*p != ':' && *p) {
		message[6] = (int)p;
		while (*p != ' ' && *p) {
			middleLength++;
			p++;
		}
	}
	while (*p == ' ')
		p++;
	if (*p) {
		message[7] = (int)p;
		while (*p) {
			trailingLength++;
			p++;
		}
	}
	if (prefixLength) {
		char *src = (char *)message[1];
		message[1] = (int)malloc(prefixLength + 1);
		if (message[1]) {
			memcpy((void *)message[1], src, prefixLength);
			((char *)message[1])[prefixLength] = 0;
		}
		if (!fn_006c38a0((char *)message[1], message)) {
			if (message[0]) {
				free((void *)message[0]);
				message[0] = 0;
			}
			if (message[1]) {
				free((void *)message[1]);
				message[1] = 0;
			}
			return 0;
		}
	}
	else {
		message[1] = 0;
		message[2] = 0;
		message[3] = 0;
		message[4] = 0;
	}
	if (middleLength) {
		if (!fn_006c3150((char *)message[6], message)) {
			if (message[0]) {
				free((void *)message[0]);
				message[0] = 0;
			}
			if (message[1]) {
				free((void *)message[1]);
				message[1] = 0;
			}
			if (message[2]) {
				free((void *)message[2]);
				message[2] = 0;
			}
			if (message[3]) {
				free((void *)message[3]);
				message[3] = 0;
			}
			if (message[4]) {
				free((void *)message[4]);
				message[4] = 0;
			}
			return 0;
		}
	}
	else if (trailingLength) {
		if (!fn_006c3150((char *)message[7], message)) {
			if (message[0]) {
				free((void *)message[0]);
				message[0] = 0;
			}
			if (message[1]) {
				free((void *)message[1]);
				message[1] = 0;
			}
			if (message[2]) {
				free((void *)message[2]);
				message[2] = 0;
			}
			if (message[3]) {
				free((void *)message[3]);
				message[3] = 0;
			}
			if (message[4]) {
				free((void *)message[4]);
				message[4] = 0;
			}
			return 0;
		}
	}
	else {
		message[8] = 0;
		message[9] = 0;
	}
	if (trailingLength) {
		char *src = (char *)message[7];
		message[7] = (int)malloc(trailingLength + 1);
		if (message[7]) {
			memcpy((void *)message[7], src, trailingLength);
			((char *)message[7])[trailingLength] = 0;
		}
	}
	else
		message[7] = 0;
	if (commandLength) {
		char *src = (char *)message[5];
		message[5] = (int)malloc(commandLength + 1);
		if (message[5]) {
			memcpy((void *)message[5], src, commandLength);
			((char *)message[5])[commandLength] = 0;
		}
	}
	else
		message[5] = 0;
	if (middleLength) {
		char *src = (char *)message[6];
		message[6] = (int)malloc(middleLength + 1);
		if (message[6]) {
			memcpy((void *)message[6], src, middleLength);
			((char *)message[6])[middleLength] = 0;
		}
	}
	else
		message[6] = 0;
	return 1;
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

// FUNCTION: STARFLEETOP 0x006c3a30
void fn_006c3a30(void *entry)
{
	operator delete((void *)((int *)entry)[0x14 / 4]);
}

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

// HYPOTHESIS: one queued callback, the 24-byte element of the pool at +0x390.
struct fn_006c3f80_entry
{
	int type;
	void *callback;
	void *args;
	void *param;
	int id;
	char *channel;
};

// HYPOTHESIS: a callback's arguments are read here as an array of 32-bit words.
union fn_006c3f80_word
{
	int number;
	char *text;
	char **texts;
	int *numbers;
	void *block;
};

// Frees what the queued copy of a callback's arguments owns, then the copy itself.
// FUNCTION: STARFLEETOP 0x006c3a90
void fn_006c3a90(int *entry)
{
	fn_006c3f80_entry *data = (fn_006c3f80_entry *)entry;
	switch (data->type) {
	case 0: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[0].text);
		break;
	}
	case 1: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[0].text);
		break;
	}
	case 2: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[0].text);
		free(words[1].text);
		break;
	}
	case 3: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[0].text);
		free(words[1].text);
		break;
	}
	case 4: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[0].text);
		free(words[1].text);
		free(words[2].text);
		break;
	}
	case 5: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[0].text);
		free(words[1].text);
		free(words[2].text);
		break;
	}
	case 6: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[0].text);
		free(words[1].text);
		break;
	}
	case 7: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[0].text);
		free(words[1].text);
		free(words[3].text);
		free(words[4].text);
		break;
	}
	case 8: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[0].text);
		free(words[1].text);
		free(words[2].text);
		break;
	}
	case 9: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[0].text);
		free(words[1].text);
		break;
	}
	case 10: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[0].text);
		free(words[1].block);
		break;
	}
	case 11: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[0].text);
		free(words[1].text);
		break;
	}
	case 12: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[0].text);
		break;
	}
	case 13:
		break;
	case 14: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[2].text);
		free(words[3].text);
		break;
	}
	case 15: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		for (int i = 0; i < words[1].number; i++) {
			free(words[2].texts[i]);
			free(words[3].texts[i]);
		}
		free(words[2].texts);
		free(words[3].texts);
		free(words[4].numbers);
		break;
	}
	case 16: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[1].text);
		break;
	}
	case 17: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[1].text);
		free(words[2].text);
		break;
	}
	case 18: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[1].text);
		free(words[2].block);
		break;
	}
	case 19: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[1].text);
		free(words[3].text);
		break;
	}
	case 20: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[1].text);
		for (int i = 0; i < words[2].number; i++)
			free(words[3].texts[i]);
		free(words[3].texts);
		free(words[4].numbers);
		break;
	}
	case 21: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[1].text);
		free(words[2].text);
		free(words[3].text);
		free(words[4].text);
		for (int i = 0; i < words[5].number; i++)
			free(words[6].texts[i]);
		free(words[6].texts);
		break;
	}
	case 22: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[1].text);
		free(words[2].text);
		free(words[3].text);
		break;
	}
	case 23: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[1].text);
		free(words[2].text);
		free(words[3].text);
		free(words[4].text);
		break;
	}
	case 24: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[1].text);
		free(words[2].text);
		break;
	}
	case 25: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[1].text);
		for (int i = 0; i < words[2].number; i++)
			free(words[3].texts[i]);
		free(words[3].texts);
		break;
	}
	case 26: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[1].text);
		break;
	}
	case 27: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[1].text);
		free(words[2].text);
		break;
	}
	case 28: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[0].text);
		for (int i = 0; i < words[1].number; i++)
			free(words[2].texts[i]);
		free(words[2].texts);
		free(words[3].numbers);
		break;
	}
	case 29: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[0].text);
		free(words[1].text);
		free(words[2].text);
		free(words[3].text);
		break;
	}
	case 30: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[1].text);
		for (int i = 0; i < words[2].number; i++) {
			free(words[3].texts[i]);
			free(words[4].texts[i]);
		}
		free(words[3].texts);
		free(words[4].texts);
		break;
	}
	case 31: {
		fn_006c3f80_word *words = (fn_006c3f80_word *)data->args;
		free(words[1].text);
		free(words[2].text);
		for (int i = 0; i < words[3].number; i++) {
			free(words[4].texts[i]);
			if (words[5].texts)
				free(words[5].texts[i]);
		}
		free(words[4].texts);
		free(words[5].texts);
		break;
	}
	default:
		break;
	}
	free(data->args);
}

void fn_006c15e0(fn_006c1510_pool *pool, void *element);

// HYPOTHESIS: `from` is the caller's arguments and `to` the queued copy. Each macro makes the
// copy own what one word points to.

#define FN_006C3F80_BEGIN \
	fn_006c3f80_word *from = (fn_006c3f80_word *)args; \
	fn_006c3f80_word *to = (fn_006c3f80_word *)data.args;

#define FN_006C3F80_FAIL \
	{ \
		free(to); \
		free(data.channel); \
		return 0; \
	}

#define FN_006C3F80_STRING(word) \
	if (from[word].text) { \
		to[word].text = _strdup(from[word].text); \
		if (!to[word].text) \
			FN_006C3F80_FAIL \
	}

#define FN_006C3F80_BLOCK(word) \
	if (from[word].block) { \
		to[word].block = malloc(28); \
		if (!to[word].block) \
			FN_006C3F80_FAIL \
		memcpy(to[word].block, from[word].block, 28); \
	}

#define FN_006C3F80_STRINGS(word, count) \
	if (!from[word].texts) \
		to[word].texts = NULL; \
	else { \
		to[word].texts = (char **)malloc(from[count].number * sizeof(char *)); \
		if (!to[word].texts) \
			FN_006C3F80_FAIL \
		for (int i = 0; i < from[count].number; i++) { \
			if (!from[word].texts[i]) \
				to[word].texts[i] = NULL; \
			else { \
				to[word].texts[i] = _strdup(from[word].texts[i]); \
				if (!to[word].texts[i]) { \
					for (i--; i >= 0; i--) \
						free(to[word].texts[i]); \
					free(to[word].texts); \
					FN_006C3F80_FAIL \
				} \
			} \
		} \
	}

#define FN_006C3F80_INTS(word, count) \
	if (from[count].number > 0) { \
		int length = from[count].number * sizeof(int); \
		to[word].numbers = (int *)malloc(length); \
		if (!to[word].numbers) \
			FN_006C3F80_FAIL \
		memcpy(to[word].numbers, from[word].numbers, length); \
	}

// FUNCTION: STARFLEETOP 0x006c3f80
int fn_006c3f80(int chat, int type, void *callback, void *args, void *param, int id, const char *channel, int size)
{
	fn_006c3f80_entry data;
	memset(&data, 0, sizeof(data));
	data.type = type;
	data.callback = callback;
	data.args = malloc(size);
	if (!data.args)
		return 0;
	memcpy(data.args, args, size);
	data.param = param;
	data.id = id;
	if (!channel)
		data.channel = NULL;
	else {
		int length = strlen(channel) + 1;
		data.channel = (char *)malloc(length);
		if (!data.channel) {
			free(data.args);
			return 0;
		}
		memcpy(data.channel, channel, length);
	}
	switch (data.type) {
	case 0: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(0)
		break;
	}
	case 1: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(0)
		break;
	}
	case 2: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(0)
		FN_006C3F80_STRING(1)
		break;
	}
	case 3: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(0)
		FN_006C3F80_STRING(1)
		break;
	}
	case 4: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(0)
		FN_006C3F80_STRING(1)
		FN_006C3F80_STRING(2)
		break;
	}
	case 5: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(0)
		FN_006C3F80_STRING(1)
		FN_006C3F80_STRING(2)
		break;
	}
	case 6: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(0)
		FN_006C3F80_STRING(1)
		break;
	}
	case 7: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(0)
		FN_006C3F80_STRING(1)
		FN_006C3F80_STRING(3)
		FN_006C3F80_STRING(4)
		break;
	}
	case 8: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(0)
		FN_006C3F80_STRING(1)
		FN_006C3F80_STRING(2)
		break;
	}
	case 9: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(0)
		FN_006C3F80_STRING(1)
		break;
	}
	case 10: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(0)
		FN_006C3F80_BLOCK(1)
		break;
	}
	case 11: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(0)
		FN_006C3F80_STRING(1)
		break;
	}
	case 12: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(0)
		break;
	}
	case 13:
		break;
	case 14: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(2)
		FN_006C3F80_STRING(3)
		break;
	}
	case 15: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRINGS(2, 1)
		FN_006C3F80_STRINGS(3, 1)
		FN_006C3F80_INTS(4, 1)
		break;
	}
	case 16: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(1)
		break;
	}
	case 17: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(1)
		FN_006C3F80_STRING(2)
		break;
	}
	case 18: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(1)
		FN_006C3F80_BLOCK(2)
		break;
	}
	case 19: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(1)
		FN_006C3F80_STRING(3)
		break;
	}
	case 20: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(1)
		FN_006C3F80_STRINGS(3, 2)
		FN_006C3F80_INTS(4, 2)
		break;
	}
	case 21: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(1)
		FN_006C3F80_STRING(2)
		FN_006C3F80_STRING(3)
		FN_006C3F80_STRING(4)
		FN_006C3F80_STRINGS(6, 5)
		break;
	}
	case 22: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(1)
		FN_006C3F80_STRING(2)
		FN_006C3F80_STRING(3)
		break;
	}
	case 23: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(1)
		FN_006C3F80_STRING(2)
		FN_006C3F80_STRING(3)
		FN_006C3F80_STRING(4)
		break;
	}
	case 24: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(1)
		FN_006C3F80_STRING(2)
		break;
	}
	case 25: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(1)
		FN_006C3F80_STRINGS(3, 2)
		break;
	}
	case 26: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(1)
		break;
	}
	case 27: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(1)
		FN_006C3F80_STRING(2)
		break;
	}
	case 28: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(0)
		FN_006C3F80_STRINGS(2, 1)
		FN_006C3F80_INTS(3, 1)
		break;
	}
	case 29: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(0)
		FN_006C3F80_STRING(1)
		FN_006C3F80_STRING(2)
		FN_006C3F80_STRING(3)
		break;
	}
	case 30: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(1)
		FN_006C3F80_STRINGS(3, 2)
		FN_006C3F80_STRINGS(4, 2)
		break;
	}
	case 31: {
		FN_006C3F80_BEGIN
		FN_006C3F80_STRING(1)
		FN_006C3F80_STRING(2)
		FN_006C3F80_STRINGS(4, 3)
		FN_006C3F80_STRINGS(5, 3)
		break;
	}
	default:
		break;
	}
	fn_006c15e0((fn_006c1510_pool *)((int *)chat)[0x390 / 4], &data);
	return 1;
}

#undef FN_006C3F80_BEGIN
#undef FN_006C3F80_FAIL
#undef FN_006C3F80_STRING
#undef FN_006C3F80_BLOCK
#undef FN_006C3F80_STRINGS
#undef FN_006C3F80_INTS
