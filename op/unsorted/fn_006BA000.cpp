// Unit:      unsorted/fn_006BA000.cpp
// Functions: 0x006ba060 to 0x006baf20, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdlib.h>
#include <string.h>

struct fn_006bf5f0_table;
void fn_006bf660(fn_006bf5f0_table *table);
void fn_006bb790(void **connection, int flag);
int fn_006bdc30(void **connection);

// MATCH-ONLY: this diagnostic shares the folded return at 0x006c9980.
void LogThreadEvent(char *, long);
typedef void (*fn_006ba060_Message)(void **, const char *, ...);

// FUNCTION: STARFLEETOP 0x006ba060
void fn_006ba060(void **connection)
{
	int *state = (int *)*connection;
	fn_006bb790(connection, 1);
	if (state[0x100 / 4] && fn_006bdc30(connection))
		((fn_006ba060_Message)LogThreadEvent)(connection, "Error saving profiles to disk.");
	free((void *)state[0x444 / 4]);
	state[0x444 / 4] = 0;
	fn_006bf660((fn_006bf5f0_table *)state[0x40c / 4]);
	free(state);
	*connection = 0;
}

struct fn_006bf930_request;
void fn_006bfa60(void **connection, fn_006bf930_request *request);
// HYPOTHESIS: the callback passed at 0x006ba1f5 clears four fields of its second argument.
int fn_006ba0d0(void **connection, int *profile, void *param);
int fn_006bdfb0(void **connection, int (*callback)(void **, int *, void *), void *param);

// FUNCTION: STARFLEETOP 0x006ba0d0
int fn_006ba0d0(void **connection, int *profile, void *param)
{
	profile[2] = 0;
	profile[4] = 0;
	profile[5] = 0;
	profile[6] = 0;
	return 1;
}

// FUNCTION: STARFLEETOP 0x006ba0f0
int fn_006ba0f0(void **connection)
{
	int *state = (int *)*connection;
	((char *)state)[0x10c] = 0;
	((char *)state)[0x12b] = 0;
	state[0x1b8 / 4] = -1;
	state[0x1bc / 4] = 0;
	state[0x1c4 / 4] = state[0x1cc / 4] = state[0x1c8 / 4] = 0;
	free((void *)state[0x1c0 / 4]);
	state[0x1c0 / 4] = 0;
	state[0x1d4 / 4] = 0;
	free((void *)state[0x1d0 / 4]);
	state[0x1d0 / 4] = 0;
	state[0x1dc / 4] = state[0x1e4 / 4] = state[0x1e0 / 4] = 0;
	free((void *)state[0x1d8 / 4]);
	state[0x1d8 / 4] = 0;
	state[0x428 / 4] = state[0x430 / 4] = state[0x42c / 4] = 0;
	free((void *)state[0x424 / 4]);
	state[0x424 / 4] = 0;
	state[0x438 / 4] = state[0x440 / 4] = state[0x43c / 4] = 0;
	free((void *)state[0x434 / 4]);
	state[0x434 / 4] = 0;
	state[0x1e8 / 4] = -1;
	state[0x1f0 / 4] = 2;
	while (state[0x408 / 4])
		fn_006bfa60(connection, (fn_006bf930_request *)state[0x408 / 4]);
	state[0x408 / 4] = 0;
	state[0x414 / 4] = 0;
	fn_006bdfb0(connection, fn_006ba0d0, 0);
	state[0x184 / 4] = 0;
	state[0x188 / 4] = 0;
	state[0x180 / 4] = 0;
	state[0x1f4 / 4] = 0;
	state[0x400 / 4] = 0;
	state[0x418 / 4] = 0;
	state[0x18c / 4] = 0;
	state[0x1f8 / 4] = -1;
	((char *)state)[0x1fc] = 0;
	((char *)state)[0x2fc] = 0;
	return 0;
}

int fn_006be760(void **connection, void *buffer);
int fn_006bebe0(void **connection, unsigned int socket, void *buffer, int *closed, int flag, const char *tag);
int fn_006beac0(void **connection, unsigned int socket, void *buffer, int *count, int *closed, const char *tag);
int fn_006bfac0(void **connection, fn_006bf930_request **out, int id);
int fn_006bfb40(void **connection, fn_006bf930_request *request, const char *message);
int fn_006ba780(void **connection, const char *message, int report);
void fn_006bf550(int milliseconds);
int fn_006bfb10(void **connection);
void fn_006baa90(void **connection, int code, const char *message);
int fn_006bfbb0(void **connection, int result, int fatal);
void fn_006baac0(void **connection, const char *message);
int fn_006bee50(void **connection, char *message);

// HYPOTHESIS: the input at +0x1c0 is split into commands at the final marker.
// FUNCTION: STARFLEETOP 0x006ba260
int fn_006ba260(void **connection)
{
	int *state = (int *)*connection;
	int closed = 0;
	int count;
	int result;
	for (;;) {
		fn_006be760(connection, state + 0x1d8 / 4);
		result = fn_006bebe0(connection, state[0x1b8 / 4], state + 0x1d8 / 4, &closed, 1, "CM");
		if (result)
			return result;
		result = fn_006beac0(connection, state[0x1b8 / 4], state + 0x1c0 / 4, &count, &closed, "CM");
		if (result) {
			if (result == 3) {
				fn_006baa90(connection, 5, "There was an error reading from the server.");
				fn_006bfbb0(connection, 3, 1);
				return 3;
			}
			return result;
		}
		char *end;
		while ((end = strstr((char *)state[0x1c0 / 4], "\\final\\")) != 0) {
			*end = 0;
			((fn_006ba060_Message)LogThreadEvent)(connection, "CMD: %s\n", (char *)state[0x1c0 / 4]);
			count = end - (char *)state[0x1c0 / 4];
			if (count > state[0x1d4 / 4]) {
				state[0x1d4 / 4] += count < 4096 ? 4096 : count;
				char *temp = (char *)realloc((void *)state[0x1d0 / 4], state[0x1d4 / 4] + 1);
				if (!temp) {
					fn_006baac0(connection, "Out of memory.");
					return 1;
				}
				state[0x1d0 / 4] = (int)temp;
			}
			memcpy((void *)state[0x1d0 / 4], (void *)state[0x1c0 / 4], count + 1);
			end += 7;
			state[0x1c8 / 4] -= end - (char *)state[0x1c0 / 4];
			memmove((void *)state[0x1c0 / 4], end, state[0x1c8 / 4] + 1);
			char *field = strstr((char *)state[0x1d0 / 4], "\\id\\");
			if (field) {
				int id = atoi(field + 4);
				fn_006bf930_request *request;
				if (!fn_006bfac0(connection, &request, id))
					((fn_006ba060_Message)LogThreadEvent)(connection, "No matching operation found for id %d\n", id);
				else {
					result = fn_006bfb40(connection, request, (char *)state[0x1d0 / 4]);
					if (result)
						return result;
				}
			}
			else if (fn_006ba780(connection, (char *)state[0x1d0 / 4], 1))
				return 4;
			else if (!strncmp((char *)state[0x1d0 / 4], "\\bm\\", 4)) {
				result = fn_006bee50(connection, (char *)state[0x1d0 / 4]);
				if (result)
					return result;
			}
			else if (strncmp((char *)state[0x1d0 / 4], "\\ka\\", 10))
				((fn_006ba060_Message)LogThreadEvent)(connection, "Received an unrecognized, unsolicited message.\n");
		}
		if (closed) {
			state[0x1bc / 4] = 4;
			break;
		}
		if (!fn_006bfb10(connection))
			break;
		fn_006bf550(10);
	}
	return 0;
}

int fn_006bb690(void **connection);
int fn_006c0640(void **connection);
int fn_006bd030(void **connection);
int fn_006bf820(void **connection, fn_006bf930_request *request);
int fn_006bfcb0(void **connection, int id);
int fn_006b9d00(void *object, const char *, const char *, const char *, int, int, void (*callback)(), void *context);

// HYPOTHESIS: pending operations have a result at +0x1c and link at +0x20.
// FUNCTION: STARFLEETOP 0x006ba580
int fn_006ba580(void **connection, int id)
{
	int *state = (int *)*connection;
	fn_006bf930_request *request;
	int result = 0;
	if (state[0x1bc / 4] == 1) {
		do {
			result = fn_006bb690(connection);
			if (!result && id && state[0x1bc / 4] == 1)
				fn_006bf550(10);
			else
				break;
		} while (1);
		if (result && fn_006bfac0(connection, &request, 1))
			((int *)request)[7] = 4;
	}
	if (state[0x1bc / 4] == 3 || state[0x1bc / 4] == 2) {
		if (!result)
			result = fn_006ba260(connection);
		if (!result)
			result = fn_006c0640(connection);
	}
	if (!result)
		result = fn_006bd030(connection);

	request = (fn_006bf930_request *)state[0x408 / 4];
	while (request) {
		if (((int *)request)[7]) {
			fn_006bf820(connection, request);
			fn_006bf930_request *done = request;
			request = (fn_006bf930_request *)((int *)request)[8];
			fn_006bfa60(connection, done);
		}
		else
			request = (fn_006bf930_request *)((int *)request)[8];
	}
	int error = fn_006bfcb0(connection, id);
	if (error)
		return error;
	if (state[0x400 / 4])
		fn_006bb790(connection, 0);
	if (state[0x18c / 4] && fn_006bfac0(connection, &request, 1)) {
		char *nick = _strdup((char *)state + 0x10c);
		char *email = _strdup((char *)state + 0x12b);
		char *password = _strdup((char *)state + 0x15e);
		result = fn_006b9d00(connection, nick, email, password, state[0x108 / 4] != 0,
			((int *)request)[2] != 0, (void (*)())((int *)request)[3], (void *)((int *)request)[4]);
		free(nick);
		free(email);
		free(password);
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x006ba750
void fn_006ba750(char *dest, const char *src, int size)
{
	strncpy(dest, src, size);
	dest[size - 1] = 0;
}

// HYPOTHESIS: a field ends at the first character of its key.
int fn_006ba840(void **connection, const char *text, const char *key, char *value, int length);
int fn_006bfbb0(void **connection, int result, int fatal);

// FUNCTION: STARFLEETOP 0x006ba780
int fn_006ba780(void **connection, const char *message, int report)
{
	int *state = (int *)*connection;
	char code[16];
	if (!strncmp(message, "\\error\\", 7)) {
		if (fn_006ba840(connection, message, "\\err\\", code, sizeof(code)))
			state[0x3fc / 4] = atoi(code);
		if (!fn_006ba840(connection, message, "\\errmsg\\", (char *)state, 256))
			*(char *)state = 0;
		if (report) {
			int fatal = strstr(message, "\\fatal\\") != 0;
			fn_006bfbb0(connection, 4, fatal ? 1 : 0);
		}
		return 1;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006ba840
int fn_006ba840(void **connection, const char *text, const char *key, char *value, int length)
{
	char delimiter = *key;
	const char *start = strstr(text, key);
	if (!start)
		return 0;
	start += strlen(key);
	--length;
	int i;
	for (i = 0; i < length; ++i) {
		char c = start[i];
		if (!c || c == delimiter)
			break;
		value[i] = c;
	}
	value[i] = 0;
	return 1;
}

#include <winsock.h>

void fn_006baa90(void **connection, int code, const char *message);

// FUNCTION: STARFLEETOP 0x006ba8b0
int fn_006ba8b0(void **connection, SOCKET socket, int *state)
{
	fd_set writeSet, exceptSet;
	timeval timeout;
	FD_ZERO(&writeSet);
	FD_SET(socket, &writeSet);
	FD_ZERO(&exceptSet);
	FD_SET(socket, &exceptSet);
	timeout.tv_usec = timeout.tv_sec = 0;
	int result = select(FD_SETSIZE, 0, &writeSet, &exceptSet, &timeout);
	if (result == SOCKET_ERROR) {
		((fn_006ba060_Message)LogThreadEvent)(connection, "Error connecting\n");
		fn_006baa90(connection, 5, "There was an error checking for a completed connection.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	if (result > 0) {
		if (FD_ISSET(socket, &exceptSet)) {
			((fn_006ba060_Message)LogThreadEvent)(connection, "Connection rejected\n");
			*state = 4;
			return 0;
		}
		if (FD_ISSET(socket, &writeSet)) {
			((fn_006ba060_Message)LogThreadEvent)(connection, "Connection accepted\n");
			*state = 3;
			return 0;
		}
	}
	*state = 0;
	return 0;
}

// FUNCTION: STARFLEETOP 0x006ba9e0
int fn_006ba9e0(void **connection, const char *text, int *offset, char *key, char *value)
{
	text += *offset;
	const char *start = text;
	int ch, count;
	if (*text++ != '\\') {
		fn_006baa90(connection, 1, "Parse Error.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	for (count = 0; (ch = *text++) != '\\'; ++count) {
		if (!ch) {
			fn_006baa90(connection, 1, "Parse Error.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		if (count == 511) {
			fn_006baa90(connection, 1, "Parse Error.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		*key++ = ch;
	}
	*key = 0;
	for (count = 0; (ch = *text++) != '\\' && ch; ++count) {
		if (count == 511) {
			fn_006baa90(connection, 1, "Parse Error.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		*value++ = ch;
	}
	*value = 0;
	*offset += text - start - 1;
	return 0;
}

// FUNCTION: STARFLEETOP 0x006baa90
void fn_006baa90(void **connection, int code, const char *message)
{
	int *state = (int *)*connection;
	fn_006ba750((char *)state, message, 256);
	state[0x3fc / 4] = code;
}

// FUNCTION: STARFLEETOP 0x006baac0
void fn_006baac0(void **connection, const char *message)
{
	fn_006ba750((char *)*connection, message, 256);
}

// FUNCTION: STARFLEETOP 0x006baae0
void fn_006baae0(char *dest, int length)
{
	int i;
	for (i = 0; i < length; ++i)
		dest[i] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789"[(unsigned)rand() % 62];
	dest[i] = 0;
}

int fn_006bf590(SOCKET socket, unsigned long blocking);

// FUNCTION: STARFLEETOP 0x006bab30
int fn_006bab30(void **connection, fn_006bf930_request *request)
{
	int *state = (int *)*connection;
	sockaddr_in address;
	hostent *host;
	int size;
	if (!state[0x108 / 4]) {
		state[0x1e8 / 4] = socket(AF_INET, SOCK_STREAM, 0);
		if (state[0x1e8 / 4] == -1) {
			fn_006baa90(connection, 5, "There was an error creating a socket.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		if (!fn_006bf590(state[0x1e8 / 4], 0)) {
			fn_006baa90(connection, 5, "There was an error making a socket non-blocking.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		memset(&address, 0, sizeof(address));
		address.sin_family = AF_INET;
		if (bind(state[0x1e8 / 4], (sockaddr *)&address, sizeof(address)) == SOCKET_ERROR) {
			fn_006baa90(connection, 5, "There was an error binding a socket.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		if (listen(state[0x1e8 / 4], 5) == SOCKET_ERROR) {
			fn_006baa90(connection, 5, "There was an error listening on a socket.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		size = sizeof(address);
		if (getsockname(state[0x1e8 / 4], (sockaddr *)&address, &size) == SOCKET_ERROR) {
			fn_006baa90(connection, 5, "There was an error getting a socket's addres.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		state[0x1ec / 4] = address.sin_port;
	}
	else {
		state[0x1e8 / 4] = -1;
		state[0x1ec / 4] = 0;
	}
	state[0x1b8 / 4] = socket(AF_INET, SOCK_STREAM, 0);
	if (state[0x1b8 / 4] == -1) {
		fn_006baa90(connection, 5, "There was an error creating a socket.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	if (!fn_006bf590(state[0x1b8 / 4], 0)) {
		fn_006baa90(connection, 5, "There was an error making a socket non-blocking.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	host = gethostbyname("gpcm.gamespy.com");
	if (!host) {
		fn_006baa90(connection, 5, "Could not resolve connection mananger host name.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	memset(&address, 0, sizeof(address));
	address.sin_family = AF_INET;
	address.sin_addr = *(in_addr *)host->h_addr;
	address.sin_port = htons(29900);
	if (connect(state[0x1b8 / 4], (sockaddr *)&address, sizeof(address)) == SOCKET_ERROR &&
		WSAGetLastError() != WSAEWOULDBLOCK && WSAGetLastError() != WSAEINPROGRESS) {
		WSAGetLastError();
		fn_006baa90(connection, 5, "There was an error connecting a socket.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	((int *)request)[5] = 1;
	state[0x1bc / 4] = 1;
	return 0;
}

void fn_0073a510(char *text);
int fn_006bf930(void **connection, int type, void *data, fn_006bf930_request **out, int flags, void *callback, void *param);

// HYPOTHESIS: the final word in the operation data distinguishes the connection modes.
// FUNCTION: STARFLEETOP 0x006bad30
int fn_006bad30(void **connection, const char *nick, const char *email, const char *password,
	int firewall, int mode, int blocking, void *callback, void *param)
{
	int *state = (int *)*connection;
	int result;
	if (state[0x1bc / 4] == 4) {
		result = fn_006ba0f0(connection);
		if (result)
			return result;
	}
	if (state[0x1bc / 4]) {
		fn_006baac0(connection, "Invalid connection.");
		return 2;
	}
	if (!nick || !*nick) {
		fn_006baac0(connection, "Invalid nick.");
		return 2;
	}
	if (!email || !*email) {
		fn_006baac0(connection, "Invalid email.");
		return 2;
	}
	if (!password || !*password) {
		fn_006baac0(connection, "Invalid password.");
		return 2;
	}
	switch (firewall) {
	case 1:
		state[0x108 / 4] = 1;
		break;
	case 0:
		state[0x108 / 4] = 0;
		break;
	default:
		fn_006baac0(connection, "Invalid firewall.");
		return 2;
	}

	fn_006ba750((char *)state + 0x10c, nick, 31);
	fn_006ba750((char *)state + 0x12b, email, 51);
	fn_006ba750((char *)state + 0x15e, password, 31);
	fn_0073a510((char *)state + 0x12b);
	int *data = (int *)malloc(200);
	if (!data) {
		fn_006baac0(connection, "Out of memory.");
		return 1;
	}
	data[49] = mode;
	fn_006bf930_request *request;
	result = fn_006bf930(connection, 0, data, &request, blocking, callback, param);
	if (result)
		return result;
	result = fn_006bab30(connection, request);
	if (result) {
		fn_006bf820(connection, request);
		fn_006bb790(connection, 0);
		return result;
	}
	if (((int *)request)[2]) {
		result = fn_006ba580(connection, ((int *)request)[6]);
		if (result)
			return result;
	}
	return 0;
}

#include <stdio.h>

void fn_006c14c0(unsigned char *input, unsigned int inputLen, char *output);
int fn_006bdec0(void **connection, const char *nick, const char *email, int **out);
int fn_006bea60(void **connection, void *buffer, const char *text);
int fn_006bea90(void **connection, void *buffer, int value);

// MATCH-ONLY: the compiler pops pending arguments before a call it knows to be variadic, and the
// original does not pop here: as in C with no prototype in scope, the call has fixed arguments.
typedef int (*fn_006baf20_format)(char *, const char *, const char *, const char *, const char *,
	const char *, const char *, const char *, const char *);

// HYPOTHESIS: the operation data holds the server's challenge, then this side's at +0x80 and the
// password's digest at +0xa1.
// FUNCTION: STARFLEETOP 0x006baf20
int fn_006baf20(void **connection, char *data)
{
	int *state = (int *)*connection;
	void *buffer;
	char text[512];
	char response[33];
	int *profile;
	char *challenge = data + 0x80;
	fn_006baae0(challenge, 32);
	fn_006c14c0((unsigned char *)state + 0x15e, strlen((char *)state + 0x15e), data + 0xa1);
	((fn_006baf20_format)sprintf)(text, "%s%s%s@%s%s%s%s", data + 0xa1, "                                                ",
		(char *)state + 0x10c, (char *)state + 0x12b, challenge, data, data + 0xa1);
	fn_006c14c0((unsigned char *)text, strlen(text), response);
	if (state[0x100 / 4]) {
		fn_006bdec0(connection, (char *)state + 0x10c, (char *)state + 0x12b, &profile);
		if (profile) {
			state[0x184 / 4] = profile[1];
			state[0x188 / 4] = profile[0];
		}
	}
	buffer = state + 0x1d8 / 4;
	fn_006bea60(connection, buffer, "\\login\\");
	fn_006bea60(connection, buffer, "\\challenge\\");
	fn_006bea60(connection, buffer, challenge);
	fn_006bea60(connection, buffer, "\\user\\");
	fn_006bea60(connection, buffer, (char *)state + 0x10c);
	fn_006bea60(connection, buffer, "@");
	fn_006bea60(connection, buffer, (char *)state + 0x12b);
	if (state[0x184 / 4]) {
		fn_006bea60(connection, buffer, "\\userid\\");
		fn_006bea90(connection, buffer, state[0x184 / 4]);
	}
	if (state[0x188 / 4]) {
		fn_006bea60(connection, buffer, "\\profileid\\");
		fn_006bea90(connection, buffer, state[0x188 / 4]);
	}
	fn_006bea60(connection, buffer, "\\response\\");
	fn_006bea60(connection, buffer, response);
	if (state[0x108 / 4] == 1)
		fn_006bea60(connection, buffer, "\\firewall\\1");
	fn_006bea60(connection, buffer, "\\port\\");
	fn_006bea90(connection, buffer, (short)ntohs((unsigned short)state[0x1ec / 4]));
	fn_006bea60(connection, buffer, "\\id\\1");
	fn_006bea60(connection, buffer, "\\final\\");
	return 0;
}
