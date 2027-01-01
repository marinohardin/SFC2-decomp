// Unit:      unsorted/fn_006C5000.cpp
// Functions: 0x006c5090 to 0x006c5f10, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

void fn_006c3a90(int *entry);
void fn_006c5a10(int chat, const char *channel);

// HYPOTHESIS: callback arguments are packed in 32-bit slots followed by a user parameter.
// FUNCTION: STARFLEETOP 0x006c5090
void fn_006c5090(int chat, int *entry)
{
	int param = entry[3];
	switch (entry[0]) {
	// One body per message type: the compiler merges only those that got the same registers.
	case 0: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int))entry[1])(chat, args[0], param);
		break;
	}
	case 1: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int))entry[1])(chat, args[0], param);
		break;
	}
	case 2: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], param);
		break;
	}
	case 3: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int))entry[1])(chat, args[0], args[1], param);
		break;
	}
	case 4: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], param);
		break;
	}
	case 5: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], param);
		break;
	}
	case 6: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], param);
		break;
	}
	case 7: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], args[4], param);
		break;
	}
	case 8: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], param);
		break;
	}
	case 9: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int))entry[1])(chat, args[0], args[1], param);
		break;
	}
	case 10: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int))entry[1])(chat, args[0], args[1], param);
		break;
	}
	case 11: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], param);
		break;
	}
	case 12: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int))entry[1])(chat, args[0], param);
		break;
	}
	case 13: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int))entry[1])(chat, args[0], param);
		break;
	}
	case 14: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], args[4], param);
		break;
	}
	case 15: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], args[4], param);
		break;
	}
	case 16: {
		int *args = (int *)entry[2];
		void (*callback)(int, int, int, int) = (void (*)(int, int, int, int))entry[1];
		fn_006c5a10(chat, (const char *)args[1]);
		callback(chat, args[0], args[1], param);
		break;
	}
	case 17: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], param);
		break;
	}
	case 18: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], param);
		break;
	}
	case 19: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], param);
		break;
	}
	case 20: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], args[4], param);
		break;
	}
	case 21: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], args[4], args[5], args[6], param);
		break;
	}
	case 22: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], param);
		break;
	}
	case 23: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], args[4], param);
		break;
	}
	case 24: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], param);
		break;
	}
	case 25: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], param);
		break;
	}
	case 26: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int))entry[1])(chat, args[0], args[1], param);
		break;
	}
	case 27: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], param);
		break;
	}
	case 28: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], param);
		break;
	}
	case 29: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], param);
		break;
	}
	case 30: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], args[4], param);
		break;
	}
	case 31: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], args[4], args[5], param);
		break;
	}
	}
	fn_006c3a90(entry);
}

#include <string.h>

struct fn_006c1510_pool;
int fn_006cc900(fn_006c1510_pool *pool);
void *fn_006c15c0(fn_006c1510_pool *pool, int index);
void fn_006c1730(fn_006c1510_pool *pool, int index);
int fn_006c58f0(int chat, const char *channel);
int fn_006c5a40(int chat, const char *channel);

struct fn_006cc530_record;
unsigned long fn_006cc900(fn_006cc530_record *record);

// MATCH-ONLY: the original sets no return value on the way out of the loop, so it probably
// returns void; its claimed caller 0x006c25e0 names it as int, and the early return keeps that legal.
// FUNCTION: STARFLEETOP 0x006c5330
int fn_006c5330(int chat, int id)
{
	int *state = (int *)chat;
	int i = 0;
	int count = (int)fn_006cc900((fn_006cc530_record *)state[0x390 / 4]);
	if (count <= 0)
		return count;
	do {
		int *entry = (int *)fn_006c15c0((fn_006c1510_pool *)state[0x390 / 4], i);
		if (entry[5] && !fn_006c58f0(chat, (const char *)entry[5])) {
			fn_006c3a90(entry);
			fn_006c1730((fn_006c1510_pool *)state[0x390 / 4], i);
		}
		else if ((entry[5] && !fn_006c5a40(chat, (const char *)entry[5])) || (id && entry[4] != id))
			i++;
		else {
			int copy[6];
			memcpy(copy, entry, sizeof(copy));
			fn_006c1730((fn_006c1510_pool *)state[0x390 / 4], i);
			fn_006c5090(chat, copy);
			if (id)
				break;
		}
	} while ((int)fn_006cc900((fn_006cc530_record *)state[0x390 / 4]) > i);
}

int fn_006c5430(int chat, int id);

// FUNCTION: STARFLEETOP 0x006c5410
int fn_006c5410(int chat, int id)
{
	return fn_006c5430(chat, id) != -1;
}

// FUNCTION: STARFLEETOP 0x006c5430
int fn_006c5430(int chat, int id)
{
	int *state = (int *)chat;
	int count = (int)fn_006cc900((fn_006cc530_record *)state[0x390 / 4]);
	for (int i = 0; i < count; i++) {
		int *entry = (int *)fn_006c15c0((fn_006c1510_pool *)state[0x390 / 4], i);
		if (entry[4] == id)
			return i;
	}
	return -1;
}

#include <stdlib.h>

struct fn_006bf5f0_table;
fn_006bf5f0_table *fn_006bf5c0(int size, int buckets, int (*hash)(const void *, int),
	int (*compare)(const void *, const void *), void (*release)(void *));
void fn_006bf660(fn_006bf5f0_table *table);
fn_006c1510_pool *fn_006c1510(unsigned long size, unsigned long count, void (*param)(void *));
int fn_006c54f0(const void *key, int buckets);
int fn_006c57b0(const void *a, const void *b);
void fn_006c5540(void *entry);

// FUNCTION: STARFLEETOP 0x006c5480
int fn_006c5480(int chat)
{
	int *state = (int *)chat;
	state[0x37c / 4] = (int)fn_006bf5c0(348, 127, fn_006c54f0, fn_006c57b0, fn_006c5540);
	if (!state[0x37c / 4])
		return 0;
	state[0x380 / 4] = (int)fn_006c1510(348, 0, NULL);
	if (!state[0x380 / 4]) {
		fn_006bf660((fn_006bf5f0_table *)state[0x37c / 4]);
		return 0;
	}
	return 1;
}

#include <ctype.h>

int fn_006c5500(const char *name);

// FUNCTION: STARFLEETOP 0x006c54f0
int fn_006c54f0(const void *key, int buckets)
{
	return fn_006c5500((const char *)key);
}

// FUNCTION: STARFLEETOP 0x006c5500
int fn_006c5500(const char *name)
{
	int sum = 0;
	int c;
	while ((c = *name++) != 0)
		sum += tolower(c);
	return sum % 127;
}

// FUNCTION: STARFLEETOP 0x006c5540
void fn_006c5540(void *entry)
{
	int *state = (int *)entry;
	free((void *)state[0xd4 / 4]);
	if (state[0xb0 / 4])
		fn_006bf660((fn_006bf5f0_table *)state[0xb0 / 4]);
}

void fn_006c1560(fn_006c1510_pool *pool);

// FUNCTION: STARFLEETOP 0x006c5570
void fn_006c5570(int chat)
{
	int *state = (int *)chat;
	if (state[0x37c / 4])
		fn_006bf660((fn_006bf5f0_table *)state[0x37c / 4]);
	if (state[0x380 / 4])
		fn_006c1560((fn_006c1510_pool *)state[0x380 / 4]);
}

void fn_006c15e0(fn_006c1510_pool *pool, void *element);

// FUNCTION: STARFLEETOP 0x006c55a0
void fn_006c55a0(int chat, const char *channel)
{
	char entry[348];
	memset(entry, 0, sizeof(entry));
	strcpy(entry, channel);
	fn_006c15e0((fn_006c1510_pool *)((int *)chat)[0x380 / 4], entry);
}

// FUNCTION: STARFLEETOP 0x006c5600
int fn_006c5600(const void *a, const void *b)
{
	return stricmp((const char *)a, (const char *)b);
}

// FUNCTION: STARFLEETOP 0x006c5620
int fn_006c5620(int chat, const char *channel)
{
	int *state = (int *)chat;
	int count = fn_006cc900((fn_006c1510_pool *)state[0x380 / 4]);
	for (int i = 0; i < count; i++) {
		const char *name = (const char *)fn_006c15c0((fn_006c1510_pool *)state[0x380 / 4], i);
		if (!stricmp(name, channel))
			return 1;
	}
	return 0;
}

int fn_006c5600(const void *a, const void *b);
int fn_006c1780(fn_006c1510_pool *pool, const void *key, int (*compare)(const void *, const void *), int start, int flag);
void fn_006c16e0(fn_006c1510_pool *pool, int index);
void fn_006bf6a0(fn_006bf5f0_table *table, void *element);
int fn_006c57a0(const void *key, int buckets);
void fn_006c57d0(void *entry);

// FUNCTION: STARFLEETOP 0x006c5680
void fn_006c5680(int chat, const char *channel, const int *callbacks)
{
	char *topic = (char *)malloc(2);
	if (!topic)
		return;
	memcpy(topic, "", 1);
	int entry[87];
	memset(entry, 0, sizeof(entry));
	memcpy(entry + 0x80 / 4, callbacks, 48);
	strcpy((char *)entry, channel);
	entry[0xb0 / 4] = (int)fn_006bf5c0(184, 127, fn_006c57a0, fn_006c57b0, fn_006c57d0);
	if (!entry[0xb0 / 4])
		return;
	int *state = (int *)chat;
	entry[0xd0 / 4] = 0;
	entry[0xd4 / 4] = (int)topic;
	entry[0xd8 / 4] = 0;
	((char *)entry)[0xdc] = 0;
	int i = fn_006c1780((fn_006c1510_pool *)state[0x380 / 4], entry, fn_006c5600, 0, 0);
	if (i != -1)
		fn_006c16e0((fn_006c1510_pool *)state[0x380 / 4], i);
	fn_006bf6a0((fn_006bf5f0_table *)state[0x37c / 4], entry);
}

int fn_006bf700(fn_006bf5f0_table *table, void *key);

// FUNCTION: STARFLEETOP 0x006c57a0
int fn_006c57a0(const void *key, int buckets)
{
	return fn_006c5500((const char *)key);
}

// FUNCTION: STARFLEETOP 0x006c57b0
int fn_006c57b0(const void *a, const void *b)
{
	return stricmp((const char *)a, (const char *)b);
}

// FUNCTION: STARFLEETOP 0x006c57e0
void fn_006c57e0(int chat, const char *channel)
{
	char key[348];
	strcpy(key, channel);
	int *state = (int *)chat;
	int i = fn_006c1780((fn_006c1510_pool *)state[0x380 / 4], key, fn_006c5600, 0, 0);
	if (i != -1)
		fn_006c16e0((fn_006c1510_pool *)state[0x380 / 4], i);
	else
		fn_006bf700((fn_006bf5f0_table *)state[0x37c / 4], key);
}

int *fn_006c5890(int chat, const char *channel);

// FUNCTION: STARFLEETOP 0x006c5870
int *fn_006c5870(int chat, const char *channel)
{
	int *entry = fn_006c5890(chat, channel);
	if (!entry)
		return NULL;
	return entry + 0x80 / 4;
}

void *fn_006bf750(fn_006bf5f0_table *table, void *key);

// FUNCTION: STARFLEETOP 0x006c5890
int *fn_006c5890(int chat, const char *channel)
{
	char key[348];
	strcpy(key, channel);
	return (int *)fn_006bf750((fn_006bf5f0_table *)((int *)chat)[0x37c / 4], key);
}

// FUNCTION: STARFLEETOP 0x006c58f0
int fn_006c58f0(int chat, const char *channel)
{
	return fn_006c5890(chat, channel) != NULL;
}

// FUNCTION: STARFLEETOP 0x006c5910
int fn_006c5910(int chat, const char *channel, int *mode)
{
	int *entry = fn_006c5890(chat, channel);
	if (!entry)
		return 0;
	if (!entry[0xd0 / 4])
		return 0;
	memcpy(mode, entry + 0xb4 / 4, 28);
	return 1;
}

// FUNCTION: STARFLEETOP 0x006c5950
void fn_006c5950(int chat, const char *channel, const int *mode)
{
	int *entry = fn_006c5890(chat, channel);
	if (entry) {
		entry[0xd0 / 4] = 1;
		memcpy(entry + 0xb4 / 4, mode, 28);
	}
}

// FUNCTION: STARFLEETOP 0x006c5990
void fn_006c5990(int chat, const char *channel, const char *topic)
{
	int *entry = fn_006c5890(chat, channel);
	if (!entry)
		return;
	free((void *)entry[0xd4 / 4]);
	if (!topic)
		topic = "";
	int length = strlen(topic) + 1;
	entry[0xd4 / 4] = (int)malloc(length);
	if (entry[0xd4 / 4])
		memcpy((void *)entry[0xd4 / 4], topic, length);
}

// FUNCTION: STARFLEETOP 0x006c5a10
void fn_006c5a10(int chat, const char *channel)
{
	int *entry = fn_006c5890(chat, channel);
	if (entry)
		entry[0xd8 / 4] = 1;
}

// FUNCTION: STARFLEETOP 0x006c5a40
int fn_006c5a40(int chat, const char *channel)
{
	int *entry = fn_006c5890(chat, channel);
	if (!entry)
		return 0;
	return entry[0xd8 / 4];
}

// FUNCTION: STARFLEETOP 0x006c5a60
void fn_006c5a60(int chat, const char *channel, const char *password)
{
	int *entry = fn_006c5890(chat, channel);
	if (entry) {
		strncpy((char *)entry + 0xdc, password, 128);
		((char *)entry)[0x15b] = 0;
	}
}

// HYPOTHESIS: a member of a channel's table; the layout is taken from the stores below.
struct fn_006c5aa0_member
{
	char m_00[128];
	char m_80[24];
	char m_98[24];
	int m_b0;
	int m_b4;
};

// FUNCTION: STARFLEETOP 0x006c5aa0
void fn_006c5aa0(int chat, const char *nick, const char *channel, int mode, const char *user, const char *host)
{
	int *entry = fn_006c5890(chat, channel);
	if (!entry)
		return;
	fn_006c5aa0_member member;
	memset(&member, 0, sizeof(member));
	strncpy(member.m_00, nick, 128);
	member.m_00[127] = 0;
	if (user && host) {
		strncpy(member.m_80, user, 24);
		member.m_80[23] = 0;
		strncpy(member.m_98, host, 24);
		member.m_98[23] = 0;
		member.m_b0 = 1;
	}
	else
		member.m_b0 = 0;
	member.m_b4 = mode;
	fn_006bf6a0((fn_006bf5f0_table *)entry[0xb0 / 4], &member);
}

// FUNCTION: STARFLEETOP 0x006c5b80
void fn_006c5b80(int chat, const char *nick, const char *channel)
{
	int *entry = fn_006c5890(chat, channel);
	if (!entry)
		return;
	char key[184];
	strcpy(key, nick);
	fn_006bf700((fn_006bf5f0_table *)entry[0xb0 / 4], key);
}

void fn_006bf7a0(fn_006bf5f0_table *table, void (*func)(void *, void *), void *arg);
void fn_006c5c70(void *entry, void *data);

// FUNCTION: STARFLEETOP 0x006c5bf0
void fn_006c5bf0(int chat, const char *nick, void (*callback)(int, const char *, const char *, void *), void *param)
{
	char key[184];
	int args[4];
	strcpy(key, nick);
	args[0] = chat;
	args[1] = (int)key;
	args[2] = (int)callback;
	args[3] = (int)param;
	fn_006bf7a0((fn_006bf5f0_table *)((int *)chat)[0x37c / 4], fn_006c5c70, args);
}

// FUNCTION: STARFLEETOP 0x006c5c70
void fn_006c5c70(void *entry, void *data)
{
	int *args = (int *)data;
	if (fn_006bf750((fn_006bf5f0_table *)((int *)entry)[0xb0 / 4], (void *)args[1]))
		((void (*)(int, const char *, const char *, void *))args[2])(
			args[0], (const char *)args[1], (const char *)entry, (void *)args[3]);
}

void fn_006c5cf0(void *entry, void *data);

// FUNCTION: STARFLEETOP 0x006c5cb0
void fn_006c5cb0(int chat, void *callback, void *param)
{
	int args[3];
	args[0] = chat;
	args[1] = (int)callback;
	args[2] = (int)param;
	fn_006bf7a0((fn_006bf5f0_table *)((int *)chat)[0x37c / 4], fn_006c5cf0, args);
}

int fn_006c3f80(int chat, int type, void *callback, void *args, void *param, int id, const char *channel, int size);

// HYPOTHESIS: the arguments of callback type 8; the layout is taken from the stores below.
struct fn_006c5cf0_args
{
	const char *m_channel;
	const char *m_oldNick;
	const char *m_newNick;
};

// FUNCTION: STARFLEETOP 0x006c5cf0
void fn_006c5cf0(void *entry, void *data)
{
	int *channel = (int *)entry;
	int *change = (int *)data;
	fn_006c5aa0_member *found =
		(fn_006c5aa0_member *)fn_006bf750((fn_006bf5f0_table *)channel[0xb0 / 4], (void *)change[1]);
	if (!found)
		return;
	fn_006c5aa0_member member = *found;
	fn_006bf700((fn_006bf5f0_table *)channel[0xb0 / 4], found);
	strcpy(member.m_00, (const char *)change[2]);
	fn_006bf6a0((fn_006bf5f0_table *)channel[0xb0 / 4], &member);
	if (fn_006c5a40(change[0], (const char *)channel) && channel[0x90 / 4]) {
		fn_006c5cf0_args args;
		args.m_channel = (const char *)channel;
		args.m_oldNick = (const char *)change[1];
		args.m_newNick = (const char *)change[2];
		fn_006c3f80(change[0], 8, (void *)channel[0x90 / 4], &args, (void *)channel[0xac / 4], 0,
			(const char *)channel, sizeof(args));
	}
}

// HYPOTHESIS: the arguments of callback type 11; the layout is taken from the stores below.
struct fn_006c5dd0_args
{
	const char *m_channel;
	const char *m_nick;
	int m_mode;
};

// FUNCTION: STARFLEETOP 0x006c5dd0
void fn_006c5dd0(int chat, const char *nick, const char *channel, int mode, int enable)
{
	fn_006c5dd0_args args;
	char key[348];
	strcpy(key, channel);
	int *entry = (int *)fn_006bf750((fn_006bf5f0_table *)((int *)chat)[0x37c / 4], key);
	if (!entry)
		return;
	char memberKey[184];
	strcpy(memberKey, nick);
	fn_006c5aa0_member *member = (fn_006c5aa0_member *)fn_006bf750((fn_006bf5f0_table *)entry[0xb0 / 4], memberKey);
	if (!member)
		return;
	if (enable)
		member->m_b4 |= mode;
	else
		member->m_b4 &= ~mode;
	if (entry[0x9c / 4]) {
		args.m_channel = channel;
		args.m_nick = nick;
		args.m_mode = member->m_b4;
		fn_006c3f80(chat, 11, (void *)entry[0x9c / 4], &args, (void *)entry[0xac / 4], 0, channel, sizeof(args));
	}
}

void fn_006c5f90(void *entry, void *data);

// FUNCTION: STARFLEETOP 0x006c5f10
void fn_006c5f10(int chat, const char *nick, const char *user, const char *host)
{
	char key[184];
	int args[3];
	strcpy(key, nick);
	args[0] = (int)key;
	args[1] = (int)user;
	args[2] = (int)host;
	fn_006bf7a0((fn_006bf5f0_table *)((int *)chat)[0x37c / 4], fn_006c5f90, args);
}

void *fn_006bf750(fn_006bf5f0_table *table, void *key);

// FUNCTION: STARFLEETOP 0x006c5f90
void fn_006c5f90(void *entry, void *data)
{
	const char **args = (const char **)data;
	fn_006c5aa0_member *member =
		(fn_006c5aa0_member *)fn_006bf750((fn_006bf5f0_table *)((int *)entry)[0xb0 / 4], (void *)args[0]);
	if (member) {
		strncpy(member->m_80, args[1], 24);
		member->m_80[23] = 0;
		strncpy(member->m_98, args[2], 24);
		member->m_98[23] = 0;
		member->m_b0 = 1;
	}
}
