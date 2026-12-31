// Unit:      unsorted/fn_006C2000.cpp
// Functions: 0x006c20e0 to 0x006c2fe0, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <string.h>

extern char g_00c7cbc0[8];

// FUNCTION: STARFLEETOP 0x006c20e0
void fn_006c20e0(char *buffer, int length)
{
	char *key = g_00c7cbc0;
	for (int i = 0; i < length; i++) {
		buffer[i] ^= *key++;
		if (!*key)
			key = g_00c7cbc0;
	}
}

#include <winsock.h>

// FUNCTION: STARFLEETOP 0x006c2120
int fn_006c2120(char *host, unsigned short port, struct sockaddr_in *saddr, struct hostent **hp)
{
	struct hostent *entry;
	memset(saddr, 0, sizeof(*saddr));
	saddr->sin_family = AF_INET;
	saddr->sin_port = htons(port);
	if (!host)
		saddr->sin_addr.s_addr = INADDR_ANY;
	else
		saddr->sin_addr.s_addr = inet_addr(host);
	if (saddr->sin_addr.s_addr == INADDR_NONE && strcmp(host, "255.255.255.255")) {
		entry = gethostbyname(host);
		if (!entry)
			return 0;
		saddr->sin_addr = *(in_addr *)entry->h_addr;
	}
	else
		entry = (hostent *)saddr;
	if (hp)
		*hp = entry;
	return 1;
}

// HYPOTHESIS: unlinks a node (+4 next, +8 previous) from a list whose head word sits at +4;
// a null node means the head. Returns the node.
// FUNCTION: STARFLEETOP 0x006c21d0
int *fn_006c21d0(int *node, int *list)
{
	if (node == 0 && (node = (int *)list[1]) == 0)
		return 0;
	((int *)node[2])[1] = node[1];
	if (node[1] != 0)
		((int *)node[1])[2] = node[2];
	return node;
}

#include <stdlib.h>
#include <stdio.h>
#include <time.h>
void fn_006c14c0(unsigned char *input, unsigned int inputLen, char *output);

// MATCH-ONLY: the casts hide the "..." of sprintf. Before a variadic call the compiler pops the
// pending arguments, and the original does not: as in C with no prototype in scope.
typedef int (*fn_006c2200_number)(char *, const char *, unsigned int);
typedef int (*fn_006c2200_text)(char *, const char *, const char *, unsigned int, const char *);

// HYPOTHESIS: the answer is a digest of the key (32 characters), a random number (8) and a
// digest of the key, the number and the challenge.
// FUNCTION: STARFLEETOP 0x006c2200
extern "C" void fn_006c2200(const char *key, const char *challenge, char *answer)
{
	char text[512];
	char number[9];
	if (strlen(key) * 2 + strlen(challenge) + 8 >= sizeof(text)) {
		memcpy(answer, "CD Key or challenge too long", 29);
		return;
	}
	srand(time(NULL) ^ 0x33333333);
	unsigned int value = rand() << 16 | rand();
	((fn_006c2200_number)sprintf)(number, "%.8x", value);
	((fn_006c2200_text)sprintf)(text, "%s%d%s", key, value % 0xffff, challenge);
	fn_006c14c0((unsigned char *)key, strlen(key), answer);
	strcpy(answer + 32, number);
	fn_006c14c0((unsigned char *)text, strlen(text), answer + 40);
}

int fn_006c30f0(int *object, const char *format, ...);

// MATCH-ONLY: the cast hides the "..." of fn_006c30f0, as for fn_006c2200_number.
typedef int (*fn_006c2320_format)(int *, const char *, const char *, const char *, const char *, const char *);

// HYPOTHESIS: signs on with the nickname at +0x160, or a stand-in when it is not valid.
// FUNCTION: STARFLEETOP 0x006c2320
void fn_006c2320(int chat)
{
	int *state = (int *)chat;
	int invalid = 0;
	char *nick = (char *)state + 0x160;
	if (strchr("0123456789", nick[0]))
		invalid = 1;
	for (char *c = (char *)state + 0x160; *c; c++) {
		if (!strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789[]\\`_^{|}-", *c))
			invalid = 1;
	}
	if (invalid)
		nick = "1";
	fn_006c30f0(state + 6, "NICK %s", nick);
	((fn_006c2320_format)fn_006c30f0)(state + 6, "USER %s %s %s :%s", (char *)state + 0x260, "127.0.0.1",
		(char *)state + 0x2e4, (char *)state + 0x1e0);
}

void fn_006bf560();
void fn_006bf580();
void fn_006bf550(int delay);
int fn_006c5480(int chat);
int fn_006c3a00(int chat);
void fn_006c5570(int chat);
void fn_006c3a40(int chat);
int fn_006c2ac0(int *object);
int fn_006c2b70(int *object, const char *server, long port);
void fn_006c2c50(int *object);
int fn_006c25e0(int chat, int id);
extern "C" void fn_006c27d0(long chat);
struct fn_005ca0ea_callbacks;

// HYPOTHESIS: fn_005ca0ea_callbacks is copied as five words, as supplied by fn_005ca0ea.
// FUNCTION: STARFLEETOP 0x006c23c0
long fn_006c23c0(const char *server, long port, const char *nick, const char *user, const char *real,
	fn_005ca0ea_callbacks *callbacks, void (*nickError)(int, int, const char *, void *),
	void (*extra)(), void (*connected)(), void *param, int blocking)
{
	fn_006bf560();
	int *state = (int *)malloc(0x398);
	if (!state)
		return 0;
	memset(state, 0, 0x398);
	strcpy((char *)state + 0x160, nick);
	if (user)
		strcpy((char *)state + 0x260, user);
	strcpy((char *)state + 0x1e0, real);
	strcpy((char *)state + 0x2e4, server);
	state[0x364 / 4] = port;
	memcpy(state + 0x368 / 4, callbacks, 20);
	state[0x38c / 4] = 1;
	state[1] = 1;
	state[0x394 / 4] = 0;
	if (!fn_006c5480((int)state)) {
		free(state);
		fn_006bf580();
		return 0;
	}
	if (!fn_006c3a00((int)state)) {
		fn_006c5570((int)state);
		free(state);
		fn_006bf580();
		return 0;
	}
	if (!fn_006c2ac0(state + 6)) {
		fn_006c3a40((int)state);
		fn_006c5570((int)state);
		free(state);
		fn_006bf580();
		return 0;
	}
	if (!fn_006c2b70(state + 6, server, port)) {
		fn_006c2c50(state + 6);
		fn_006c3a40((int)state);
		fn_006c5570((int)state);
		free(state);
		fn_006bf580();
		return 0;
	}
	state[2] = (int)nickError;
	state[3] = (int)extra;
	state[4] = (int)connected;
	state[5] = (int)param;
	if (extra)
		fn_006c30f0(state + 6, "USRIP");
	else
		fn_006c2320((int)state);
	if (blocking) {
		do {
			fn_006c25e0((int)state, 0);
			fn_006bf550(10);
		} while (state[1]);
		if (!state[0]) {
			fn_006c27d0((long)state);
			state = 0;
		}
	}
	return (long)state;
}

void fn_006c2d30(int *object);
int *fn_006c32c0(int *object);
int fn_006c26b0(int chat, int *message);
int fn_006c3f80(int chat, int type, void *callback, void *args, void *param, int id, const char *channel, int size);
void fn_006c6000(int chat);
int fn_006c5330(int chat, int id);

// FUNCTION: STARFLEETOP 0x006c25e0
int fn_006c25e0(int chat, int id)
{
	int *state = (int *)chat;
	if (state[7] == 1) {
		fn_006c2d30(state + 6);
		if (state[7] == 2) {
			state[0] = 0;
			state[1] = 0;
			if (state[0x36c / 4]) {
				const char *reason = "Disconnected";
				fn_006c3f80(chat, 1, (void *)state[0x36c / 4], &reason, (void *)state[0x378 / 4], 0, 0, 4);
			}
		}
		else {
			int *message;
			while ((message = fn_006c32c0(state + 6)) != 0) {
				if (state[0x368 / 4]) {
					char *text = (char *)message[0];
					fn_006c3f80(chat, 0, (void *)state[0x368 / 4], &text, (void *)state[0x378 / 4], 0, 0, 4);
				}
				fn_006c26b0(chat, message);
			}
		}
	}
	fn_006c6000(chat);
	return fn_006c5330(chat, id);
}

extern int g_00888368;
extern int g_008881f8[];

// HYPOTHESIS: command names alternate with handler pointers in this table.
// FUNCTION: STARFLEETOP 0x006c26b0
int fn_006c26b0(int chat, int *message)
{
	for (int i = 0; i < g_00888368; i++) {
		if (!stricmp((char *)message[5], (char *)g_008881f8[2 * i])) {
			typedef void (*Handler)(int, int *);
			Handler handler = (Handler)g_008881f8[2 * i + 1];
			if (handler)
				handler(chat, message);
			return 1;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006c2710
extern "C" long fn_006c2710(const char *server, long port, const char *nick, const char *user,
	const char *real, fn_005ca0ea_callbacks *callbacks, void (*nickError)(int, int, const char *, void *),
	void (*connected)(), void *param, int blocking)
{
	return fn_006c23c0(server, port, nick, user, real, callbacks, nickError, 0, connected, param, blocking);
}

// FUNCTION: STARFLEETOP 0x006c2750
extern "C" void fn_006c2750(int chat, const char *nick)
{
	int *state = (int *)chat;
	if (state[0])
		return;
	if (!nick || !*nick || strlen(nick) >= 128) {
		if (state[4])
			((void (*)(int, int, void *))state[4])(chat, 0, (void *)state[5]);
		return;
	}
	fn_006c30f0(state + 6, "NICK :%s", nick);
	strcpy((char *)state + 0x160, nick);
}

void fn_006c6940(int chat);
int fn_006c3040(int *object, const char *text);

// FUNCTION: STARFLEETOP 0x006c27d0
extern "C" void fn_006c27d0(long chat)
{
	int *state = (int *)chat;
	fn_006c6940(chat);
	if (state[0x36c / 4])
		((void (*)(int, const char *, void *))state[0x36c / 4])(chat, "", (void *)state[0x378 / 4]);
	if (state[0]) {
		fn_006c3040(state + 6, "QUIT :Later!");
		fn_006c2d30(state + 6);
	}
	fn_006c5570(chat);
	fn_006c3a40(chat);
	fn_006c2c50(state + 6);
	free(state);
	fn_006bf580();
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
int fn_006c25e0(int, int);

// FUNCTION: STARFLEETOP 0x006c2840
int fn_006c2840(int a1)
{
	return fn_006c25e0(a1, 0);
}

int fn_006c6910(int chat, int id);
int fn_006c5410(int chat, int id);

// FUNCTION: STARFLEETOP 0x006c2850
int fn_006c2850(int chat, int id)
{
	if (fn_006c6910(chat, id) || fn_006c5410(chat, id))
		return 1;
	return 0;
}

int fn_006c6a40(int chat, const char *channel, void (*callback)(void *, int, const char *, void *),
	void *param, void *events, const char *password);
void fn_006c55a0(int chat, const char *channel);

// HYPOTHESIS: the third argument supplies JOIN's optional second string.
// FUNCTION: STARFLEETOP 0x006c2890
extern "C" void fn_006c2890(int chat, const char *channel, int key, void *events,
	void (*callback)(void *, int, const char *, void *), void *param, int blocking)
{
	int *state = (int *)chat;
	if (!state[0])
		return;
	const char *password = (const char *)key;
	if (!password)
		password = "";
	fn_006c30f0(state + 6, "JOIN %s %s", channel, password);
	int id = fn_006c6a40(chat, channel, callback, param, events, password);
	fn_006c55a0(chat, channel);
	if (blocking) {
		do {
			fn_006c25e0(chat, id);
			fn_006bf550(10);
		} while (fn_006c2850(chat, id));
	}
}

void fn_006c57e0(int chat, const char *channel);

// FUNCTION: STARFLEETOP 0x006c2910
extern "C" void fn_006c2910(long chat, const char *channel, const char *reason)
{
	int *state = (int *)chat;
	if (!state[0])
		return;
	if (!reason)
		reason = "";
	fn_006c30f0(state + 6, "PART %s :%s", channel, reason);
	fn_006c57e0(chat, channel);
}

int *fn_006c5870(int chat, const char *channel);

// FUNCTION: STARFLEETOP 0x006c2950
extern "C" void fn_006c2950(long chat, const char *channel, const char *message, int type)
{
	int *state = (int *)chat;
	if (!state[0] || !message || !*message)
		return;
	if (type == 0)
		fn_006c30f0(state + 6, "PRIVMSG %s :%s", channel, message);
	else if (type == 1)
		fn_006c30f0(state + 6, "PRIVMSG %s :\001ACTION %s\001", channel, message);
	else if (type == 2)
		fn_006c30f0(state + 6, "NOTICE %s :%s", channel, message);
	else if (type == 3)
		fn_006c30f0(state + 6, "UTM %s :%s", channel, message);
	else
		return;
	int *events = fn_006c5870(chat, channel);
	if (events) {
		int args[4];
		args[0] = (int)channel;
		args[1] = (int)((char *)state + 0x160);
		args[2] = (int)message;
		args[3] = type;
		fn_006c3f80(chat, 4, (void *)events[0], args, (void *)events[11], 0, channel, 16);
	}
}

// FUNCTION: STARFLEETOP 0x006c2a20
void fn_006c2a20(int chat, const char *channel, const char *message, int type)
{
	int *state = (int *)chat;
	if (!state[0] || !message || !*message)
		return;
	if (type == 0)
		fn_006c30f0(state + 6, "PRIVMSG %s :%s", channel, message);
	else if (type == 1)
		fn_006c30f0(state + 6, "PRIVMSG %s :\001ACTION %s\001", channel, message);
	else if (type == 2)
		fn_006c30f0(state + 6, "NOTICE %s :%s", channel, message);
	else if (type == 3)
		fn_006c30f0(state + 6, "UTM %s :%s", channel, message);
}

int fn_006c2b20(int *buffer);
void fn_006c2b60(char **block);

// FUNCTION: STARFLEETOP 0x006c2ac0
int fn_006c2ac0(int *object)
{
	memset(object, 0, 0x148);
	object[0] = -1;
	if (!fn_006c2b20(object + 0x108 / 4))
		return 0;
	if (!fn_006c2b20(object + 0x114 / 4)) {
		fn_006c2b60((char **)(object + 0x108 / 4));
		return 0;
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x006c2b20
int fn_006c2b20(int *buffer)
{
	buffer[1] = 0;
	buffer[2] = 8192;
	buffer[0] = (int)malloc(buffer[2] + 1);
	if (!buffer[0])
		return 0;
	*(char *)buffer[0] = 0;
	return 1;
}

// HYPOTHESIS: frees the block the first member points to.
// FUNCTION: STARFLEETOP 0x006c2b60
void fn_006c2b60(char **block)
{
	delete *block;
}

// FUNCTION: STARFLEETOP 0x006c2b70
int fn_006c2b70(int *object, const char *server, long port)
{
	sockaddr_in address;
	strncpy((char *)object + 8, server, 255);
	unsigned long ip = inet_addr(server);
	if (ip == INADDR_NONE) {
		hostent *host = gethostbyname(server);
		if (!host)
			return 0;
		ip = *(unsigned long *)host->h_addr;
	}
	memset(&address, 0, sizeof(address));
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = ip;
	address.sin_port = htons((u_short)port);
	object[0] = socket(AF_INET, SOCK_STREAM, 0);
	if (object[0] == -1)
		return 0;
	int keepAlive = 1;
	setsockopt(object[0], SOL_SOCKET, SO_KEEPALIVE, (const char *)&keepAlive, sizeof(keepAlive));
	if (connect(object[0], (sockaddr *)&address, sizeof(address)) == SOCKET_ERROR) {
		closesocket(object[0]);
		return 0;
	}
	object[1] = 1;
	return 1;
}

// FUNCTION: STARFLEETOP 0x006c2c50
void fn_006c2c50(int *object)
{
	if (object[0] != -1) {
		shutdown(object[0], 2);
		closesocket(object[0]);
	}
	object[1] = 2;
	fn_006c2b60((char **)(object + 0x108 / 4));
	fn_006c2b60((char **)(object + 0x114 / 4));
	free((void *)object[0x120 / 4]);
	free((void *)object[0x124 / 4]);
	free((void *)object[0x128 / 4]);
	free((void *)object[0x12c / 4]);
	free((void *)object[0x130 / 4]);
	free((void *)object[0x134 / 4]);
	free((void *)object[0x138 / 4]);
	free((void *)object[0x13c / 4]);
	for (int i = 0; i < object[0x144 / 4]; i++)
		free(((void **)object[0x140 / 4])[i]);
	free((void *)object[0x140 / 4]);
}

void fn_006c2d50(int *object);
void fn_006c2f60(int *object);

// HYPOTHESIS: the second word is a state; 2 means there is nothing left to do.
// FUNCTION: STARFLEETOP 0x006c2d30
void fn_006c2d30(int *object)
{
	if (object[1] != 2)
	{
		fn_006c2d50(object);
		fn_006c2f60(object);
	}
}

void fn_006c2e00(SOCKET socket, int *readable, int *writable, int *error);
void fn_006c2dd0(int *buffer, int count);
int fn_006c2fe0(int *buffer, int length);

// FUNCTION: STARFLEETOP 0x006c2d50
void fn_006c2d50(int *object)
{
	while (object[0x118 / 4] > 0) {
		int writable;
		fn_006c2e00(object[0], NULL, &writable, NULL);
		if (!writable)
			return;
		int length = object[0x118 / 4];
		if (length >= 1024)
			length = 1024;
		int count = send(object[0], (char *)object[0x114 / 4], length, 0);
		if (!count || count == SOCKET_ERROR)
			return;
		fn_006c2dd0(object + 0x114 / 4, count);
	}
}

// HYPOTHESIS: the two words are a character buffer and its length; removes count characters
// from the front.
// FUNCTION: STARFLEETOP 0x006c2dd0
void fn_006c2dd0(int *buffer, int count)
{
	buffer[1] -= count;
	memmove((char *)buffer[0], (char *)buffer[0] + count, buffer[1]);
	((char *)buffer[0])[buffer[1]] = 0;
}

// FUNCTION: STARFLEETOP 0x006c2e00
void fn_006c2e00(SOCKET socket, int *readable, int *writable, int *error)
{
	fd_set readSet, writeSet, errorSet;
	fd_set *r, *w, *e;
	if (readable) {
		readSet.fd_array[0] = socket;
		readSet.fd_count = 1;
		r = &readSet;
	}
	else
		r = NULL;
	if (writable) {
		writeSet.fd_array[0] = socket;
		writeSet.fd_count = 1;
		w = &writeSet;
	}
	else
		w = NULL;
	if (error) {
		errorSet.fd_array[0] = socket;
		errorSet.fd_count = 1;
		e = &errorSet;
	}
	else
		e = NULL;
	timeval timeout;
	timeout.tv_sec = 0;
	timeout.tv_usec = 0;
	int count = select(FD_SETSIZE, r, w, e, &timeout);
	if (count == SOCKET_ERROR)
		return;
	if (readable) {
		if (count > 0 && FD_ISSET(socket, r))
			*readable = 1;
		else
			*readable = 0;
	}
	if (writable) {
		if (count > 0 && FD_ISSET(socket, w))
			*writable = 1;
		else
			*writable = 0;
	}
	if (error) {
		if (count > 0 && FD_ISSET(socket, e))
			*error = 1;
		else
			*error = 0;
	}
}

// HYPOTHESIS: reads what the socket has into the buffer at +0x108; a failed read ends the
// connection.
// MATCH-ONLY: the loop is left by an else with a break; with an early return the compiler
// repeats the poll at the bottom of the loop.
// FUNCTION: STARFLEETOP 0x006c2f60
void fn_006c2f60(int *object)
{
	while (1) {
		int readable;
		fn_006c2e00(object[0], &readable, NULL, NULL);
		if (readable && fn_006c2fe0(object + 0x108 / 4, 4096)) {
			int count = recv(object[0], (char *)object[0x108 / 4] + object[0x10c / 4], 4096, 0);
			if (count > 0) {
				object[0x10c / 4] += count;
				((char *)object[0x108 / 4])[object[0x10c / 4]] = 0;
			}
			else {
				WSAGetLastError();
				object[1] = 2;
				break;
			}
		}
		else
			break;
	}
}

// FUNCTION: STARFLEETOP 0x006c2fe0
int fn_006c2fe0(int *buffer, int length)
{
	int size = buffer[1] + length;
	if (size > buffer[2]) {
		size += 8192;
		size -= size % 8192;
		char *data = (char *)realloc((void *)buffer[0], size + 1);
		if (!data)
			return 0;
		buffer[0] = (int)data;
		buffer[2] = size;
	}
	return 1;
}
