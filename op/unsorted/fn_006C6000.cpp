// Unit:      unsorted/fn_006C6000.cpp
// Functions: 0x006c6000 to 0x006c71b0, 18 in op/UNITS.tsv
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

int fn_006c3f80(int chat, int type, void *callback, void *args, void *param, int id, const char *channel, int size);

// FUNCTION: STARFLEETOP 0x006c63b0
void fn_006c63b0(int chat, int *request, int *args)
{
	if (request[0] == 0) {
		int *data = (int *)request[7];
		if (request[5])
			fn_006c3f80(chat, 15, (void *)request[5], args, (void *)request[6], request[8], 0, 20);
		for (int i = 0; i < data[1]; i++) {
			free(((void **)data[2])[i]);
			free(((void **)data[4])[i]);
		}
		free((void *)data[2]);
		free((void *)data[4]);
		free((void *)data[3]);
	}
	else if (request[0] == 1) {
		if (request[4])
			fn_006c3f80(chat, 16, (void *)request[4], args, (void *)request[6], request[8], 0, 8);
	}
	else if (request[0] == 2) {
		if (request[4])
			fn_006c3f80(chat, 17, (void *)request[4], args, (void *)request[6], request[8],
				(const char *)args[1], 12);
	}
	else if (request[0] == 3) {
		int *data = (int *)request[7];
		if (request[4])
			fn_006c3f80(chat, 20, (void *)request[4], args, (void *)request[6], request[8], 0, 20);
		for (int i = 0; i < data[1]; i++)
			free(((void **)data[2])[i]);
		free((void *)data[2]);
		free((void *)data[3]);
	}
	else if (request[0] == 4) {
		int *data = (int *)request[7];
		if (request[4])
			fn_006c3f80(chat, 21, (void *)request[4], args, (void *)request[6], request[8], 0, 28);
		for (int i = 0; i < data[3]; i++)
			free(((void **)data[4])[i]);
		free((void *)data[4]);
		free((void *)data[1]);
		free((void *)data[2]);
		free((void *)data[0]);
	}
	else if (request[0] == 10) {
		if (request[4])
			fn_006c3f80(chat, 22, (void *)request[4], args, (void *)request[6], request[8], 0, 16);
	}
	else if (request[0] == 11) {
		if (request[4])
			fn_006c3f80(chat, 23, (void *)request[4], args, (void *)request[6], request[8], 0, 16);
	}
	else if (request[0] == 5) {
		if (request[4])
			fn_006c3f80(chat, 18, (void *)request[4], args, (void *)request[6], request[8], 0, 12);
	}
	else if (request[0] == 6) {
		if (request[4])
			fn_006c3f80(chat, 24, (void *)request[4], args, (void *)request[6], request[8], 0, 16);
	}
	else if (request[0] == 7) {
		int *data = (int *)request[7];
		free((void *)data[0]);
	}
	else if (request[0] == 8) {
		int *data = (int *)request[7];
		if (request[4])
			fn_006c3f80(chat, 25, (void *)request[4], args, (void *)request[6], request[8], 0, 16);
		for (int i = 0; i < data[0]; i++)
			free(((void **)data[1])[i]);
	}
	else if (request[0] == 9) {
		if (request[4])
			fn_006c3f80(chat, 27, (void *)request[4], args, (void *)request[6], request[8], 0, 12);
	}
	else if (request[0] == 12) {
		int *data = (int *)request[7];
		if (request[4])
			fn_006c3f80(chat, 30, (void *)request[4], args, (void *)request[6], request[8], 0, 20);
		for (int i = 0; i < data[0]; i++)
			free(((void **)data[1])[i]);
		free((void *)data[1]);
	}
	else if (request[0] == 13) {
		int *data = (int *)request[7];
		if (request[4])
			fn_006c3f80(chat, 31, (void *)request[4], args, (void *)request[6], request[8], 0, 24);
		for (int i = 0; i < data[0]; i++)
			free(((void **)data[1])[i]);
		free((void *)data[1]);
	}
	else if (request[0] == 14) {
		int *data = (int *)request[7];
		if (request[4])
			fn_006c3f80(chat, 31, (void *)request[4], args, (void *)request[6], request[8], 0, 24);
		for (int i = 0; i < data[0]; i++)
			free(((void **)data[1])[i]);
		free((void *)data[1]);
	}
	else if (request[0] == 15) {
		int *data = (int *)request[7];
		if (request[4])
			fn_006c3f80(chat, 28, (void *)request[4], args, (void *)request[6], request[8], 0, 16);
		for (int i = 0; i < data[1]; i++)
			free(((void **)data[2])[i]);
		free((void *)data[2]);
		free((void *)data[3]);
	}
	fn_006c6320(chat, request);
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

// HYPOTHESIS: the first argument is the channel's mode flags, indexed by the stores below.
// FUNCTION: STARFLEETOP 0x006c6d00
void fn_006c6d00(int *flags, fn_006c6ad0_mode *modes)
{
	for (fn_006c6ad0_mode *mode = modes; mode->m_type; mode++) {
		switch (mode->m_type) {
		case 2:
			flags[0] = mode->m_enable;
			break;
		case 3:
			if (mode->m_enable && mode->m_param)
				flags[6] = atoi((const char *)mode->m_param);
			else
				flags[6] = 0;
			break;
		case 4:
			flags[1] = mode->m_enable;
			break;
		case 5:
			flags[2] = mode->m_enable;
			break;
		case 7:
			flags[3] = mode->m_enable;
			break;
		case 8:
			flags[4] = mode->m_enable;
			break;
		case 9:
			flags[5] = mode->m_enable;
			break;
		}
	}
}

// FUNCTION: STARFLEETOP 0x006c6da0
void fn_006c6da0(int chat, int result)
{
	int *state = (int *)chat;
	if (state[2]) {
		int args[2];
		memset(args, 0, sizeof(args));
		args[0] = result;
		args[1] = chat + 0x160;
		fn_006c3f80(chat, 26, (void *)state[2], args, (void *)state[5], 0, 0, sizeof(args));
	}
	else {
		state[1] = 0;
		if (state[4])
			((void (*)(int, int, int))state[4])(chat, 0, state[5]);
	}
}

int fn_006c30f0(int *object, const char *format, ...);
int *fn_006c5870(int chat, const char *channel);

// HYPOTHESIS: the callbacks' arguments are the words stored below; the names say what each holds.
struct fn_006c6e10_private
{
	char *m_nick;
	char *m_text;
	int m_type;
};

struct fn_006c6e10_channel
{
	char *m_channel;
	char *m_nick;
	char *m_text;
	int m_type;
};

// FUNCTION: STARFLEETOP 0x006c6e10
void fn_006c6e10(int chat, int *message)
{
	int *state = (int *)chat;
	int action = 0;
	if (message[9] != 2)
		return;
	char *target = ((char **)message[8])[0];
	char *text = ((char **)message[8])[1];
	char *nick = (char *)message[2];
	int length = strlen(text);
	const char *command = "";
	if (text[0] == '\001' && ((text[1] >= 'A' && text[1] <= 'Z') || (text[1] >= 'a' && text[1] <= 'z')) &&
		text[length - 1] == '\001') {
		text[length - 1] = '\0';
		char *space = strchr(text, ' ');
		if (space) {
			command = text + 1;
			*space = '\0';
			text = space + 1;
		}
	}
	if (strcmp(command, "PING") == 0) {
		fn_006c30f0(state + 6, "NOTICE %s :\001PING %s\001", nick, text);
		return;
	}
	if (strcmp(command, "ACTION") == 0)
		action = 1;
	else if (command[0])
		return;
	if (stricmp(target, (char *)chat + 0x160) == 0) {
		if (state[0x370 / 4]) {
			fn_006c6e10_private args;
			args.m_nick = nick;
			args.m_text = text;
			args.m_type = action != 0;
			fn_006c3f80(chat, 2, (void *)state[0x370 / 4], &args, (void *)state[0x378 / 4], 0, 0, sizeof(args));
		}
	}
	else {
		int *events = fn_006c5870(chat, target);
		if (events && events[0]) {
			fn_006c6e10_channel args;
			args.m_channel = target;
			args.m_nick = nick;
			args.m_text = text;
			args.m_type = action != 0;
			fn_006c3f80(chat, 4, (void *)events[0], &args, (void *)events[11], 0, target, sizeof(args));
		}
	}
}

// HYPOTHESIS: the original loads m_nick into ebx in the private branch and edx/ecx are swapped in the other;
// the instructions are otherwise the same.
// FUNCTION: STARFLEETOP 0x006c6ff0
void fn_006c6ff0(int chat, int *message)
{
	int *state = (int *)chat;
	if (message[9] != 2)
		return;
	char *target = ((char **)message[8])[0];
	char *text = ((char **)message[8])[1];
	if (stricmp(target, (char *)chat + 0x160) == 0) {
		if (state[0x370 / 4]) {
			fn_006c6e10_private args;
			args.m_nick = (char *)message[2];
			args.m_text = text;
			args.m_type = 2;
			fn_006c3f80(chat, 2, (void *)state[0x370 / 4], &args, (void *)state[0x378 / 4], 0, 0, sizeof(args));
		}
	}
	else {
		int *events = fn_006c5870(chat, target);
		if (events && events[0]) {
			fn_006c6e10_channel args;
			args.m_channel = target;
			args.m_nick = (char *)message[2];
			args.m_text = text;
			args.m_type = 2;
			fn_006c3f80(chat, 4, (void *)events[0], &args, (void *)events[11], 0, target, sizeof(args));
		}
	}
}

// HYPOTHESIS: the original loads m_nick into ebx, after the callback's parameter, in both branches; here it
// goes through ecx or edx and is stored earlier.
// FUNCTION: STARFLEETOP 0x006c70c0
void fn_006c70c0(int chat, int *message)
{
	int *state = (int *)chat;
	if (message[9] != 2)
		return;
	char *target = ((char **)message[8])[0];
	char *text = ((char **)message[8])[1];
	if (stricmp(target, (char *)chat + 0x160) == 0) {
		if (state[0x370 / 4]) {
			fn_006c6e10_private args;
			args.m_nick = (char *)message[2];
			args.m_text = text;
			args.m_type = 3;
			fn_006c3f80(chat, 2, (void *)state[0x370 / 4], &args, (void *)state[0x378 / 4], 0, 0, sizeof(args));
		}
	}
	else {
		int *events = fn_006c5870(chat, target);
		if (events && events[0]) {
			fn_006c6e10_channel args;
			args.m_channel = target;
			args.m_nick = (char *)message[2];
			args.m_text = text;
			args.m_type = 3;
			fn_006c3f80(chat, 4, (void *)events[0], &args, (void *)events[11], 0, target, sizeof(args));
		}
	}
}

// FUNCTION: STARFLEETOP 0x006c7190
int fn_006c7190(int chat, int *request)
{
	return fn_006c30f0((int *)chat + 6, "PONG %s", request[7]);
}

#include "unsorted/fn_006c7260_key.h"

struct fn_006c7260_node;
struct fn_006c7260_list;
fn_006c7260_node *fn_006c7260( fn_006c7260_list *list, int count, fn_006c7260_key *keys );
void fn_006c5cb0(int chat, void *oldNick, void *newNick);

// HYPOTHESIS: the arguments of callback type 27; the layout is taken from the stores below.
struct fn_006c71b0_args
{
	int m_result;
	char *m_oldNick;
	char *m_newNick;
};

// FUNCTION: STARFLEETOP 0x006c71b0
void fn_006c71b0(int chat, int *message)
{
	if (message[9] != 1)
		return;
	char *oldNick = (char *)message[2];
	char *newNick = ((char **)message[8])[0];
	if (stricmp(oldNick, (char *)chat + 0x160) == 0) {
		strncpy((char *)chat + 0x160, newNick, 128);
		((char *)chat)[0x160 + 127] = '\0';
		fn_006c7260_key key;
		memset(&key, 0, sizeof(key));
		key.field_00 = 9;
		key.field_04 = oldNick;
		key.field_08 = newNick;
		fn_006c7260_node *request = fn_006c7260((fn_006c7260_list *)chat, 1, &key);
		if (request) {
			fn_006c71b0_args args;
			args.m_result = 1;
			args.m_oldNick = oldNick;
			args.m_newNick = newNick;
			fn_006c63b0(chat, (int *)request, (int *)&args);
		}
	}
	fn_006c5cb0(chat, oldNick, newNick);
}
