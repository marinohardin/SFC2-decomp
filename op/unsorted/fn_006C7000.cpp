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
	char field_10[0x14];
	fn_006c7260_node *field_24;
};

struct fn_006c7260_key
{
	int field_00;
	char *field_04;
	char *field_08;
};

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
	char field_0c[0x14];
	const char **field_20;
	int field_24;
};

void fn_006c5bf0(int chat, const char *nick, void (*callback)(int, const char *, const char *, void *), void *param);
void fn_006c76f0(int chat, const char *nick, const char *channel, void *param);

// FUNCTION: STARFLEETOP 0x006c77a0
void fn_006c77a0(int chat, fn_006c77a0_message *message)
{
	if (message->field_24 == 1)
		fn_006c5bf0(chat, message->field_08, fn_006c76f0, (void *)message->field_20[0]);
}

void fn_006c77d0(int chat, const char *nick, const char *channel, void *param);

// FUNCTION: STARFLEETOP 0x006c7880
void fn_006c7880(int chat, fn_006c77a0_message *message)
{
	if (message->field_24 == 2)
		fn_006c5bf0(chat, message->field_20[0], fn_006c77d0, (void *)message->field_20[1]);
}

void fn_006c5a60(int chat, const char *channel, const char *password);
int *fn_006c5870(int chat, const char *channel);
int fn_006c3f80(int chat, int type, void *callback, void *args, void *param, int id, const char *channel, int size);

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
