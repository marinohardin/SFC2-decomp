// Unit:      unsorted/fn_006C6000.cpp
// Functions: 0x006c6000 to 0x006c6e10, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

unsigned long fn_006bf540();
void fn_006c6040(int chat, int *request);

// FUNCTION: STARFLEETOP 0x006c6000
void fn_006c6000(int chat)
{
	unsigned long now = fn_006bf540();
	int *next;
	for (int *request = (int *)((int *)chat)[0x384 / 4]; request; request = next) {
		next = (int *)request[9];
		if (now > (unsigned long)request[1])
			fn_006c6040(chat, request);
	}
}

void fn_006c63b0(int chat, int *request, int *args);
void fn_006c6320(int chat, int *request);

// HYPOTHESIS: the timeout path for type 8 only populates slots 1 through 3.

// FUNCTION: STARFLEETOP 0x006c6040
void fn_006c6040(int chat, int *request)
{
	if (request[0] == 0) {
		int args[5];
		args[0] = 0;
		args[1] = 0;
		args[2] = 0;
		args[3] = 0;
		args[4] = 0;
		fn_006c63b0(chat, request, args);
	}
	else if (request[0] == 1) {
		int args[2];
		args[0] = 0;
		args[1] = request[2];
		fn_006c63b0(chat, request, args);
	}
	else if (request[0] == 2) {
		int args[3];
		args[0] = 0;
		args[1] = request[2];
		args[2] = 0;
		fn_006c63b0(chat, request, args);
	}
	else if (request[0] == 3) {
		int args[5];
		args[0] = 0;
		args[1] = request[2];
		args[2] = 0;
		args[3] = 0;
		args[4] = 0;
		fn_006c63b0(chat, request, args);
	}
	else if (request[0] == 4) {
		int args[7];
		args[0] = 0;
		args[1] = request[2];
		args[2] = 0;
		args[3] = 0;
		args[4] = 0;
		args[5] = 0;
		args[6] = 0;
		fn_006c63b0(chat, request, args);
	}
	else if (request[0] == 10) {
		int args[4];
		args[0] = 0;
		args[1] = request[2];
		args[2] = 0;
		args[3] = 0;
		fn_006c63b0(chat, request, args);
	}
	else if (request[0] == 11) {
		int args[5];
		args[0] = 0;
		args[1] = request[2];
		args[2] = 0;
		args[3] = 0;
		args[4] = 0;
		fn_006c63b0(chat, request, args);
	}
	else if (request[0] == 5) {
		int args[3];
		args[0] = 0;
		args[1] = request[2];
		args[2] = 0;
		fn_006c63b0(chat, request, args);
	}
	else if (request[0] == 6) {
		int args[4];
		args[0] = 0;
		args[1] = request[3];
		args[2] = request[2];
		args[3] = 0;
		fn_006c63b0(chat, request, args);
	}
	else if (request[0] == 7) {
		fn_006c63b0(chat, request, 0);
	}
	else if (request[0] == 8) {
		int args[4];
		args[1] = request[2];
		args[2] = 0;
		args[3] = 0;
		fn_006c63b0(chat, request, args);
	}
	else if (request[0] == 9) {
		int args[3];
		args[0] = 0;
		args[1] = request[2];
		args[2] = request[3];
		fn_006c63b0(chat, request, args);
	}
	else if (request[0] == 12) {
		int args[5];
		args[0] = 0;
		args[1] = 0;
		args[2] = 0;
		args[3] = 0;
		args[4] = 0;
		fn_006c63b0(chat, request, args);
	}
	else if (request[0] == 13) {
		int args[6];
		args[0] = 0;
		args[1] = 0;
		args[2] = 0;
		args[3] = 0;
		args[4] = 0;
		args[5] = 0;
		fn_006c63b0(chat, request, args);
	}
	else if (request[0] == 14) {
		int args[6];
		args[0] = 0;
		args[1] = 0;
		args[2] = 0;
		args[3] = 0;
		args[4] = 0;
		args[5] = 0;
		fn_006c63b0(chat, request, args);
	}
	else if (request[0] == 15)
		fn_006c6320(chat, request);
}

#include <stdlib.h>

void fn_006c6380(int *request);

// FUNCTION: STARFLEETOP 0x006c6320
void fn_006c6320(int chat, int *request)
{
	int *state = (int *)chat;
	int *prev = NULL;
	for (int *item = (int *)state[0x384 / 4]; item; item = (int *)item[9]) {
		if (item == request) {
			if ((int *)state[0x384 / 4] == item)
				state[0x384 / 4] = item[9];
			if ((int *)state[0x388 / 4] == item)
				state[0x388 / 4] = (int)prev;
			if (prev)
				prev[9] = item[9];
			fn_006c6380(item);
			return;
		}
		prev = item;
	}
}

// FUNCTION: STARFLEETOP 0x006c6380
void fn_006c6380(int *request)
{
	free((void *)request[7]);
	free((void *)request[2]);
	free((void *)request[3]);
	free(request);
}

// FUNCTION: STARFLEETOP 0x006c68e0
int fn_006c68e0(int chat)
{
	int *state = (int *)chat;
	int id = state[0x38c / 4];
	if (id == 0x7fffffff)
		state[0x38c / 4] = 1;
	else
		state[0x38c / 4]++;
	return id;
}

// FUNCTION: STARFLEETOP 0x006c6910
int fn_006c6910(int chat, int id)
{
	for (int *item = (int *)((int *)chat)[0x384 / 4]; item; item = (int *)item[9]) {
		if (item[8] == id)
			return 1;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006c6940
void fn_006c6940(int chat)
{
	int *state = (int *)chat;
	while (state[0x384 / 4])
		fn_006c6040(chat, (int *)state[0x384 / 4]);
}

#include <string.h>

// FUNCTION: STARFLEETOP 0x006c6970
int fn_006c6970(int chat, int type, const char *first, const char *second, void *callback,
	void *alternate, void *param, void *data)
{
	int *request = (int *)malloc(40);
	if (!request)
		return 0;
	memset(request, 0, 40);
	request[0] = type;
	request[1] = fn_006bf540() + 30000;
	request[4] = (int)callback;
	request[5] = (int)alternate;
	request[6] = (int)param;
	request[7] = (int)data;
	if (first)
		request[2] = (int)_strdup(first);
	else
		request[2] = 0;
	if (second)
		request[3] = (int)_strdup(second);
	else
		request[3] = 0;
	int *state = (int *)chat;
	request[8] = fn_006c68e0(chat);
	if (!state[0x384 / 4]) {
		state[0x384 / 4] = (int)request;
		state[0x388 / 4] = (int)request;
	}
	else {
		((int *)state[0x388 / 4])[9] = (int)request;
		state[0x388 / 4] = (int)request;
	}
	return request[8];
}

// FUNCTION: STARFLEETOP 0x006c6a40
int fn_006c6a40(int chat, const char *channel, void (*callback)(void *, int, const char *, void *),
	void *param, void *events, const char *password)
{
	char *data = (char *)malloc(308);
	if (!data)
		return 0;
	memset(data, 0, 308);
	memcpy(data, events, 48);
	strcpy(data + 52, password);
	int id = fn_006c6970(chat, 1, channel, NULL, (void *)callback, NULL, param, data);
	if (!id)
		free(data);
	return id;
}

// HYPOTHESIS: one parsed channel mode; the layout is taken from the stores below.
struct fn_006c6ad0_mode
{
	int m_type;
	int m_enable;
	void *m_param;
};

// FUNCTION: STARFLEETOP 0x006c6ad0
fn_006c6ad0_mode *fn_006c6ad0(const char *text, void **params, int count)
{
	fn_006c6ad0_mode *modes = NULL;
	int total = 0;
	int enable;
	if (*text == '+')
		enable = 1;
	else if (*text == '-')
		enable = 0;
	else
		return NULL;
	text++;
	int c;
	do {
		int type;
		int hasParam;
		c = *text++;
		switch (c) {
		case '+':
			enable = 1;
			continue;
		case '-':
			enable = 0;
			continue;
		case '\0':
			type = 0;
			hasParam = 0;
			break;
		case 'i':
			type = 2;
			hasParam = 0;
			break;
		case 'l':
			type = 3;
			hasParam = 1;
			break;
		case 'p':
			type = 4;
			hasParam = 0;
			break;
		case 's':
			type = 5;
			hasParam = 0;
			break;
		case 'k':
			type = 6;
			hasParam = 1;
			break;
		case 'm':
			type = 7;
			hasParam = 0;
			break;
		case 'n':
			type = 8;
			hasParam = 0;
			break;
		case 't':
			type = 9;
			hasParam = 0;
			break;
		case 'o':
			type = 10;
			hasParam = 1;
			break;
		case 'v':
			type = 11;
			hasParam = 1;
			break;
		case 'b':
			type = 1;
			hasParam = 1;
			break;
		case 'u':
			type = 12;
			hasParam = 0;
			break;
		case 'w':
			type = 13;
			hasParam = 0;
			break;
		default:
			continue;
		}
		fn_006c6ad0_mode *grown = (fn_006c6ad0_mode *)realloc(modes, (total + 1) * sizeof(*modes));
		if (!grown) {
			free(modes);
			return NULL;
		}
		modes = grown;
		fn_006c6ad0_mode *mode = &modes[total];
		total++;
		memset(mode, 0, sizeof(*mode));
		mode->m_enable = enable;
		mode->m_type = type;
		if (hasParam) {
			if (count > 0) {
				mode->m_param = *params++;
				count--;
			}
			else
				mode->m_param = NULL;
		}
	} while (c);
	return modes;
}
