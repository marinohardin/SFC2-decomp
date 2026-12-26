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

struct fn_006bf930_request;
void fn_006baac0(void **connection, const char *message);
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
