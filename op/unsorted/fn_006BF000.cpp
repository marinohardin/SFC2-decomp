// Unit:      unsorted/fn_006BF000.cpp
// Functions: 0x006bf490 to 0x006bfe60, 26 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <stdlib.h>

// HYPOTHESIS: the outgoing message buffer starts at +0x1d8 in the connection.
void fn_006ba750(char *dest, const char *src, int size);
int fn_006bea60(void **connection, void *buffer, const char *text);
int fn_006bea90(void **connection, void *buffer, int value);

// FUNCTION: STARFLEETOP 0x006bf490
int fn_006bf490(void **connection, int profile, const char *message)
{
	int *state = (int *)*connection;
	char text[3501];
	fn_006ba750(text, message, sizeof(text));
	void *buffer = state + 0x1d8 / 4;
	fn_006bea60(connection, buffer, "\\bm\\");
	fn_006bea60(connection, buffer, "\\sesskey\\");
	fn_006bea90(connection, buffer, state[0x180 / 4]);
	fn_006bea60(connection, buffer, "\\t\\");
	fn_006bea90(connection, buffer, profile);
	fn_006bea60(connection, buffer, "\\msg\\");
	fn_006bea60(connection, buffer, text);
	fn_006bea60(connection, buffer, "\\final\\");
	return 0;
}

// FUNCTION: STARFLEETOP 0x006bf550
void fn_006bf550(int milliseconds)
{
	Sleep(milliseconds);
}

// FUNCTION: STARFLEETOP 0x006bf560
void fn_006bf560()
{
	WSADATA data;
	WSAStartup(MAKEWORD(1, 1), &data);
}

// HYPOTHESIS: the caller's blocking flag is inverted for FIONBIO.
// FUNCTION: STARFLEETOP 0x006bf590
int fn_006bf590(SOCKET socket, unsigned long blocking)
{
	blocking = !blocking;
	return ioctlsocket(socket, FIONBIO, &blocking) == 0;
}

struct fn_006bf5f0_table;
fn_006bf5f0_table *fn_006bf5f0(int size, int buckets, int count, int (*hash)(const void *, int), int (*compare)(const void *, const void *), void (*release)(void *));

// FUNCTION: STARFLEETOP 0x006bf5c0
fn_006bf5f0_table *fn_006bf5c0(int size, int buckets, int (*hash)(const void *, int), int (*compare)(const void *, const void *), void (*release)(void *))
{
	return fn_006bf5f0(size, buckets, 4, hash, compare, release);
}

struct fn_006c1510_pool;
fn_006c1510_pool *fn_006c1510(unsigned long size, unsigned long count, void (*param)(void *));

// HYPOTHESIS: the table stores a pool per bucket and three callbacks.
struct fn_006bf5f0_table
{
	fn_006c1510_pool **buckets;
	int count;
	void (*release)(void *);
	int (*hash)(const void *, int);
	int (*compare)(const void *, const void *);
};

// FUNCTION: STARFLEETOP 0x006bf5f0
fn_006bf5f0_table *fn_006bf5f0(int size, int buckets, int count, int (*hash)(const void *, int), int (*compare)(const void *, const void *), void (*release)(void *))
{
	fn_006bf5f0_table *table = (fn_006bf5f0_table *)malloc(sizeof(fn_006bf5f0_table));
	table->buckets = (fn_006c1510_pool **)malloc(buckets * sizeof(fn_006c1510_pool *));
	for (int i = 0; i < buckets; ++i)
		table->buckets[i] = fn_006c1510(size, count, release);
	table->count = buckets;
	table->release = release;
	table->compare = compare;
	table->hash = hash;
	return table;
}

void fn_006c1560(fn_006c1510_pool *pool);

// FUNCTION: STARFLEETOP 0x006bf660
void fn_006bf660(fn_006bf5f0_table *table)
{
	for (int i = 0; i < table->count; ++i)
		fn_006c1560(table->buckets[i]);
	free(table->buckets);
	free(table);
}

int fn_006c1780(fn_006c1510_pool *pool, const void *key, int (*compare)(const void *, const void *), int start, int flag);
void fn_006c15e0(fn_006c1510_pool *pool, void *element);
void fn_006c1750(fn_006c1510_pool *pool, void *element, int index);

// FUNCTION: STARFLEETOP 0x006bf6a0
void fn_006bf6a0(fn_006bf5f0_table *table, void *element)
{
	int bucket = table->hash(element, table->count);
	int index = fn_006c1780(table->buckets[bucket], element, table->compare, 0, 0);
	if (index == -1)
		fn_006c15e0(table->buckets[bucket], element);
	else
		fn_006c1750(table->buckets[bucket], element, index);
}

void fn_006c1730(fn_006c1510_pool *pool, int index);

// FUNCTION: STARFLEETOP 0x006bf700
int fn_006bf700(fn_006bf5f0_table *table, void *key)
{
	int bucket = table->hash(key, table->count);
	int index = fn_006c1780(table->buckets[bucket], key, table->compare, 0, 0);
	if (index == -1)
		return 0;
	fn_006c1730(table->buckets[bucket], index);
	return 1;
}

void *fn_006c15c0(fn_006c1510_pool *pool, int index);

// FUNCTION: STARFLEETOP 0x006bf750
void *fn_006bf750(fn_006bf5f0_table *table, void *key)
{
	int bucket = table->hash(key, table->count);
	int index = fn_006c1780(table->buckets[bucket], key, table->compare, 0, 0);
	if (index == -1)
		return 0;
	return fn_006c15c0(table->buckets[bucket], index);
}

void fn_006c1820(fn_006c1510_pool *pool, void (*func)(void *, void *), void *arg);

// FUNCTION: STARFLEETOP 0x006bf7a0
void fn_006bf7a0(fn_006bf5f0_table *table, void (*func)(void *, void *), void *arg)
{
	for (int i = 0; i < table->count; ++i)
		fn_006c1820(table->buckets[i], func, arg);
}

void *fn_006c1860(fn_006c1510_pool *pool, int (*func)(void *, void *), void *arg);

// FUNCTION: STARFLEETOP 0x006bf7e0
void *fn_006bf7e0(fn_006bf5f0_table *table, int (*func)(void *, void *), void *arg)
{
	for (int i = 0; i < table->count; ++i) {
		void *result = fn_006c1860(table->buckets[i], func, arg);
		if (result)
			return result;
	}
	return 0;
}

// HYPOTHESIS: a request linked at +0x408 in the connection, and a callback
// queued at +0x41c. The callback record carries the request ID, not its address.
struct fn_006bf930_request
{
	int type;
	void *data;
	int field_08;
	void *callback;
	void *param;
	int field_14;
	int id;
	int result;
	fn_006bf930_request *next;
};

struct fn_006bfc20_entry
{
	void *callback;
	void *param;
	void *data;
	int type;
	int id;
	fn_006bfc20_entry *next;
};

void fn_006baac0(void **connection, const char *message);
int fn_006bfc20(void **connection, void *callback, void *param, void *data, fn_006bf930_request *request, int type);

// FUNCTION: STARFLEETOP 0x006bf820
int fn_006bf820(void **connection, fn_006bf930_request *request)
{
	int *state = (int *)*connection;
	void *callback = request->callback;
	void *param = request->param;
	if (!callback)
		return 0;

	int *data;
	switch (request->type) {
	case 0: {
		data = (int *)malloc(8);
		if (!data) {
			fn_006baac0(connection, "Out of memory.");
			return 1;
		}
		data[0] = request->result;
		if (state[0x3fc / 4] == 0x201) {
			data[1] = state[0x188 / 4];
			state[0x188 / 4] = 0;
		}
		int result = fn_006bfc20(connection, callback, param, data, request, 0);
		if (result)
			return result;
		break;
	}
	case 1: {
		data = (int *)malloc(8);
		if (!data) {
			fn_006baac0(connection, "Out of memory.");
			return 1;
		}
		data[0] = request->result;
		int result = fn_006bfc20(connection, callback, param, data, request, 0);
		if (result)
			return result;
		break;
	}
	case 2: {
		data = (int *)malloc(0x10c);
		if (!data) {
			fn_006baac0(connection, "Out of memory.");
			return 1;
		}
		data[0] = request->result;
		int result = fn_006bfc20(connection, callback, param, data, request, 0);
		if (result)
			return result;
		break;
	}
	case 3: {
		data = (int *)malloc(16);
		if (!data) {
			fn_006baac0(connection, "Out of memory.");
			return 1;
		}
		data[0] = request->result;
		data[3] = 0;
		int result = fn_006bfc20(connection, callback, param, data, request, 0);
		if (result)
			return result;
		break;
	}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006bf930
int fn_006bf930(void **connection, int type, void *data, fn_006bf930_request **out, int flags, void *callback, void *param)
{
	int *state = (int *)*connection;
	fn_006bf930_request *request = (fn_006bf930_request *)malloc(sizeof(fn_006bf930_request));
	if (!request) {
		fn_006baac0(connection, "Out of memory.");
		return 1;
	}

	request->type = type;
	request->data = data;
	request->field_08 = flags;
	request->field_14 = 0;
	if (type == 0)
		request->id = 1;
	else {
		request->id = state[0x1f0 / 4]++;
		if (state[0x1f0 / 4] < 2)
			state[0x1f0 / 4] = 2;
	}
	request->result = 0;
	request->callback = callback;
	request->param = param;
	request->next = (fn_006bf930_request *)state[0x408 / 4];
	state[0x408 / 4] = (int)request;
	*out = request;
	return 0;
}

// FUNCTION: STARFLEETOP 0x006bf9e0
void fn_006bf9e0(void **connection, fn_006bf930_request *request)
{
	int *state = (int *)*connection;
	if (request->type == 3) {
		int *data = (int *)request->data;
		--state[0x1f4 / 4];
		shutdown(data[1], 2);
		closesocket(data[1]);
		free((void *)data[6]);
		data[6] = 0;
		free((void *)data[2]);
		data[2] = 0;
	}
	free(request->data);
	request->data = 0;
	free(request);
}

// FUNCTION: STARFLEETOP 0x006bfa60
void fn_006bfa60(void **connection, fn_006bf930_request *request)
{
	int *state = (int *)*connection;
	fn_006bf930_request *prev = 0;
	fn_006bf930_request *item = (fn_006bf930_request *)state[0x408 / 4];
	while (item) {
		if (item == request) {
			if (!prev)
				state[0x408 / 4] = (int)item->next;
			else
				prev->next = request->next;
			fn_006bf9e0(connection, request);
			return;
		}
		prev = item;
		item = item->next;
	}
}

// FUNCTION: STARFLEETOP 0x006bfac0
int fn_006bfac0(void **connection, fn_006bf930_request **out, int id)
{
	int *state = (int *)*connection;
	fn_006bf930_request *item = (fn_006bf930_request *)state[0x408 / 4];
	while (item) {
		if (item->id == id) {
			if (out)
				*out = item;
			return 1;
		}
		item = item->next;
	}
	if (out)
		*out = 0;
	return 0;
}

// FUNCTION: STARFLEETOP 0x006bfb10
int fn_006bfb10(void **connection)
{
	int *state = (int *)*connection;
	fn_006bf930_request *item = (fn_006bf930_request *)state[0x408 / 4];
	while (item) {
		if (item->field_08 && item->type != 3)
			return 1;
		item = item->next;
	}
	return 0;
}

int fn_006bb1d0(void **connection, fn_006bf930_request *request, const char *message);
int fn_006bdc80(void **connection, fn_006bf930_request *request, const char *message);
int fn_006be320(void **connection, fn_006bf930_request *request, const char *message);

// MATCH-ONLY: the diagnostic shares the folded return at 0x006c9980 with LogThreadEvent.
void LogThreadEvent(char *, long);
typedef void (*fn_006c9980_Message)(void **, const char *, ...);

// FUNCTION: STARFLEETOP 0x006bfb40
int fn_006bfb40(void **connection, fn_006bf930_request *request, const char *message)
{
	int result = 0;
	switch (request->type) {
	case 0:
		result = fn_006bb1d0(connection, request, message);
		break;
	case 1:
		result = fn_006bdc80(connection, request, message);
		break;
	case 2:
		result = fn_006be320(connection, request, message);
		break;
	default:
		((fn_006c9980_Message)LogThreadEvent)(connection, "gpiProcessOperation was passed an operation with an invalid type (%d)\n", request->type);
		break;
	}
	if (result)
		request->result = result;
	return result;
}

// FUNCTION: STARFLEETOP 0x006bfbb0
int fn_006bfbb0(void **connection, int result, int fatal)
{
	int *state = (int *)*connection;
	if (fatal == 1)
		state[0x400 / 4] = 1;
	void *callback = (void *)state[0x190 / 4];
	void *param = (void *)state[0x194 / 4];
	if (!callback)
		return 1;
	int *data = (int *)malloc(16);
	if (data) {
		data[0] = result;
		data[3] = fatal;
		data[1] = state[0x3fc / 4];
		data[2] = (int)state;
	}
	return fn_006bfc20(connection, callback, param, data, 0, 1);
}

// FUNCTION: STARFLEETOP 0x006bfc20
int fn_006bfc20(void **connection, void *callback, void *param, void *data, fn_006bf930_request *request, int type)
{
	fn_006bfc20_entry **state = (fn_006bfc20_entry **)*connection;
	fn_006bfc20_entry *entry = (fn_006bfc20_entry *)malloc(sizeof(fn_006bfc20_entry));
	if (!entry) {
		fn_006baac0(connection, "Out of memory.");
		return 1;
	}
	entry->callback = callback;
	entry->param = param;
	entry->data = data;
	if (request)
		entry->id = request->id;
	else
		entry->id = 0;
	entry->next = 0;
	entry->type = type;
	if (!state[0x41c / 4])
		state[0x41c / 4] = entry;
	if (state[0x420 / 4])
		state[0x420 / 4]->next = entry;
	state[0x420 / 4] = entry;
	return 0;
}

void fn_006bfdb0(void **connection, fn_006bfc20_entry *entry);

// HYPOTHESIS: runs the queued callbacks; a nonzero ID runs only that request's and the errors.
// FUNCTION: STARFLEETOP 0x006bfcb0
int fn_006bfcb0(void **connection, int id)
{
	fn_006bfc20_entry **state = (fn_006bfc20_entry **)*connection;
	fn_006bfc20_entry *entry;
	fn_006bfc20_entry *next;
	if (id) {
		fn_006bfc20_entry *head = state[0x41c / 4];
		fn_006bfc20_entry *tail = state[0x420 / 4];
		fn_006bfc20_entry *prev = 0;
		state[0x41c / 4] = 0;
		state[0x420 / 4] = 0;
		for (entry = head; entry; entry = next) {
			next = entry->next;
			if (entry->id == id || entry->type == 1) {
				if (prev)
					prev->next = next;
				else
					head = next;
				if (tail == entry)
					tail = prev;
				fn_006bfdb0(connection, entry);
			}
			else
				prev = entry;
		}
		if (state[0x41c / 4]) {
			state[0x420 / 4]->next = head;
			state[0x420 / 4] = tail;
		}
		else {
			state[0x41c / 4] = head;
			state[0x420 / 4] = tail;
		}
		return 0;
	}
	while (state[0x41c / 4]) {
		entry = state[0x41c / 4];
		state[0x41c / 4] = 0;
		state[0x420 / 4] = 0;
		for (; entry; entry = next) {
			next = entry->next;
			fn_006bfdb0(connection, entry);
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006bfdb0
void fn_006bfdb0(void **connection, fn_006bfc20_entry *entry)
{
	((void (*)(void **, void *, void *))entry->callback)(connection, entry->data, entry->param);
	if (entry->type == 2) {
		free(((void **)entry->data)[2]);
		((void **)entry->data)[2] = 0;
	}
	else if (entry->type == 3) {
		int *data = (int *)entry->data;
		for (int i = 0; i < data[14]; ++i) {
			free(((void **)data[15])[i]);
			((void **)data[15])[i] = 0;
		}
		free((void *)data[15]);
		data[15] = 0;
	}
	else if (entry->type == 4) {
		void **data = (void **)entry->data;
		free(data[3]);
		data[3] = 0;
	}
	free(entry->data);
	entry->data = 0;
	free(entry);
}

// HYPOTHESIS: peer[0] is a connection state, peer[3] the profile ID,
// and the buffers at +0x18 and +0x38 hold incoming and outgoing text.
int fn_006c07a0(void **connection, int *peer);
int fn_006ba8b0(void **connection, SOCKET socket, int *state);
int fn_006bde20(void **connection, int id, int **profile);
int fn_006be010(int *profile);
void fn_006bdea0(void **connection, int *profile);
int fn_006beac0(void **connection, SOCKET socket, void *buffer, int *count, int *closed, const char *tag);
int fn_006bebe0(void **connection, SOCKET socket, void *buffer, int *closed, int flag, const char *tag);
int fn_006c0750(void **connection, int *peer);

// FUNCTION: STARFLEETOP 0x006bfe60
int fn_006bfe60(void **connection, int *peer)
{
	int *state = (int *)*connection;
	int result;
	int closed;
	int status;
	int count;
	int *profile;
	int *other;
	int release;
	char *end;

	switch (peer[0]) {
	case 102:
		result = fn_006c07a0(connection, peer);
		if (result)
			return result;
		break;
	case 103:
		result = fn_006ba8b0(connection, peer[2], &status);
		if (result)
			return result;
		if (status == 4)
			goto failed;
		if (status != 3)
			break;
		release = 1;
		if (!fn_006bde20(connection, peer[3], &profile))
			goto failed;
		fn_006bea60(connection, peer + 14, "\\auth\\");
		fn_006bea60(connection, peer + 14, "\\pid\\");
		fn_006bea90(connection, peer + 14, state[0x188 / 4]);
		fn_006bea60(connection, peer + 14, "\\nick\\");
		fn_006bea60(connection, peer + 14, (char *)state + 0x10c);
		fn_006bea60(connection, peer + 14, "\\sig\\");
		fn_006bea60(connection, peer + 14, (char *)profile[6]);
		fn_006bea60(connection, peer + 14, "\\final\\");
		for (other = (int *)state[0x418 / 4]; other; other = (int *)other[20]) {
			if (other[3] == peer[3] && other != peer && other[0] <= 103)
				release = 0;
		}
		if (release) {
			free((void *)profile[6]);
			profile[6] = 0;
			if (fn_006be010(profile))
				fn_006bdea0(connection, profile);
		}
		peer[0] = 104;
		break;
	case 104:
		result = fn_006beac0(connection, peer[2], peer + 6, &count, &closed, "PR");
		if (result)
			return result;
		end = strstr((char *)peer[6], "\\final\\");
		if (end) {
			*end = 0;
			if (!strncmp((char *)peer[6], "\\anack\\", 7)) {
				if (++peer[5] > 1) {
					fn_006baac0(connection, "Error getting buddy authorization.");
					return 3;
				}
				result = fn_006c0750(connection, peer);
				if (result)
					return result;
			}
			else if (strncmp((char *)peer[6], "\\aack\\", 6)) {
				fn_006baac0(connection, "Error parsing buddy message.");
				return 3;
			}
			peer[0] = 105;
			peer[8] = 0;
		}
		break;
	}
	if (peer[16] > 0) {
		result = fn_006bebe0(connection, peer[2], peer + 14, &closed, 1, "PR");
		if (result)
			return result;
		if (closed)
			peer[0] = 106;
	}
	return 0;

failed:
	fn_006baac0(connection, "Error connecting to a peer.");
	return 3;
}
