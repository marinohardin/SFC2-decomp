// Unit:      unsorted/fn_006BA000.cpp
// Functions: 0x006ba060 to 0x006baf20, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdlib.h>
#include <string.h>

struct fn_006bf5f0_table;
void fn_006bf660(fn_006bf5f0_table *table);
int fn_006bb790(void **connection, int flag);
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
	int i;
	for (i = 0; i < length - 1; ++i) {
		if (!start[i] || start[i] == delimiter)
			break;
		value[i] = start[i];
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
failed:
		fn_006baa90(connection, 1, "Parse Error.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	count = 0;
	while ((ch = *text++) != '\\') {
		if (!ch || count == 511)
			goto failed;
		*key++ = ch;
		++count;
	}
	*key = 0;
	count = 0;
	while ((ch = *text++) != '\\' && ch) {
		if (count == 511)
			goto failed;
		*value++ = ch;
		++count;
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
