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
