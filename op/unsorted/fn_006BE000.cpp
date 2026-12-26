// Unit:      unsorted/fn_006BE000.cpp
// Functions: 0x006be010 to 0x006bee50, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <winsock.h>

// FUNCTION: STARFLEETOP 0x006be010
int fn_006be010(int *profile)
{
	return profile && !profile[3] && !profile[2] && !profile[6] && !profile[4];
}

int fn_006bea60(void **connection, void *buffer, const char *text);
int fn_006bea90(void **connection, void *buffer, int value);

// FUNCTION: STARFLEETOP 0x006be760
int fn_006be760(void **connection, void *buffer)
{
	int *state = (int *)*connection;
	if (state[0x42c / 4] > 0) {
		fn_006bea60(connection, buffer, "\\updatepro\\\\sesskey\\");
		fn_006bea90(connection, buffer, state[0x180 / 4]);
		fn_006bea60(connection, buffer, (char *)state[0x424 / 4]);
		fn_006bea60(connection, buffer, "\\final\\");
		state[0x42c / 4] = 0;
	}
	if (state[0x43c / 4] > 0) {
		fn_006bea60(connection, buffer, "\\updateui\\\\sesskey\\");
		fn_006bea90(connection, buffer, state[0x180 / 4]);
		fn_006bea60(connection, buffer, (char *)state[0x434 / 4]);
		fn_006bea60(connection, buffer, "\\final\\");
		state[0x43c / 4] = 0;
	}
	return 0;
}
