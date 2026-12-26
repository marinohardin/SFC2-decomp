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
