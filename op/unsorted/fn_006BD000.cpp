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

// FUNCTION: STARFLEETOP 0x006bd180
int fn_006bd180(const void *entry, int buckets)
{
	return *(const int *)entry % buckets;
}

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

// Reads one "key=value" line; each part must fit in 512 bytes.
// FUNCTION: STARFLEETOP 0x006bd280
int fn_006bd280(void **connection, int *failed, char *key, char *value)
{
	int *state = (int *)*connection;
	FILE *file = (FILE *)state[0x404 / 4];
	int i = 0;
	int ch;
	do {
		if (i == 512) {
			*failed = 1;
			return 0;
		}
		ch = fgetc(file);
		if (ch == EOF || ch == '\n') {
			*failed = 1;
			return 0;
		}
		key[i++] = (char)ch;
	} while (ch != '=');
	key[--i] = 0;
	if (!i) {
		*failed = 1;
		return 0;
	}
	i = 0;
	do {
		if (i == 512) {
			*failed = 1;
			return 0;
		}
		ch = fgetc(file);
		if (ch == EOF)
			ch = '\n';
		value[i++] = (char)ch;
	} while (ch != '\n');
	value[i - 1] = 0;
	*failed = 0;
	return 0;
}

#include <ctype.h>
void fn_006ba750(char *dest, const char *src, int size);
int *fn_006bdd80(void **connection, int id);
// MATCH-ONLY: diagnostic shares the folded return at 0x006c9980.
void LogThreadEvent(char *, long);
typedef void (*fn_006bd330_Message)(void **, const char *, ...);

#include "fn_006be190_info.h"

int fn_006be890(void **connection, int *profile, fn_006be190_info *info);

// FUNCTION: STARFLEETOP 0x006bd330
int fn_006bd330(void **connection, int *done)
{
	int *state = (int *)*connection;
	FILE *file = (FILE *)state[0x404 / 4];
	int record[7];
	fn_006be190_info info;
	char nick[31], email[51], first[31], last[31], homepage[76];
	char key[256], value[256];
	int valid = 0, failed, result;
	memset(record, 0, sizeof(record));
	memset(&info, 0, sizeof(info));
	info.nick = nick;
	info.email = email;
	info.first = first;
	info.last = last;
	info.homepage = homepage;
	nick[0] = 0;
	email[0] = 0;
	first[0] = 0;
	last[0] = 0;
	homepage[0] = 0;
	int ch;
	do {
		ch = fgetc(file);
		if (ch == EOF) {
			*done = 1;
			return 0;
		}
	} while (ch != '[');
	if (fscanf(file, "%d]\n", &record[0]) != 1) {
		*done = 1;
		return 0;
	}
	((fn_006bd330_Message)LogThreadEvent)(connection, "Reading profile %d from disk cache:\n", record[0]);
	do {
		result = fn_006bd280(connection, &failed, key, value);
		if (result)
			return result;
		if (failed)
			break;
		((fn_006bd330_Message)LogThreadEvent)(connection, "%d: %s=%s\n", record[0], key, value);
		if (!strcmp(key, "userid"))
			record[1] = atoi(value);
		else if (!strcmp(key, "nick"))
			fn_006ba750(info.nick, value, 31);
		else if (!strcmp(key, "email"))
			fn_006ba750(info.email, value, 51);
		else if (!strcmp(key, "firstname"))
			fn_006ba750(info.first, value, 31);
		else if (!strcmp(key, "lastname"))
			fn_006ba750(info.last, value, 31);
		else if (!strcmp(key, "homepage"))
			fn_006ba750(info.homepage, value, 76);
		else if (!strcmp(key, "icquin"))
			info.icq = atoi(value);
		else if (!strcmp(key, "zipcode"))
			fn_006ba750(info.zip, value, 11);
		else if (!strcmp(key, "countrycode"))
			fn_006ba750(info.country, value, 3);
		else if (!strcmp(key, "birthday"))
			info.day = atoi(value);
		else if (!strcmp(key, "birthmonth"))
			info.month = atoi(value);
		else if (!strcmp(key, "birthyear"))
			info.year = atoi(value);
		else if (!strcmp(key, "sex")) {
			if (toupper(value[0]) == 'M')
				info.sex = 0x500;
			else if (toupper(value[1] == 'F'))
				info.sex = 0x501;
			else
				info.sex = 0x502;
		}
		else if (!strcmp(key, "publicmask"))
			info.mask = atoi(value);
		else if (!strcmp(key, "valid"))
			valid = atoi(value);
		else
			((fn_006bd330_Message)LogThreadEvent)(connection, "Unrecognized key: %s=%s\n", key, value);
	} while (!failed);
	int *profile = fn_006bdd80(connection, record[0]);
	if (profile) {
		memcpy(profile, record, sizeof(record));
		if (valid)
			fn_006be890(connection, profile, &info);
	}
	*done = 0;
	return 0;
}

// FUNCTION: STARFLEETOP 0x006bda10
int fn_006bda10(void **connection)
{
	int failed;
	int result = fn_006bd200(connection, 0, &failed);
	if (result)
		return result;
	if (failed) {
		((fn_006bd330_Message)LogThreadEvent)(connection, "Failed to open the disk cache file.\n");
		return 0;
	}
	int count = 0;
	for (;;) {
		result = fn_006bd330(connection, &failed);
		if (result)
			return result;
		if (failed)
			break;
		count++;
	}
	((fn_006bd330_Message)LogThreadEvent)(connection, "Loaded %d profiles from disk cache.\n", count);
	fn_006bd250(connection);
	return 0;
}

int fn_006bdfb0(void **connection, int (*callback)(void **, int *, void *), void *param);

// MATCH-ONLY: called through a plain function type, fprintf keeps the original's merged stack cleanup.
typedef int (*fn_006bdaa0_Print)(FILE *, const char *, ...);

// FUNCTION: STARFLEETOP 0x006bdaa0
int fn_006bdaa0(void **connection, int *profile, void *param)
{
	int *state = (int *)*connection;
	FILE *file = (FILE *)state[0x404 / 4];
	((fn_006bdaa0_Print)fprintf)(file, "[%d]\n", profile[0]);
	if (profile[1])
		((fn_006bdaa0_Print)fprintf)(file, "userid=%d\n", profile[1]);
	if (profile[3]) {
		((fn_006bdaa0_Print)fprintf)(file, "valid=1\n");
		((fn_006bdaa0_Print)fprintf)(file, "nick=%s\n", ((fn_006be190_info *)profile[3])->nick);
		((fn_006bdaa0_Print)fprintf)(file, "firstname=%s\n", ((fn_006be190_info *)profile[3])->first);
		((fn_006bdaa0_Print)fprintf)(file, "lastname=%s\n", ((fn_006be190_info *)profile[3])->last);
		((fn_006bdaa0_Print)fprintf)(file, "homepage=%s\n", ((fn_006be190_info *)profile[3])->homepage);
		((fn_006bdaa0_Print)fprintf)(file, "icquin=%d\n", ((fn_006be190_info *)profile[3])->icq);
		((fn_006bdaa0_Print)fprintf)(file, "zipcode=%s\n", ((fn_006be190_info *)profile[3])->zip);
		((fn_006bdaa0_Print)fprintf)(file, "countrycode=%s\n", ((fn_006be190_info *)profile[3])->country);
		((fn_006bdaa0_Print)fprintf)(file, "birthday=%d\n", ((fn_006be190_info *)profile[3])->day);
		((fn_006bdaa0_Print)fprintf)(file, "birthmonth=%d\n", ((fn_006be190_info *)profile[3])->month);
		((fn_006bdaa0_Print)fprintf)(file, "birthyear=%d\n", ((fn_006be190_info *)profile[3])->year);
		if (((fn_006be190_info *)profile[3])->sex == 0x500)
			((fn_006bdaa0_Print)fprintf)(file, "sex=Male\n");
		if (((fn_006be190_info *)profile[3])->sex == 0x501)
			((fn_006bdaa0_Print)fprintf)(file, "sex=Female\n");
		if (((fn_006be190_info *)profile[3])->sex == 0x502)
			((fn_006bdaa0_Print)fprintf)(file, "sex=Pat\n");
		((fn_006bdaa0_Print)fprintf)(file, "publicmask=%d\n", ((fn_006be190_info *)profile[3])->mask);
	}
	((fn_006bdaa0_Print)fprintf)(file, "\n");
	return 1;
}

// FUNCTION: STARFLEETOP 0x006bdc30
int fn_006bdc30(void **connection)
{
	int failed;
	int result = fn_006bd200(connection, 1, &failed);
	if (result)
		return result;
	if (failed) {
		((fn_006bd330_Message)LogThreadEvent)(connection, "Failed to open the disk cache file.\n");
		return 0;
	}
	fn_006bdfb0(connection, fn_006bdaa0, 0);
	fn_006bd250(connection);
	return 0;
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

void fn_006bf6a0(fn_006bf5f0_table *table, void *element);
int fn_006bde20(void **connection, int id, int **profile);

// FUNCTION: STARFLEETOP 0x006bdd80
int *fn_006bdd80(void **connection, int id)
{
	int *table = (int *)*connection + 0x40c / 4;
	int *profile;
	if (id <= 0)
		return NULL;
	if (fn_006bde20(connection, id, &profile))
		return profile;
	int record[7];
	memset(record, 0, sizeof(record));
	record[0] = id;
	record[1] = 0;
	record[3] = 0;
	record[4] = 0;
	record[6] = 0;
	record[5] = 0;
	fn_006bf6a0((fn_006bf5f0_table *)table[0], record);
	table[1]++;
	if (fn_006bde20(connection, id, &profile))
		return profile;
	return NULL;
}

void *fn_006bf750(fn_006bf5f0_table *table, void *key);

// HYPOTHESIS: the callback compares only the first field of a seven-word profile.
// FUNCTION: STARFLEETOP 0x006bde20
int fn_006bde20(void **connection, int id, int **profile)
{
	int *state = (int *)*connection;
	int key[7];
	key[0] = id;
	int *entry = (int *)fn_006bf750((fn_006bf5f0_table *)state[0x40c / 4], key);
	if (profile)
		*profile = entry;
	return entry != 0;
}

int fn_006bf700(fn_006bf5f0_table *table, void *key);

// FUNCTION: STARFLEETOP 0x006bde60
void fn_006bde60(void **connection, int id)
{
	int *state = (int *)*connection;
	int *profile;
	if (fn_006bde20(connection, id, &profile))
		fn_006bf700((fn_006bf5f0_table *)state[0x40c / 4], profile);
}

// FUNCTION: STARFLEETOP 0x006bdea0
void fn_006bdea0(void **connection, int *profile)
{
	int *state = (int *)*connection;
	fn_006bf700((fn_006bf5f0_table *)state[0x40c / 4], profile);
}

int fn_006bdf10(void **connection, int *profile, void *param);

// HYPOTHESIS: the callback fills the output and marks the search complete.
struct fn_006bdec0_search {
	const char *nick;
	const char *email;
	int **out;
	int found;
};

// FUNCTION: STARFLEETOP 0x006bdec0
int fn_006bdec0(void **connection, const char *nick, const char *email, int **out)
{
	fn_006bdec0_search search;
	search.nick = nick;
	search.email = email;
	search.out = out;
	search.found = 0;
	fn_006bdfb0(connection, fn_006bdf10, &search);
	if (!search.found)
		*out = NULL;
	return 0;
}

// FUNCTION: STARFLEETOP 0x006bdf10
int fn_006bdf10(void **connection, int *profile, void *param)
{
	fn_006bdec0_search *search = (fn_006bdec0_search *)param;
	fn_006be190_info *info = (fn_006be190_info *)profile[3];
	if (info && !strcmp(search->nick, info->nick) && !strcmp(search->email, info->email)) {
		*search->out = profile;
		search->found = 1;
		return 0;
	}
	return 1;
}

int fn_006bdff0(void *entry, void *context);
void *fn_006bf7e0(fn_006bf5f0_table *table, int (*func)(void *, void *), void *arg);

// HYPOTHESIS: the traversal adapter takes the connection, function and argument in that order.
struct fn_006bdfb0_context {
	void **connection;
	int (*callback)(void **, int *, void *);
	void *param;
};

// FUNCTION: STARFLEETOP 0x006bdfb0
int fn_006bdfb0(void **connection, int (*callback)(void **, int *, void *), void *param)
{
	int *state = (int *)*connection;
	fn_006bdfb0_context context;
	context.connection = connection;
	context.callback = callback;
	context.param = param;
	return !fn_006bf7e0((fn_006bf5f0_table *)state[0x40c / 4], fn_006bdff0, &context);
}

// FUNCTION: STARFLEETOP 0x006bdff0
int fn_006bdff0(void *entry, void *context)
{
	fn_006bdfb0_context *search = (fn_006bdfb0_context *)context;
	return search->callback(search->connection, (int *)entry, search->param);
}
