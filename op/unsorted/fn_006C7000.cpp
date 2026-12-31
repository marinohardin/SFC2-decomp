// Unit:      unsorted/fn_006C7000.cpp
// Functions: 0x006c7260 to 0x006c7260, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <string.h>

extern "C" unsigned long __stdcall GetTickCount(void);

// Unit-local stand-ins; the names are not known.
struct fn_006c7260_node
{
	int field_00;
	unsigned long field_04;
	char *field_08;
	char *field_0c;
	int field_10;
	char field_14[8];
	int *field_1c;
	int field_20;
	fn_006c7260_node *field_24;
};

#include "unsorted/fn_006c7260_key.h"





struct fn_006c7260_list
{
	char field_00[0x384];
	fn_006c7260_node *field_384;
};

// FUNCTION: STARFLEETOP 0x006c7260
fn_006c7260_node *fn_006c7260( fn_006c7260_list *list, int count, fn_006c7260_key *keys )
{
	for( fn_006c7260_node *node = list->field_384; node; node = node->field_24 )
	{
		for( int i = 0; i < count; i++ )
		{
			if( node->field_00 != keys[i].field_00 )
				continue;
			char *first = keys[i].field_04;
			char *second = keys[i].field_08;
			if( ( ( !first && !node->field_08 ) || ( first && node->field_08 && !stricmp( first, node->field_08 ) ) )
				&& ( ( !second && !node->field_0c ) || ( second && node->field_0c && !stricmp( second, node->field_0c ) ) ) )
			{
				node->field_04 = GetTickCount() + 30000;
				return node;
			}
		}
	}
	return 0;
}

// HYPOTHESIS: the record handed to these handlers; only the members read here are declared.
struct fn_006c77a0_message
{
	char field_00[8];
	const char *field_08;
	const char *field_0c;
	const char *field_10;
	char field_14[0xc];
	const char **field_20;
	int field_24;
};

int fn_006c30f0(int *object, const char *format, ...);
int fn_006c3f80(int chat, int type, void *callback, void *args, void *param, int id, const char *channel, int size);
int fn_006c5620(int chat, const char *channel);
void fn_006c5680(int chat, const char *channel, const int *callbacks);
void fn_006c57e0(int chat, const char *channel);
int *fn_006c5870(int chat, const char *channel);
int fn_006c58f0(int chat, const char *channel);
void fn_006c5990(int chat, const char *channel, const char *topic);
int fn_006c5a40(int chat, const char *channel);
void fn_006c5aa0(int chat, const char *nick, const char *channel, int mode, const char *user, const char *host);
void fn_006c5b80(int chat, const char *nick, const char *channel);

// HYPOTHESIS: the arguments of callback type 6; the layout is taken from the stores below.
struct fn_006c7300_args
{
	const char *m_channel;
	const char *m_nick;
	int m_mode;
};

// HYPOTHESIS: the arguments of callback type 12; the layout is taken from the stores below.
struct fn_006c7300_channel_args
{
	const char *m_channel;
};

// MATCH-ONLY: the cast hides the "..." of fn_006c30f0 in 0x006c7300, whose call shares one stack cleanup
// with the two calls before it; the compiler cleans up before a call it sees as variadic.
typedef int (*fn_006c7300_format)(int *object, const char *format, const char *channel);

// FUNCTION: STARFLEETOP 0x006c7300
void fn_006c7300(int chat, fn_006c77a0_message *message)
{
	int *state = (int *)chat;
	if (message->field_24 != 1)
		return;
	const char *channel = message->field_20[0];
	const char *nick = message->field_08;
	const char *user = message->field_0c;
	const char *host = message->field_10;
	int mode;
	if (*nick == '@') {
		nick++;
		mode = 2;
	}
	else if (*nick == '+') {
		nick++;
		mode = 1;
	}
	else
		mode = 0;
	if (strcmp(nick, (const char *)state + 0x160) == 0) {
		if (!fn_006c5620(chat, channel))
			return;
		fn_006c7260_key key;
		memset(&key, 0, sizeof(key));
		key.field_00 = 1;
		key.field_04 = (char *)channel;
		fn_006c7260_node *node = fn_006c7260((fn_006c7260_list *)chat, 1, &key);
		if (!node)
			return;
		int *request = node->field_1c;
		fn_006c5680(chat, channel, request);
		fn_006c5990(chat, channel, (const char *)request + 0x34);
		request[0x30 / 4] = 1;
		((fn_006c7300_format)fn_006c30f0)(state + 6, "MODE %s", channel);
	}
	else {
		if (fn_006c58f0(chat, channel))
			fn_006c5aa0(chat, nick, channel, mode, user, host);
		if (fn_006c5a40(chat, channel)) {
			int *events = fn_006c5870(chat, channel);
			if (events) {
				if (events[0x8 / 4]) {
					fn_006c7300_args args;
					args.m_channel = channel;
					args.m_nick = nick;
					args.m_mode = mode;
					fn_006c3f80(chat, 6, (void *)events[0x8 / 4], &args, (void *)events[0x2c / 4], 0, channel, sizeof(args));
				}
				if (events[0x20 / 4]) {
					fn_006c7300_channel_args args;
					args.m_channel = channel;
					fn_006c3f80(chat, 12, (void *)events[0x20 / 4], &args, (void *)events[0x2c / 4], 0, channel, sizeof(args));
				}
			}
		}
	}
}

// HYPOTHESIS: the arguments of callback type 7; the layout is taken from the stores below.
struct fn_006c74c0_args
{
	const char *m_channel;
	const char *m_nick;
	int m_why;
	const char *m_reason;
	const char *m_kicker;
};

// FUNCTION: STARFLEETOP 0x006c74c0
void fn_006c74c0(int chat, fn_006c77a0_message *message)
{
	const char *nick = message->field_08;
	const char *channel = message->field_20[0];
	const char *reason = message->field_20[1];
	if (strcmp(nick, (const char *)chat + 0x160) == 0)
		return;
	fn_006c5b80(chat, nick, channel);
	if (fn_006c5a40(chat, channel)) {
		int *events = fn_006c5870(chat, channel);
		if (events) {
			if (events[0xc / 4]) {
				fn_006c74c0_args args;
				args.m_channel = channel;
				args.m_nick = nick;
				args.m_why = 0;
				args.m_reason = reason;
				args.m_kicker = NULL;
				fn_006c3f80(chat, 7, (void *)events[0xc / 4], &args, (void *)events[0x2c / 4], 0, channel, sizeof(args));
			}
			if (events[0x20 / 4]) {
				fn_006c7300_channel_args args;
				args.m_channel = channel;
				fn_006c3f80(chat, 12, (void *)events[0x20 / 4], &args, (void *)events[0x2c / 4], 0, channel, sizeof(args));
			}
		}
	}
}

// HYPOTHESIS: the arguments of callback type 5; the layout is taken from the stores below.
struct fn_006c75b0_args
{
	const char *m_channel;
	const char *m_kicker;
	const char *m_reason;
};

// FUNCTION: STARFLEETOP 0x006c75b0
void fn_006c75b0(int chat, fn_006c77a0_message *message)
{
	if (message->field_24 != 2 && message->field_24 != 3)
		return;
	const char *channel = message->field_20[0];
	const char *nick = message->field_20[1];
	const char *kicker = message->field_08;
	const char *reason;
	if (message->field_24 == 3)
		reason = message->field_20[2];
	else
		reason = "";
	fn_006c5b80(chat, nick, channel);
	int *events = fn_006c5870(chat, channel);
	if (!events)
		return;
	if (stricmp(nick, (const char *)chat + 0x160) == 0) {
		if (events[0x4 / 4]) {
			fn_006c75b0_args args;
			args.m_channel = channel;
			args.m_kicker = kicker;
			args.m_reason = reason;
			fn_006c3f80(chat, 5, (void *)events[0x4 / 4], &args, (void *)events[0x2c / 4], 0, NULL, sizeof(args));
		}
		fn_006c57e0(chat, channel);
	}
	else if (fn_006c5a40(chat, channel)) {
		if (events[0xc / 4]) {
			fn_006c74c0_args args;
			args.m_channel = channel;
			args.m_nick = nick;
			args.m_why = 2;
			args.m_reason = reason;
			args.m_kicker = kicker;
			fn_006c3f80(chat, 7, (void *)events[0xc / 4], &args, (void *)events[0x2c / 4], 0, channel, sizeof(args));
		}
		if (events[0x20 / 4]) {
			fn_006c7300_channel_args args;
			args.m_channel = channel;
			fn_006c3f80(chat, 12, (void *)events[0x20 / 4], &args, (void *)events[0x2c / 4], 0, channel, sizeof(args));
		}
	}
}

void fn_006c5bf0(int chat, const char *nick, void (*callback)(int, const char *, const char *, void *), void *param);

// FUNCTION: STARFLEETOP 0x006c76f0
void fn_006c76f0(int chat, const char *nick, const char *channel, void *param)
{
	fn_006c5b80(chat, nick, channel);
	if (fn_006c5a40(chat, channel)) {
		int *events = fn_006c5870(chat, channel);
		if (events) {
			if (events[0xc / 4]) {
				fn_006c74c0_args args;
				args.m_channel = channel;
				args.m_nick = nick;
				args.m_why = 1;
				args.m_reason = (const char *)param;
				args.m_kicker = NULL;
				fn_006c3f80(chat, 7, (void *)events[0xc / 4], &args, (void *)events[0x2c / 4], 0, channel, sizeof(args));
			}
			if (events[0x20 / 4]) {
				fn_006c7300_channel_args args;
				args.m_channel = channel;
				fn_006c3f80(chat, 12, (void *)events[0x20 / 4], &args, (void *)events[0x2c / 4], 0, channel, sizeof(args));
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x006c77a0
void fn_006c77a0(int chat, fn_006c77a0_message *message)
{
	if (message->field_24 == 1)
		fn_006c5bf0(chat, message->field_08, fn_006c76f0, (void *)message->field_20[0]);
}

// FUNCTION: STARFLEETOP 0x006c77d0
void fn_006c77d0(int chat, const char *nick, const char *channel, void *param)
{
	fn_006c5b80(chat, nick, channel);
	if (fn_006c5a40(chat, channel)) {
		int *events = fn_006c5870(chat, channel);
		if (events) {
			if (events[0xc / 4]) {
				fn_006c74c0_args args;
				args.m_channel = channel;
				args.m_nick = nick;
				args.m_why = 3;
				args.m_reason = (const char *)param;
				args.m_kicker = NULL;
				fn_006c3f80(chat, 7, (void *)events[0xc / 4], &args, (void *)events[0x2c / 4], 0, channel, sizeof(args));
			}
			if (events[0x20 / 4]) {
				fn_006c7300_channel_args args;
				args.m_channel = channel;
				fn_006c3f80(chat, 12, (void *)events[0x20 / 4], &args, (void *)events[0x2c / 4], 0, channel, sizeof(args));
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x006c7880
void fn_006c7880(int chat, fn_006c77a0_message *message)
{
	if (message->field_24 == 2)
		fn_006c5bf0(chat, message->field_20[0], fn_006c77d0, (void *)message->field_20[1]);
}

void fn_006c5a60(int chat, const char *channel, const char *password);

// HYPOTHESIS: the arguments of callback type 9; the layout is taken from the stores below.
struct fn_006c78b0_args
{
	const char *m_channel;
	const char *m_password;
};

// FUNCTION: STARFLEETOP 0x006c78b0
void fn_006c78b0(int chat, fn_006c77a0_message *message)
{
	if (message->field_24 == 2) {
		const char *channel = message->field_20[0];
		const char *password = message->field_20[1];
		fn_006c5a60(chat, channel, password);
		int *events = fn_006c5870(chat, channel);
		if (events && events[0x14 / 4]) {
			fn_006c78b0_args args;
			args.m_channel = channel;
			args.m_password = password;
			fn_006c3f80(chat, 9, (void *)events[0x14 / 4], &args, (void *)events[0x2c / 4], 0, channel, sizeof(args));
		}
	}
}

#include <stdlib.h>
#include "unsorted/fn_006c6ad0_mode.h"

int fn_006c5910(int chat, const char *channel, int *mode);
void fn_006c5950(int chat, const char *channel, const int *mode);
void fn_006c5dd0(int chat, const char *nick, const char *channel, int mode, int enable);
fn_006c6ad0_mode *fn_006c6ad0(const char *text, void **params, int count);
void fn_006c6d00(int *flags, fn_006c6ad0_mode *modes);

// FUNCTION: STARFLEETOP 0x006c7920
void fn_006c7920(int chat, fn_006c77a0_message *message)
{
	if (message->field_24 < 2)
		return;
	const char *channel = message->field_20[0];
	const char *text = message->field_20[1];
	if (!fn_006c58f0(chat, channel))
		return;
	fn_006c6ad0_mode *modes = fn_006c6ad0(text, (void **)(message->field_20 + 2), message->field_24 - 2);
	if (!modes)
		return;
	for (fn_006c6ad0_mode *mode = modes; mode->m_type; mode++) {
		switch (mode->m_type) {
		case 11:
			if (mode->m_param)
				fn_006c5dd0(chat, (const char *)mode->m_param, channel, 1, mode->m_enable);
			break;
		case 10:
			if (mode->m_param)
				fn_006c5dd0(chat, (const char *)mode->m_param, channel, 2, mode->m_enable);
			break;
		case 6:
			if (mode->m_enable)
				fn_006c5990(chat, channel, (const char *)mode->m_param);
			else
				fn_006c5990(chat, channel, NULL);
			break;
		}
	}
	int flags[7];
	if (!fn_006c5910(chat, channel, flags)) {
		free(modes);
		return;
	}
	fn_006c6d00(flags, modes);
	fn_006c5950(chat, channel, flags);
	free(modes);
}

// FUNCTION: STARFLEETOP 0x006c7a30
void fn_006c7a30(int chat, fn_006c77a0_message *message)
{
	int *state = (int *)chat;
	if (message->field_24 == 1) {
		if (state[1]) {
			state[1] = 0;
			if (state[0x10 / 4])
				((void (*)(int, int, void *))state[0x10 / 4])(chat, 0, (void *)state[0x14 / 4]);
		} else if (state[0x36c / 4]) {
			const char *text = message->field_20[0];
			fn_006c3f80(chat, 1, (void *)state[0x36c / 4], &text, (void *)state[0x378 / 4], 0, 0, sizeof(text));
		}
	}
}

// HYPOTHESIS: the arguments of callback type 3; the layout is taken from the stores below.
struct fn_006c7aa0_args
{
	const char *m_first;
	const char *m_second;
};

// FUNCTION: STARFLEETOP 0x006c7aa0
void fn_006c7aa0(int chat, fn_006c77a0_message *message)
{
	int *state = (int *)chat;
	if (message->field_24 == 2 && state[0x374 / 4]) {
		fn_006c7aa0_args args;
		args.m_first = message->field_20[1];
		args.m_second = message->field_08;
		fn_006c3f80(chat, 3, (void *)state[0x374 / 4], &args, (void *)state[0x378 / 4], 0, 0, sizeof(args));
	}
}

// HYPOTHESIS: the names a request of type 3 or 15 collects; the layout is taken from the uses below.
struct fn_006c7af0_names
{
	int m_capacity;
	int m_count;
	char **m_nicks;
	int *m_modes;
};

// FUNCTION: STARFLEETOP 0x006c7af0
void fn_006c7af0(int chat, fn_006c77a0_message *message)
{
	if (message->field_24 != 4)
		return;
	const char *channel = message->field_20[2];
	char *names = (char *)message->field_20[3];
	fn_006c7260_key keys[4];
	memset(keys, 0, sizeof(keys));
	keys[0].field_00 = 1;
	keys[0].field_04 = (char *)channel;
	keys[1].field_00 = 15;
	keys[1].field_04 = (char *)channel;
	keys[2].field_00 = 3;
	keys[2].field_04 = (char *)channel;
	keys[3].field_00 = 3;
	fn_006c7260_node *node = fn_006c7260((fn_006c7260_list *)chat, 4, keys);
	if (!node)
		return;
	fn_006c7af0_names *data;
	if (node->field_00 != 1)
		data = (fn_006c7af0_names *)node->field_1c;
	for (char *nick = strtok(names, " "); nick; nick = strtok(NULL, " ")) {
		int mode;
		if (*nick == '@') {
			mode = 2;
			nick++;
		}
		else if (*nick == '+') {
			mode = 1;
			nick++;
		}
		else
			mode = 0;
		if (node->field_00 != 1) {
			if (data->m_count == data->m_capacity) {
				void *grown = realloc(data->m_nicks, (data->m_capacity + 100) * sizeof(char *));
				if (!grown)
					return;
				data->m_nicks = (char **)grown;
				grown = realloc(data->m_modes, (data->m_capacity + 100) * sizeof(int));
				if (!grown)
					return;
				data->m_modes = (int *)grown;
				data->m_capacity += 100;
			}
			int size = strlen(nick) + 1;
			char *copy = (char *)malloc(size);
			if (!copy)
				return;
			memcpy(copy, nick, size);
			data->m_nicks[data->m_count] = copy;
			data->m_modes[data->m_count] = mode;
			data->m_count++;
		}
		if (node->field_00 == 1 || node->field_00 == 15)
			fn_006c5aa0(chat, nick, channel, mode, NULL, NULL);
	}
}

void fn_006c5a10(int chat, const char *channel);
void fn_006c63b0(int chat, int *request, int *args);

// HYPOTHESIS: the arguments of callback type 16; the layout is taken from the stores below.
struct fn_006c7cb0_channel_args
{
	int m_success;
	const char *m_channel;
};

// HYPOTHESIS: the arguments a request of type 15 gets; the layout is taken from the stores below.
struct fn_006c7cb0_names_args
{
	const char *m_channel;
	int m_count;
	char **m_nicks;
	int *m_modes;
};

// HYPOTHESIS: the arguments of callback type 20; the layout is taken from the stores below.
struct fn_006c7cb0_success_args
{
	int m_success;
	const char *m_channel;
	int m_count;
	char **m_nicks;
	int *m_modes;
};

// FUNCTION: STARFLEETOP 0x006c7cb0
void fn_006c7cb0(int chat, fn_006c77a0_message *message)
{
	if (message->field_24 != 3)
		return;
	const char *channel = message->field_20[1];
	if (strcmp(channel, "*") == 0)
		channel = NULL;
	fn_006c7260_key keys[4];
	memset(keys, 0, sizeof(keys));
	keys[0].field_00 = 1;
	keys[0].field_04 = (char *)channel;
	keys[1].field_00 = 15;
	keys[1].field_04 = (char *)channel;
	keys[2].field_00 = 3;
	keys[2].field_04 = (char *)channel;
	keys[3].field_00 = 3;
	fn_006c7260_node *node = fn_006c7260((fn_006c7260_list *)chat, 4, keys);
	if (!node)
		return;
	if (node->field_00 == 1) {
		fn_006c7cb0_channel_args args;
		args.m_success = 1;
		args.m_channel = channel;
		if (!node->field_10)
			fn_006c5a10(chat, channel);
		fn_006c63b0(chat, (int *)node, (int *)&args);
	}
	else if (node->field_00 == 15) {
		fn_006c7af0_names *data = (fn_006c7af0_names *)node->field_1c;
		fn_006c7cb0_names_args args;
		args.m_channel = channel;
		args.m_count = data->m_count;
		args.m_nicks = data->m_nicks;
		args.m_modes = data->m_modes;
		fn_006c63b0(chat, (int *)node, (int *)&args);
	}
	else if (node->field_00 == 3) {
		fn_006c7af0_names *data = (fn_006c7af0_names *)node->field_1c;
		fn_006c7cb0_success_args args;
		args.m_success = 1;
		args.m_channel = channel;
		args.m_count = data->m_count;
		args.m_nicks = data->m_nicks;
		args.m_modes = data->m_modes;
		fn_006c63b0(chat, (int *)node, (int *)&args);
	}
}

// HYPOTHESIS: the arguments of callback type 17; the layout is taken from the stores below.
struct fn_006c7e10_args
{
	int m_success;
	const char *m_channel;
	const char *m_text;
};

// FUNCTION: STARFLEETOP 0x006c7e10
void fn_006c7e10(int chat, fn_006c77a0_message *message)
{
	if (message->field_24 != 3)
		return;
	const char *channel = message->field_20[1];
	const char *text = message->field_20[2];
	fn_006c5a60(chat, channel, text);
	fn_006c7260_key key;
	memset(&key, 0, sizeof(key));
	key.field_00 = 2;
	key.field_04 = (char *)channel;
	fn_006c7260_node *node = fn_006c7260((fn_006c7260_list *)chat, 1, &key);
	if (node) {
		fn_006c7e10_args args;
		args.m_success = 1;
		args.m_channel = channel;
		args.m_text = text;
		fn_006c63b0(chat, (int *)node, (int *)&args);
	}
	else {
		int *events = fn_006c5870(chat, channel);
		if (events && events[0x14 / 4]) {
			fn_006c78b0_args args;
			args.m_channel = channel;
			args.m_password = text;
			fn_006c3f80(chat, 9, (void *)events[0x14 / 4], &args, (void *)events[0x2c / 4], 0, channel, sizeof(args));
		}
	}
}

// FUNCTION: STARFLEETOP 0x006c7ed0
void fn_006c7ed0(int chat, fn_006c77a0_message *message)
{
	if (message->field_24 < 2)
		return;
	const char *channel = message->field_20[1];
	fn_006c7260_key key;
	memset(&key, 0, sizeof(key));
	key.field_00 = 2;
	key.field_04 = (char *)channel;
	fn_006c7260_node *node = fn_006c7260((fn_006c7260_list *)chat, 1, &key);
	if (node) {
		fn_006c7e10_args args;
		args.m_success = 1;
		args.m_channel = channel;
		args.m_text = "";
		fn_006c63b0(chat, (int *)node, (int *)&args);
	}
	else {
		int *events = fn_006c5870(chat, channel);
		if (events && events[0x14 / 4]) {
			fn_006c78b0_args args;
			args.m_channel = channel;
			args.m_password = "";
			fn_006c3f80(chat, 9, (void *)events[0x14 / 4], &args, (void *)events[0x2c / 4], 0, channel, sizeof(args));
		}
	}
}

void fn_006c6da0(int chat, int result);

// HYPOTHESIS: the arguments of callback type 27; the layout is taken from the stores below.
struct fn_006c7f90_args
{
	int m_success;
	const char *m_first;
	const char *m_second;
};

// FUNCTION: STARFLEETOP 0x006c7f90
void fn_006c7f90(int chat, fn_006c77a0_message *message)
{
	int *state = (int *)chat;
	if (message->field_24 != 3)
		return;
	const char *first = message->field_20[0];
	const char *second = message->field_20[1];
	fn_006c7260_key key;
	memset(&key, 0, sizeof(key));
	key.field_00 = 9;
	key.field_04 = (char *)first;
	key.field_08 = (char *)second;
	fn_006c7260_node *node = fn_006c7260((fn_006c7260_list *)chat, 1, &key);
	if (node) {
		fn_006c7f90_args args;
		args.m_success = 0;
		args.m_first = first;
		args.m_second = second;
		fn_006c63b0(chat, (int *)node, (int *)&args);
	}
	else if (state[1])
		fn_006c6da0(chat, 0);
}

void fn_006c5f10(int chat, const char *nick, const char *user, const char *host);

// HYPOTHESIS: the arguments of callback type 24; the layout is taken from the stores below.
struct fn_006c8020_mode_args
{
	int m_success;
	const char *m_channel;
	const char *m_nick;
	int m_mode;
};

// HYPOTHESIS: the arguments of callback type 22; the layout is taken from the stores below.
struct fn_006c8020_user_args
{
	int m_success;
	const char *m_nick;
	const char *m_user;
	const char *m_host;
};

// HYPOTHESIS: the arguments of callback type 23; the layout is taken from the stores below.
struct fn_006c8020_channel_args
{
	int m_success;
	const char *m_channel;
	const char *m_nick;
	const char *m_user;
	const char *m_host;
};

// FUNCTION: STARFLEETOP 0x006c8020
void fn_006c8020(int chat, fn_006c77a0_message *message)
{
	if (message->field_24 != 8)
		return;
	const char *channel = message->field_20[1];
	const char *user = message->field_20[2];
	const char *host = message->field_20[3];
	const char *nick = message->field_20[5];
	fn_006c5f10(chat, nick, user, host);
	fn_006c7260_key keys[3];
	memset(keys, 0, sizeof(keys));
	keys[0].field_00 = 6;
	keys[0].field_04 = (char *)nick;
	keys[0].field_08 = (char *)channel;
	keys[1].field_00 = 10;
	keys[1].field_04 = (char *)nick;
	keys[2].field_00 = 11;
	keys[2].field_04 = (char *)channel;
	fn_006c7260_node *node = fn_006c7260((fn_006c7260_list *)chat, 3, keys);
	if (!node)
		return;
	if (node->field_00 == 6) {
		int mode = 0;
		if (strchr(message->field_20[6], '@'))
			mode = 2;
		if (strchr(message->field_20[6], '+'))
			mode |= 1;
		fn_006c8020_mode_args args;
		args.m_success = 1;
		args.m_channel = channel;
		args.m_nick = nick;
		args.m_mode = mode;
		fn_006c63b0(chat, (int *)node, (int *)&args);
	}
	else if (node->field_00 == 10) {
		fn_006c8020_user_args args;
		args.m_success = 1;
		args.m_nick = nick;
		args.m_user = user;
		args.m_host = host;
		fn_006c63b0(chat, (int *)node, (int *)&args);
	}
	else if (node->field_00 == 11) {
		int *request = (int *)node;
		if (request[0x10 / 4]) {
			fn_006c8020_channel_args args;
			args.m_success = 1;
			args.m_channel = node->field_08;
			args.m_nick = nick;
			args.m_user = user;
			args.m_host = host;
			fn_006c3f80(chat, 23, (void *)request[0x10 / 4], &args, (void *)request[0x18 / 4], request[0x20 / 4], 0, sizeof(args));
		}
	}
}

// FUNCTION: STARFLEETOP 0x006c81c0
void fn_006c81c0(int chat, fn_006c77a0_message *message)
{
	if (message->field_24 != 3)
		return;
	const char *name = message->field_20[1];
	fn_006c7260_key keys[2];
	memset(keys, 0, sizeof(keys));
	keys[0].field_00 = 10;
	keys[0].field_04 = (char *)name;
	keys[1].field_00 = 11;
	keys[1].field_04 = (char *)name;
	fn_006c7260_node *node = fn_006c7260((fn_006c7260_list *)chat, 2, keys);
	if (!node)
		return;
	if (node->field_00 == 10) {
		fn_006c8020_user_args args;
		args.m_success = 0;
		args.m_nick = name;
		args.m_user = NULL;
		args.m_host = NULL;
		fn_006c63b0(chat, (int *)node, (int *)&args);
	}
	else if (node->field_00 == 11) {
		fn_006c8020_channel_args args;
		args.m_success = 1;
		args.m_channel = name;
		args.m_nick = NULL;
		args.m_user = NULL;
		args.m_host = NULL;
		fn_006c63b0(chat, (int *)node, (int *)&args);
	}
}

char* fn_006c83d0( const char* path, int* pSize );

// HYPOTHESIS: the data of a request of type 12; the layout is taken from the uses below.
struct fn_006c8280_data
{
	int m_count;
	char **m_keys;
	int field_08;
};

// HYPOTHESIS: the arguments of callback type 30; the layout is taken from the stores below.
struct fn_006c8280_args
{
	int m_success;
	const char *m_name;
	int m_count;
	char **m_keys;
	char **m_values;
};

// FUNCTION: STARFLEETOP 0x006c8280
void fn_006c8280(int chat, fn_006c77a0_message *message)
{
	if (message->field_24 != 4)
		return;
	const char *name = message->field_20[1];
	const char *id = message->field_20[2];
	const char *text = message->field_20[3];
	fn_006c7260_key key;
	memset(&key, 0, sizeof(key));
	key.field_00 = 12;
	key.field_04 = (char *)id;
	fn_006c7260_node *node = fn_006c7260((fn_006c7260_list *)chat, 1, &key);
	if (!node)
		return;
	fn_006c8280_data *data = (fn_006c8280_data *)node->field_1c;
	int count = data->m_count;
	char **values = (char **)malloc(count * sizeof(char *));
	if (!values)
		return;
	int i;
	for (i = 0; i < count; i++) {
		int size;
		values[i] = fn_006c83d0(text, &size);
		if (values[i])
			text += size;
	}
	fn_006c8280_args args;
	args.m_success = 1;
	args.m_name = name;
	args.m_count = count;
	args.m_keys = data->m_keys;
	args.m_values = values;
	if (!data->field_08)
		fn_006c63b0(chat, (int *)node, (int *)&args);
	else {
		int *request = (int *)node;
		fn_006c3f80(chat, 30, (void *)request[0x10 / 4], &args, (void *)request[0x18 / 4], request[0x20 / 4], 0, sizeof(args));
	}
	for (i = 0; i < count; i++)
		free(values[i]);
	free(values);
}
