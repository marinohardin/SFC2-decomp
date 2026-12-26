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

struct fn_006bf5f0_table;
fn_006bf5f0_table *fn_006bf5c0(int size, int buckets, int (*hash)(const void *, int),
	int (*compare)(const void *, const void *), void (*release)(void *));
int fn_006bd180(const void *entry, int buckets);
int fn_006ccb00(const void *a, const void *b);
void fn_006bd190(void *entry);

// FUNCTION: STARFLEETOP 0x006bd130
int fn_006bd130(void **connection)
{
	int *state = (int *)*connection;
	state[0x414 / 4] = 0;
	state[0x410 / 4] = 0;
	state[0x40c / 4] = (int)fn_006bf5c0(28, 32, fn_006bd180, fn_006ccb00, fn_006bd190);
	return state[0x40c / 4] != 0;
}

void fn_006be930(int *profile);

// FUNCTION: STARFLEETOP 0x006bd190
void fn_006bd190(void *entry)
{
	int *profile = (int *)entry;
	if (profile[2]) {
		free((void *)((int *)profile[2])[2]);
		((int *)profile[2])[2] = 0;
		free((void *)((int *)profile[2])[3]);
		((int *)profile[2])[3] = 0;
		free((void *)profile[2]);
		profile[2] = 0;
	}
	fn_006be930(profile);
	free((void *)profile[4]);
	profile[4] = 0;
	free((void *)profile[6]);
	profile[6] = 0;
}

// FUNCTION: STARFLEETOP 0x006bd200
int fn_006bd200(void **connection, int writing, int *failed)
{
	int *state = (int *)*connection;
	FILE *file;
	if (writing)
		file = fopen("gp.info", "wt");
	else
		file = fopen("gp.info", "rt");
	if (!file) {
		*failed = 1;
		return 0;
	}
	state[0x404 / 4] = (int)file;
	*failed = 0;
	return 0;
}

// FUNCTION: STARFLEETOP 0x006bd250
void fn_006bd250(void **connection)
{
	int *state = (int *)*connection;
	fclose((FILE *)state[0x404 / 4]);
	state[0x404 / 4] = 0;
}

int fn_006ba780(void **connection, const char *message, int report);
int fn_006ba840(void **connection, const char *text, const char *key, char *value, int length);
void fn_006baa90(void **connection, int code, const char *message);
int fn_006bfbb0(void **connection, int result, int fatal);
int fn_006bfc20(void **connection, void *callback, void *param, void *data, fn_006bf930_request *request, int type);

// FUNCTION: STARFLEETOP 0x006bdc80
int fn_006bdc80(void **connection, fn_006bf930_request *request, const char *message)
{
	char text[16];
	if (fn_006ba780(connection, message, 1))
		return 4;
	if (strncmp(message, "\\npr\\", 5)) {
		fn_006baa90(connection, 1, "Unexpected data was received from the server.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	if (!fn_006ba840(connection, message, "\\profileid\\", text, 16)) {
		fn_006baa90(connection, 1, "Unexpected data was received from the server.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	int id = atoi(text);
	void *callback = (void *)((int *)request)[3];
	void *param = (void *)((int *)request)[4];
	if (callback) {
		int *reply = (int *)malloc(8);
		if (!reply) {
			fn_006baac0(connection, "Out of memory.");
			return 1;
		}
		reply[0] = 0;
		reply[1] = id;
		int result = fn_006bfc20(connection, callback, param, reply, request, 0);
		if (result)
			return result;
	}
	fn_006bfa60(connection, request);
	return 0;
}
