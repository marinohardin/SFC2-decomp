// Unit:      unsorted/fn_006BD000.cpp
// Functions: 0x006bd030 to 0x006bdfb0, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct fn_006bf930_request;
void fn_006bfa60(void **connection, fn_006bf930_request *request);
void fn_006baac0(void **connection, const char *message);
int fn_006bbda0(void **connection, fn_006bf930_request *request);

// HYPOTHESIS: operation type 3 uses +0xe4 to exclude re-entry and +0xe8 for deferred removal.
// FUNCTION: STARFLEETOP 0x006bd030
int fn_006bd030(void **connection)
{
	int *state = (int *)*connection;
	int count = 0;
	if (state[0x1f4 / 4] > 0) {
		int **pending = (int **)malloc(state[0x1f4 / 4] * sizeof(int *));
		if (!pending) {
			fn_006baac0(connection, "Out of memory.");
			return 1;
		}
		int *request;
		for (request = (int *)state[0x408 / 4]; request; request = (int *)request[8]) {
			if (request[0] == 3 && request[5] != 5 && !((int *)request[1])[0xe4 / 4]) {
				pending[count++] = request;
				((int *)request[1])[0xe4 / 4] = 1;
			}
		}
		int i;
		for (i = 0; i < count; i++) {
			int result = fn_006bbda0(connection, (fn_006bf930_request *)pending[i]);
			if (result)
				pending[i][7] = result;
		}
		for (i = 0; i < count; i++) {
			int *data = (int *)pending[i][1];
			data[0xe4 / 4] = 0;
			if (data[0xe8 / 4])
				fn_006bfa60(connection, (fn_006bf930_request *)pending[i]);
		}
		free(pending);
	}
	return 0;
}
