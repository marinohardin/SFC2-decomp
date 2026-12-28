// Unit:      unsorted/fn_006BB000.cpp
// Functions: 0x006bb140 to 0x006bbda0, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <winsock.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int fn_006ba8b0(void **connection, SOCKET socket, int *state);
void fn_006baa90(void **connection, int code, const char *message);
int fn_006bfbb0(void **connection, int result, int fatal);

int fn_006bea60(void **connection, void *buffer, const char *text);

// FUNCTION: STARFLEETOP 0x006bb140
int fn_006bb140(void **connection)
{
	char *state = (char *)*connection;
	void *buffer = state + 0x1d8;
	fn_006bea60(connection, buffer, "\\newuser\\");
	fn_006bea60(connection, buffer, "\\email\\");
	fn_006bea60(connection, buffer, state + 0x12b);
	fn_006bea60(connection, buffer, "\\nick\\");
	fn_006bea60(connection, buffer, state + 0x10c);
	fn_006bea60(connection, buffer, "\\password\\");
	fn_006bea60(connection, buffer, state + 0x15e);
	fn_006bea60(connection, buffer, "\\id\\1");
	fn_006bea60(connection, buffer, "\\final\\");
	return 0;
}

struct fn_006bf930_request;
void fn_006bfa60(void **connection, fn_006bf930_request *request);
void fn_006baac0(void **connection, const char *message);
int fn_006ba780(void **connection, const char *text, int flag);
int fn_006ba840(void **connection, const char *text, const char *key, char *value, int size);
int fn_006bfc20(void **connection, void *callback, void *param, void *data, fn_006bf930_request *request, int type);
int fn_006baf20(void **connection, char *data);
void fn_006bde60(void **connection, int id);
int *fn_006bdd80(void **connection, int id);
void fn_006c14c0(unsigned char *input, unsigned int inputLen, char *output);

// HYPOTHESIS: the request's callback and its parameter are copied as one record: in every branch
// both words are read before the test, and they share the stack slots of the search record.
struct fn_006bbda0_callback
{
	void *function;
	void *param;
};

// MATCH-ONLY: the original does not pop pending arguments before this call, as the compiler does
// for a call it knows to be variadic (see 0x006baf20).
typedef int (*fn_006bb1d0_format)(char *, const char *, const char *, const char *, const char *,
	const char *, const char *, const char *, const char *);

// FUNCTION: STARFLEETOP 0x006bb1d0
int fn_006bb1d0(void **connection, fn_006bf930_request *request, const char *message)
{
	int *state = (int *)*connection;
	char text[512];
	char response[33];
	fn_006bbda0_callback callback;
	char *data;
	int result;

	if (fn_006ba780(connection, message, 0)) {
		if (state[0x3fc / 4] == 0x106 && state[0x188 / 4]) {
			fn_006bde60(connection, state[0x188 / 4]);
			state[0x3fc / 4] = 0;
			state[0x400 / 4] = 0;
			state[0x184 / 4] = 0;
			state[0x188 / 4] = 0;
			((char *)state)[0] = 0;
			state[0x18c / 4] = 1;
			return 0;
		}
		if (state[0x3fc / 4] == 0x201) {
			if (fn_006ba840(connection, message, "\\pid\\", text, sizeof(text)))
				state[0x188 / 4] = atoi(text);
		}
		if (strstr(message, "\\fatal\\")) {
			fn_006baa90(connection, state[0x3fc / 4], (char *)state);
			fn_006bfbb0(connection, 4, 1);
		}
		else {
			fn_006baa90(connection, state[0x3fc / 4], (char *)state);
			fn_006bfbb0(connection, 4, 0);
		}
		return 4;
	}

	data = (char *)((int *)request)[1];
	switch (((int *)request)[5]) {
	case 1:
		if (strncmp(message, "\\lc\\1", 5)) {
			fn_006baa90(connection, 1, "Unexpected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		if (!fn_006ba840(connection, message, "\\challenge\\", data, 128)) {
			fn_006baa90(connection, 1, "Unexpected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		if (*(int *)(data + 0xc4)) {
			result = fn_006bb140(connection);
			if (result)
				return result;
			((int *)request)[5] = 3;
		}
		else {
			result = fn_006baf20(connection, data);
			if (result)
				return result;
			((int *)request)[5] = 2;
		}
		break;
	case 3:
		if (strncmp(message, "\\nur\\", 5)) {
			fn_006baa90(connection, 1, "Unexpected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		if (!fn_006ba840(connection, message, "\\userid\\", text, sizeof(text))) {
			fn_006baa90(connection, 1, "Unexepected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		state[0x184 / 4] = atoi(text);
		if (!fn_006ba840(connection, message, "\\profileid\\", text, sizeof(text))) {
			fn_006baa90(connection, 1, "Unexepected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		state[0x188 / 4] = atoi(text);
		result = fn_006baf20(connection, data);
		if (result)
			return result;
		((int *)request)[5] = 2;
		break;
	case 2:
		if (strncmp(message, "\\lc\\2", 5)) {
			fn_006baa90(connection, 1, "Unexpected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		if (!fn_006ba840(connection, message, "\\sesskey\\", text, sizeof(text))) {
			fn_006baa90(connection, 1, "Unexepected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		state[0x180 / 4] = atoi(text);
		if (!fn_006ba840(connection, message, "\\userid\\", text, sizeof(text))) {
			fn_006baa90(connection, 1, "Unexepected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		state[0x184 / 4] = atoi(text);
		if (!fn_006ba840(connection, message, "\\profileid\\", text, sizeof(text))) {
			fn_006baa90(connection, 1, "Unexepected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		state[0x188 / 4] = atoi(text);
		((fn_006bb1d0_format)sprintf)(text, "%s%s%s@%s%s%s%s", data + 0xa1, "                                                ",
			(char *)state + 0x10c, (char *)state + 0x12b, data, data + 0x80, data + 0xa1);
		fn_006c14c0((unsigned char *)text, strlen(text), response);
		if (!fn_006ba840(connection, message, "\\proof\\", text, sizeof(text))) {
			fn_006baa90(connection, 1, "Unexepected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		if (memcmp(response, text, 32)) {
			fn_006baa90(connection, 0x108, "Could not authenticate server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		if (state[0x100 / 4]) {
			int *profile = fn_006bdd80(connection, state[0x188 / 4]);
			profile[0] = state[0x188 / 4];
			profile[1] = state[0x184 / 4];
		}
		state[0x1bc / 4] = 3;
		callback = *(fn_006bbda0_callback *)((int *)request + 3);
		if (callback.function) {
			int *arg = (int *)malloc(8);
			if (!arg) {
				fn_006baac0(connection, "Out of memory.");
				return 1;
			}
			arg[1] = state[0x188 / 4];
			arg[0] = 0;
			result = fn_006bfc20(connection, callback.function, callback.param, arg, request, 0);
			if (result)
				return result;
		}
		fn_006bfa60(connection, request);
		break;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006bb690
int fn_006bb690(void **connection)
{
	int *state = (int *)*connection;
	int status;
	int result = fn_006ba8b0(connection, state[0x1b8 / 4], &status);
	if (result)
		return result;
	if (status == 4) {
		fn_006baa90(connection, 0x107, "The server has refused the connection.");
		fn_006bfbb0(connection, 4, 1);
		return 4;
	}
	if (status)
		state[0x1bc / 4] = 2;
	return 0;
}

int fn_006be010(int *profile);
void fn_006bdea0(void **connection, int *profile);

// FUNCTION: STARFLEETOP 0x006bb700
int fn_006bb700(void **connection, int *profile, void *param)
{
	if (profile[2]) {
		free((void *)((int *)profile[2])[2]);
		((int *)profile[2])[2] = 0;
		free((void *)((int *)profile[2])[3]);
		((int *)profile[2])[3] = 0;
		free((void *)profile[2]);
		profile[2] = 0;
	}
	free((void *)profile[4]);
	profile[4] = 0;
	free((void *)profile[6]);
	profile[6] = 0;
	profile[5] = 0;
	if (fn_006be010(profile)) {
		fn_006bdea0(connection, profile);
		return 0;
	}
	return 1;
}

struct fn_006c06e0_object;
struct fn_006c06e0_connection;
int fn_006bea90(void **connection, void *buffer, int value);
int fn_006bebe0(void **connection, SOCKET socket, void *buffer, int *closed, int flag, const char *tag);
void fn_006c0540(fn_006c06e0_object **handle, fn_006c06e0_connection *connection);
int fn_006bdfb0(void **connection, int (*callback)(void **, int *, void *), void *param);

// FUNCTION: STARFLEETOP 0x006bb790
void fn_006bb790(void **connection, int flag)
{
	int *state = (int *)*connection;
	if (state[0x1bc / 4] == 4)
		return;
	if (state[0x1bc / 4]) {
		int closed;
		if (flag && state[0x1bc / 4] == 3) {
			void *buffer = state + 0x1d8 / 4;
			fn_006bea60(connection, buffer, "\\logout\\\\sesskey\\");
			fn_006bea90(connection, buffer, state[0x180 / 4]);
			fn_006bea60(connection, buffer, "\\final\\");
		}
		fn_006bebe0(connection, state[0x1b8 / 4], state + 0x1d8 / 4, &closed, 1, "CM");
		shutdown(state[0x1b8 / 4], 2);
		closesocket(state[0x1b8 / 4]);
		shutdown(state[0x1e8 / 4], 2);
		closesocket(state[0x1e8 / 4]);
		state[0x1bc / 4] = 4;
		state[0x184 / 4] = 0;
		state[0x188 / 4] = 0;
	}
	free((void *)state[0x1c0 / 4]);
	state[0x1c0 / 4] = 0;
	free((void *)state[0x1d0 / 4]);
	state[0x1d0 / 4] = 0;
	free((void *)state[0x1d8 / 4]);
	state[0x1d8 / 4] = 0;
	free((void *)state[0x424 / 4]);
	state[0x424 / 4] = 0;
	free((void *)state[0x434 / 4]);
	state[0x434 / 4] = 0;
	while (state[0x408 / 4])
		fn_006bfa60(connection, (fn_006bf930_request *)state[0x408 / 4]);
	state[0x408 / 4] = 0;
	int *next = (int *)state[0x418 / 4];
	while (next) {
		int *peer = next;
		next = (int *)next[0x50 / 4];
		fn_006c0540((fn_006c06e0_object **)connection, (fn_006c06e0_connection *)peer);
	}
	state[0x418 / 4] = 0;
	while (!fn_006bdfb0(connection, fn_006bb700, 0))
		;
}

int fn_006bf590(SOCKET socket, unsigned long blocking);

// FUNCTION: STARFLEETOP 0x006bb930
int fn_006bb930(void **connection, fn_006bf930_request *request)
{
	int *data = (int *)((int *)request)[1];
	sockaddr_in address;
	data[3] = 4096;
	data[2] = (int)malloc(data[3] + 1);
	if (!data[2]) {
		fn_006baac0(connection, "Out of memory.");
		return 1;
	}
	data[1] = socket(AF_INET, SOCK_STREAM, 0);
	if (data[1] == -1) {
		fn_006baa90(connection, 5, "There was an error creating a socket.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	if (!fn_006bf590(data[1], 0)) {
		fn_006baa90(connection, 5, "There was an error making a socket non-blocking.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	memset(&address, 0, sizeof(address));
	address.sin_family = AF_INET;
	if (bind(data[1], (sockaddr *)&address, sizeof(address)) == SOCKET_ERROR) {
		fn_006baa90(connection, 5, "There was an error binding a socket.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	hostent *host = gethostbyname("gpsp.gamespy.com");
	if (!host) {
		fn_006baa90(connection, 5, "Could not resolve connection mananger host name.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	memset(&address, 0, sizeof(address));
	address.sin_family = AF_INET;
	address.sin_addr = *(in_addr *)host->h_addr;
	address.sin_port = htons(29901);
	if (connect(data[1], (sockaddr *)&address, sizeof(address)) == SOCKET_ERROR &&
		WSAGetLastError() != WSAEWOULDBLOCK && WSAGetLastError() != WSAEINPROGRESS) {
		WSAGetLastError();
		fn_006baa90(connection, 5, "There was an error connecting a socket.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	((int *)request)[5] = 1;
	return 0;
}

// HYPOTHESIS: search data contains two buffers, followed by criteria and traversal flags.
// FUNCTION: STARFLEETOP 0x006bbaa0
int fn_006bbaa0(void **connection, int **out, int type)
{
	int *data = (int *)malloc(0xec);
	if (!data) {
		fn_006baac0(connection, "Out of memory.");
		return 1;
	}
	data[0] = type;
	data[1] = -1;
	data[2] = 0;
	data[4] = 0;
	data[5] = 0;
	data[3] = 0;
	data[8] = 0;
	data[9] = 0;
	data[7] = 4096;
	data[6] = (int)malloc(data[7] + 1);
	if (!data[6]) {
		fn_006baac0(connection, "Out of memory.");
		return 1;
	}
	data[0xe4 / 4] = 0;
	data[0xe8 / 4] = 0;
	*out = data;
	return 0;
}

int fn_006bf930(void **connection, int type, void *data, fn_006bf930_request **out, int flags, void *callback, void *param);
int fn_006ba580(void **connection, int id);

// FUNCTION: STARFLEETOP 0x006bbb40
int fn_006bbb40(void **connection, int *data, int blocking, void *callback, void *param)
{
	int *state = (int *)*connection;
	state[0x1f4 / 4]++;
	fn_006bf930_request *request;
	int result = fn_006bf930(connection, 3, data, &request, blocking, callback, param);
	if (result)
		return result;
	result = fn_006bb930(connection, request);
	if (result)
		return result;
	if (((int *)request)[2]) {
		result = fn_006ba580(connection, ((int *)request)[6]);
		if (result)
			return result;
	}
	return 0;
}

void fn_006ba750(char *dest, const char *src, int size);
void fn_0073a510(char *text);

// FUNCTION: STARFLEETOP 0x006bbbb0
int fn_006bbbb0(void **connection, const char *nick, const char *email, const char *first,
	const char *last, int id, int skip, int blocking, void *callback, void *param)
{
	if ((!nick || !*nick) && (!email || !*email) && (!first || !*first) &&
		(!last || !*last) && !id) {
		fn_006baac0(connection, "No search criteria.");
		return 2;
	}
	int *data;
	int result = fn_006bbaa0(connection, &data, 1);
	if (result)
		return result;
	if (!nick)
		((char *)data)[0x28] = 0;
	else
		fn_006ba750((char *)data + 0x28, nick, 31);
	if (!email)
		((char *)data)[0x47] = 0;
	else
		fn_006ba750((char *)data + 0x47, email, 51);
	fn_0073a510((char *)data + 0x47);
	if (!first)
		((char *)data)[0x7a] = 0;
	else
		fn_006ba750((char *)data + 0x7a, first, 31);
	if (!last)
		((char *)data)[0x99] = 0;
	else
		fn_006ba750((char *)data + 0x99, last, 31);
	data[0xd8 / 4] = id;
	if (skip < 0)
		skip = 0;
	data[0xdc / 4] = skip;
	return fn_006bbb40(connection, data, blocking, callback, param);
}

// FUNCTION: STARFLEETOP 0x006bbd10
int fn_006bbd10(void **connection, const char *email, int blocking, void *callback, void *param)
{
	if (!email || !*email || strlen(email) >= 51) {
		fn_006baac0(connection, "Invalid e-mail.");
		return 2;
	}
	int *data;
	int result = fn_006bbaa0(connection, &data, 2);
	if (result)
		return result;
	fn_006ba750((char *)data + 0x47, email, 51);
	fn_0073a510((char *)data + 0x47);
	return fn_006bbb40(connection, data, blocking, callback, param);
}

int fn_006beac0(void **connection, SOCKET socket, void *buffer, int *count, int *closed, const char *tag);
void fn_006bf550(int milliseconds);
int fn_006ba9e0(void **connection, const char *text, int *offset, char *key, char *value);

// HYPOTHESIS: the records the search callbacks receive, laid out from the stores below.
struct fn_006bbda0_match
{
	int id;
	char nick[31];
	char first[31];
	char last[31];
	char email[51];
};

struct fn_006bbda0_search
{
	int result;
	int count;
	int more;
	fn_006bbda0_match *matches;
};

struct fn_006bbda0_valid
{
	int result;
	char email[51];
	int valid;
};

struct fn_006bbda0_nicks
{
	int result;
	char email[51];
	int count;
	char **nicks;
};

struct fn_006bbda0_player
{
	int id;
	char nick[31];
	char status[256];
};

struct fn_006bbda0_players
{
	int result;
	int product;
	int count;
	fn_006bbda0_player *players;
};

struct fn_006bbda0_profile
{
	int result;
	int id;
};

// FUNCTION: STARFLEETOP 0x006bbda0
int fn_006bbda0(void **connection, fn_006bf930_request *request)
{
	char *state = (char *)*connection;
	int *data = (int *)((int *)request)[1];
	int blocking = ((int *)request)[2] != 0;
	void *buffer = data + 6;
	int result;
	int offset;
	int closed;
	int status;
	int count;
	char key[512];
	char value[512];
	fn_006bbda0_callback callback;

	do {
		result = fn_006bebe0(connection, data[1], buffer, &closed, 1, "SM");
		if (result)
			return result;
		if (((int *)request)[5] == 1) {
			result = fn_006ba8b0(connection, data[1], &status);
			if (result)
				return result;
			if (status == 4) {
				fn_006baa90(connection, 0xd01, "Could not connect to the search manager.");
				fn_006bfbb0(connection, 4, 0);
				return 4;
			}
			if (status == 3) {
				if (data[0] == 1) {
					fn_006bea60(connection, buffer, "\\search\\");
					fn_006bea60(connection, buffer, "\\sesskey\\");
					fn_006bea90(connection, buffer, *(int *)(state + 0x180));
					fn_006bea60(connection, buffer, "\\profileid\\");
					fn_006bea90(connection, buffer, *(int *)(state + 0x188));
					if (((char *)data)[0x28]) {
						fn_006bea60(connection, buffer, "\\nick\\");
						fn_006bea60(connection, buffer, (char *)data + 0x28);
					}
					if (((char *)data)[0x47]) {
						fn_006bea60(connection, buffer, "\\email\\");
						fn_006bea60(connection, buffer, (char *)data + 0x47);
					}
					if (((char *)data)[0x7a]) {
						fn_006bea60(connection, buffer, "\\firstname\\");
						fn_006bea60(connection, buffer, (char *)data + 0x7a);
					}
					if (((char *)data)[0x99]) {
						fn_006bea60(connection, buffer, "\\lastname\\");
						fn_006bea60(connection, buffer, (char *)data + 0x99);
					}
					if (data[0xd8 / 4]) {
						fn_006bea60(connection, buffer, "\\icquin\\");
						fn_006bea90(connection, buffer, data[0xd8 / 4]);
					}
					if (data[0xdc / 4] > 0) {
						fn_006bea60(connection, buffer, "\\skip\\");
						fn_006bea90(connection, buffer, data[0xdc / 4]);
					}
				}
				else if (data[0] == 2) {
					fn_006bea60(connection, buffer, "\\valid\\");
					fn_006bea60(connection, buffer, "\\email\\");
					fn_006bea60(connection, buffer, (char *)data + 0x47);
				}
				else if (data[0] == 3) {
					fn_006bea60(connection, buffer, "\\nicks\\");
					fn_006bea60(connection, buffer, "\\email\\");
					fn_006bea60(connection, buffer, (char *)data + 0x47);
					fn_006bea60(connection, buffer, "\\pass\\");
					fn_006bea60(connection, buffer, (char *)data + 0xb8);
				}
				else if (data[0] == 4) {
					fn_006bea60(connection, buffer, "\\pmatch\\");
					fn_006bea60(connection, buffer, "\\sesskey\\");
					fn_006bea90(connection, buffer, *(int *)(state + 0x180));
					fn_006bea60(connection, buffer, "\\profileid\\");
					fn_006bea90(connection, buffer, *(int *)(state + 0x188));
					fn_006bea60(connection, buffer, "\\productid\\");
					fn_006bea90(connection, buffer, data[0xe0 / 4]);
				}
				else if (data[0] == 5) {
					fn_006bea60(connection, buffer, "\\check\\");
					fn_006bea60(connection, buffer, "\\nick\\");
					fn_006bea60(connection, buffer, (char *)data + 0x28);
					fn_006bea60(connection, buffer, "\\email\\");
					fn_006bea60(connection, buffer, (char *)data + 0x47);
					fn_006bea60(connection, buffer, "\\pass\\");
					fn_006bea60(connection, buffer, (char *)data + 0xb8);
				}
				else if (data[0] == 6) {
					fn_006bea60(connection, buffer, "\\newuser\\");
					fn_006bea60(connection, buffer, "\\nick\\");
					fn_006bea60(connection, buffer, (char *)data + 0x28);
					fn_006bea60(connection, buffer, "\\email\\");
					fn_006bea60(connection, buffer, (char *)data + 0x47);
					fn_006bea60(connection, buffer, "\\pass\\");
					fn_006bea60(connection, buffer, (char *)data + 0xb8);
				}
				fn_006bea60(connection, buffer, "\\final\\");
				((int *)request)[5] = 4;
			}
		}
		else if (((int *)request)[5] == 4) {
			result = fn_006beac0(connection, data[1], data + 2, &count, &closed, "SM");
			if (result) {
				if (result == 3) {
					fn_006baa90(connection, 0xd01, "There was an error reading from the server.");
					fn_006bfbb0(connection, 3, 0);
					return 3;
				}
				return result;
			}
			if (strstr((char *)data[2], "\\final\\")) {
				offset = 0;
				((int *)request)[5] = 5;
				if (fn_006ba780(connection, (char *)data[2], 1)) {
					data[0xe8 / 4] = 1;
					return 4;
				}
				if (data[0] == 1) {
					fn_006bbda0_search arg;
					fn_006bbda0_match *match;
					arg.result = 0;
					arg.count = 0;
					arg.matches = 0;
					arg.more = 0x601;
					for (;;) {
						result = fn_006ba9e0(connection, (char *)data[2], &offset, key, value);
						if (result)
							return result;
						if (!strcmp(key, "bsrdone"))
							break;
						else if (!strcmp(key, "bsr")) {
							arg.count++;
							arg.matches = (fn_006bbda0_match *)realloc(arg.matches, arg.count * sizeof(fn_006bbda0_match));
							if (!arg.matches) {
								fn_006baac0(connection, "Out of memory.");
								return 1;
							}
							match = &arg.matches[arg.count - 1];
							memset(match, 0, sizeof(fn_006bbda0_match));
							match->id = atoi(value);
							for (;;) {
								int previous = offset;
								result = fn_006ba9e0(connection, (char *)data[2], &offset, key, value);
								if (result)
									return result;
								if (!strcmp(key, "nick"))
									fn_006ba750(match->nick, value, 31);
								else if (!strcmp(key, "firstname"))
									fn_006ba750(match->first, value, 31);
								else if (!strcmp(key, "lastname"))
									fn_006ba750(match->last, value, 31);
								else if (!strcmp(key, "email"))
									fn_006ba750(match->email, value, 51);
								else if (!strcmp(key, "bsr") || !strcmp(key, "bsrdone")) {
									offset = previous;
									break;
								}
							}
						}
						else {
							fn_006baa90(connection, 1, "Error reading from the search server.");
							fn_006bfbb0(connection, 3, 1);
							return 3;
						}
					}
					result = fn_006ba9e0(connection, (char *)data[2], &offset, key, value);
					if (result)
						return result;
					if (!strcmp(key, "more") && strcmp(value, "0"))
						arg.more = 0x600;
					int more = arg.more;
					callback = *(fn_006bbda0_callback *)((int *)request + 3);
					if (callback.function)
						((void (*)(void **, void *, void *))callback.function)(connection, &arg, callback.param);
					if (more == 0x600 && arg.more == 0x600) {
						result = fn_006bbbb0(connection, (char *)data + 0x28, (char *)data + 0x47,
							(char *)data + 0x7a, (char *)data + 0x99, data[0xd8 / 4],
							data[0xdc / 4] + arg.count, ((int *)request)[2],
							(void *)((int *)request)[3], (void *)((int *)request)[4]);
						if (result)
							return result;
					}
					free(arg.matches);
				}
				else if (data[0] == 2) {
					callback = *(fn_006bbda0_callback *)((int *)request + 3);
					if (callback.function) {
						result = fn_006ba9e0(connection, (char *)data[2], &offset, key, value);
						if (result)
							return result;
						if (strcmp(key, "vr")) {
							fn_006baa90(connection, 1, "Error reading from the search server.");
							fn_006bfbb0(connection, 3, 1);
							return 3;
						}
						fn_006bbda0_valid *arg = (fn_006bbda0_valid *)malloc(sizeof(fn_006bbda0_valid));
						if (!arg) {
							fn_006baac0(connection, "Out of memory.");
							return 1;
						}
						arg->result = 0;
						strcpy(arg->email, (char *)data + 0x47);
						if (value[0] == '0')
							arg->valid = 0;
						else
							arg->valid = 1;
						result = fn_006bfc20(connection, callback.function, callback.param, arg, request, 0);
						if (result)
							return result;
					}
				}
				else if (data[0] == 3) {
					callback = *(fn_006bbda0_callback *)((int *)request + 3);
					if (callback.function) {
						fn_006bbda0_nicks *arg = (fn_006bbda0_nicks *)malloc(sizeof(fn_006bbda0_nicks));
						if (!arg) {
							fn_006baac0(connection, "Out of memory.");
							return 1;
						}
						arg->result = 0;
						strcpy(arg->email, (char *)data + 0x47);
						arg->count = 0;
						arg->nicks = 0;
						result = fn_006ba9e0(connection, (char *)data[2], &offset, key, value);
						if (result)
							return result;
						if (strcmp(key, "nr")) {
							fn_006baa90(connection, 1, "Error reading from the search server.");
							fn_006bfbb0(connection, 3, 1);
							return 3;
						}
						for (;;) {
							result = fn_006ba9e0(connection, (char *)data[2], &offset, key, value);
							if (result)
								return result;
							if (!strcmp(key, "nick")) {
								void *memory = realloc(arg->nicks, (arg->count + 1) * sizeof(char *));
								if (!memory) {
									fn_006baac0(connection, "Out of memory.");
									return 1;
								}
								arg->nicks = (char **)memory;
								memory = malloc(31);
								if (!memory) {
									fn_006baac0(connection, "Out of memory.");
									return 1;
								}
								arg->nicks[arg->count] = (char *)memory;
								fn_006ba750(arg->nicks[arg->count], value, 31);
								arg->count++;
							}
							else if (!strcmp(key, "ndone"))
								break;
							else {
								fn_006baa90(connection, 1, "Error reading from the search server.");
								fn_006bfbb0(connection, 3, 1);
								return 3;
							}
						}
						result = fn_006bfc20(connection, callback.function, callback.param, arg, request, 3);
						if (result)
							return result;
					}
				}
				else if (data[0] == 4) {
					callback = *(fn_006bbda0_callback *)((int *)request + 3);
					if (callback.function) {
						fn_006bbda0_player *player;
						fn_006bbda0_players *arg = (fn_006bbda0_players *)malloc(sizeof(fn_006bbda0_players));
						if (!arg) {
							fn_006baac0(connection, "Out of memory.");
							return 1;
						}
						arg->product = data[0xe0 / 4];
						arg->result = 0;
						arg->count = 0;
						arg->players = 0;
						for (;;) {
							result = fn_006ba9e0(connection, (char *)data[2], &offset, key, value);
							if (result)
								return result;
							if (!strcmp(key, "psrdone"))
								break;
							else if (!strcmp(key, "psr")) {
								arg->count++;
								arg->players = (fn_006bbda0_player *)realloc(arg->players, arg->count * sizeof(fn_006bbda0_player));
								if (!arg->players) {
									fn_006baac0(connection, "Out of memory.");
									return 1;
								}
								player = &arg->players[arg->count - 1];
								memset(player, 0, sizeof(fn_006bbda0_player));
								player->id = atoi(value);
								for (;;) {
									int previous = offset;
									result = fn_006ba9e0(connection, (char *)data[2], &offset, key, value);
									if (result)
										return result;
									if (!strcmp(key, "status"))
										fn_006ba750(player->status, value, 256);
									else if (!strcmp(key, "nick"))
										fn_006ba750(player->nick, value, 31);
									else if (!strcmp(key, "psr") || !strcmp(key, "psrdone")) {
										offset = previous;
										break;
									}
								}
							}
							else {
								fn_006baa90(connection, 1, "Error reading from the search server.");
								fn_006bfbb0(connection, 3, 1);
								return 3;
							}
						}
						result = fn_006bfc20(connection, callback.function, callback.param, arg, request, 4);
						if (result)
							return result;
					}
				}
				else if (data[0] == 5) {
					callback = *(fn_006bbda0_callback *)((int *)request + 3);
					if (callback.function) {
						int id;
						result = fn_006ba9e0(connection, (char *)data[2], &offset, key, value);
						if (result)
							return result;
						if (strcmp(key, "cur")) {
							fn_006baa90(connection, 1, "Error reading from the search server.");
							fn_006bfbb0(connection, 3, 1);
							return 3;
						}
						int code = atoi(value);
						if (code) {
							*(int *)(state + 0x3fc) = code;
							id = 0;
						}
						else {
							if (!fn_006ba840(connection, (char *)data[2], "\\pid\\", value, sizeof(value))) {
								fn_006baa90(connection, 1, "Error reading from the search server.");
								fn_006bfbb0(connection, 3, 1);
								return 3;
							}
							id = atoi(value);
						}
						fn_006bbda0_profile *arg = (fn_006bbda0_profile *)malloc(sizeof(fn_006bbda0_profile));
						if (!arg) {
							fn_006baac0(connection, "Out of memory.");
							return 1;
						}
						arg->result = 0;
						arg->id = id;
						result = fn_006bfc20(connection, callback.function, callback.param, arg, request, 0);
						if (result)
							return result;
					}
				}
				else if (data[0] == 6) {
					callback = *(fn_006bbda0_callback *)((int *)request + 3);
					if (callback.function) {
						int id;
						result = fn_006ba9e0(connection, (char *)data[2], &offset, key, value);
						if (result)
							return result;
						if (strcmp(key, "nur")) {
							fn_006baa90(connection, 1, "Error reading from the search server.");
							fn_006bfbb0(connection, 3, 1);
							return 3;
						}
						int code = atoi(value);
						if (code)
							*(int *)(state + 0x3fc) = code;
						if (!fn_006ba840(connection, (char *)data[2], "\\pid\\", value, sizeof(value))) {
							if (!code) {
								fn_006baa90(connection, 1, "Error reading from the search server.");
								fn_006bfbb0(connection, 3, 1);
								return 3;
							}
							id = 0;
						}
						else
							id = atoi(value);
						fn_006bbda0_profile *arg = (fn_006bbda0_profile *)malloc(sizeof(fn_006bbda0_profile));
						if (!arg) {
							fn_006baac0(connection, "Out of memory.");
							return 1;
						}
						arg->result = 0;
						arg->id = id;
						result = fn_006bfc20(connection, callback.function, callback.param, arg, request, 0);
						if (result)
							return result;
					}
				}
				data[0xe8 / 4] = 1;
				blocking = 0;
			}
		}
		if (blocking)
			fn_006bf550(10);
	} while (blocking);
	return 0;
}
