// Unit:      unsorted/fn_006BE000.cpp
// Functions: 0x006be010 to 0x006bee50, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <winsock.h>
#include "fn_006be190_info.h"
#include "fn_006bbda0_callback.h"

// FUNCTION: STARFLEETOP 0x006be010
int fn_006be010(int *profile)
{
	return profile && !profile[3] && !profile[2] && !profile[6] && !profile[4];
}

// FUNCTION: STARFLEETOP 0x006be040
int fn_006be040(int day, int month, int year)
{
	if (!day && !month && !year)
		return 1;
	if (day < 0 || month < 0 || year < 0)
		return 0;
	switch (month) {
	case 0:
		if (day)
			return 0;
		break;
	case 1:
	case 3:
	case 5:
	case 7:
	case 8:
	case 10:
	case 12:
		if (day > 31)
			return 0;
		break;
	case 4:
	case 6:
	case 9:
	case 11:
		if (day > 30)
			return 0;
		break;
	case 2:
		if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) {
			if (day > 29)
				return 0;
		}
		else if (day > 28)
			return 0;
		break;
	default:
		return 0;
	}
	if (year < 1900 || year > 2079)
		return 0;
	if (year == 2079 && (month > 6 || (month == 6 && day > 6)))
		return 0;
	return 1;
}

void fn_006baac0(void **connection, const char *message);

// FUNCTION: STARFLEETOP 0x006be130
int fn_006be130(void **connection, int packed, int *day, int *month, int *year)
{
	int d = (packed >> 24) & 255;
	int m = (packed >> 16) & 255;
	int y = packed & 65535;
	if (!fn_006be040(d, m, y)) {
		fn_006baac0(connection, "Invalid date.");
		return 2;
	}
	*day = d;
	*month = m;
	*year = y;
	return 0;
}

// HYPOTHESIS: the reply holds the cache block's fields, with its strings in place; +0 and +4 are not
// written here.
struct fn_006be190_reply {
	int field_0, field_4;
	char nick[31], email[51], first[31], last[31], homepage[76];
	int icq;
	char zip[11], country[3];
	int day, month, year, sex, mask;
};

// FUNCTION: STARFLEETOP 0x006be190
void fn_006be190(fn_006be190_info *info, fn_006be190_reply *reply)
{
	if (info->nick)
		strcpy(reply->nick, info->nick);
	else
		reply->nick[0] = 0;
	if (info->email)
		strcpy(reply->email, info->email);
	else
		reply->email[0] = 0;
	if (info->first)
		strcpy(reply->first, info->first);
	else
		reply->first[0] = 0;
	if (info->last)
		strcpy(reply->last, info->last);
	else
		reply->last[0] = 0;
	if (info->homepage)
		strcpy(reply->homepage, info->homepage);
	else
		reply->homepage[0] = 0;
	reply->icq = info->icq;
	strcpy(reply->zip, info->zip);
	strcpy(reply->country, info->country);
	reply->day = info->day;
	reply->month = info->month;
	reply->year = info->year;
	reply->sex = info->sex;
	reply->mask = info->mask;
}

struct fn_006bf930_request;
int fn_006ba780(void **connection, const char *message, int report);
int fn_006ba840(void **connection, const char *text, const char *key, char *value, int length);
void fn_006baa90(void **connection, int code, const char *message);
int fn_006bfbb0(void **connection, int result, int fatal);
int fn_006bfc20(void **connection, void *callback, void *param, void *data, fn_006bf930_request *request, int type);
void fn_006bfa60(void **connection, fn_006bf930_request *request);
int fn_006bde20(void **connection, int id, int **profile);
int *fn_006bdd80(void **connection, int id);
int fn_006be890(void **connection, int *profile, fn_006be190_info *info);

// FUNCTION: STARFLEETOP 0x006be320
int fn_006be320(void **connection, fn_006bf930_request *request, const char *message)
{
	int *state = (int *)*connection;
	int *profile;
	fn_006be190_info info;
	char text[64];
	char nick[31], email[51], first[31], last[31], homepage[76];
	int id;
	int result;
	if (fn_006ba780(connection, message, 1))
		return 4;
	if (strncmp(message, "\\pi\\", 4)) {
		fn_006baa90(connection, 1, "Unexpected data was received from the server.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	if (!fn_006ba840(connection, message, "\\profileid\\", text, sizeof(text))) {
		fn_006baa90(connection, 1, "Unexpected data was received from the server.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	id = atoi(text);
	fn_006bde20(connection, id, &profile);
	memset(&info, 0, sizeof(info));
	info.nick = nick;
	info.email = email;
	info.first = first;
	info.last = last;
	info.homepage = homepage;
	if (!fn_006ba840(connection, message, "\\nick\\", info.nick, 31))
		info.nick[0] = 0;
	if (!fn_006ba840(connection, message, "\\email\\", info.email, 51))
		info.email[0] = 0;
	if (!fn_006ba840(connection, message, "\\firstname\\", info.first, 31))
		info.first[0] = 0;
	if (!fn_006ba840(connection, message, "\\lastname\\", info.last, 31))
		info.last[0] = 0;
	if (!fn_006ba840(connection, message, "\\icquin\\", text, sizeof(text)))
		info.icq = -1;
	else
		info.icq = atoi(text);
	if (!fn_006ba840(connection, message, "\\homepage\\", info.homepage, 76))
		info.homepage[0] = 0;
	if (!fn_006ba840(connection, message, "\\zipcode\\", info.zip, 11))
		info.zip[0] = 0;
	if (!fn_006ba840(connection, message, "\\countrycode\\", info.country, 3))
		info.country[0] = 0;
	if (!fn_006ba840(connection, message, "\\birthday\\", text, sizeof(text))) {
		info.day = 0;
		info.month = 0;
		info.year = 0;
	}
	else {
		result = fn_006be130(connection, atoi(text), &info.day, &info.month, &info.year);
		if (result)
			return result;
	}
	if (!fn_006ba840(connection, message, "\\sex\\", text, sizeof(text)))
		info.sex = 0x502;
	else if (text[0] == '0')
		info.sex = 0x500;
	else if (text[0] == '1')
		info.sex = 0x501;
	else
		info.sex = 0x502;
	if (!fn_006ba840(connection, message, "\\pmask\\", text, sizeof(text)))
		info.mask = -1;
	else
		info.mask = atoi(text);
	if (!fn_006ba840(connection, message, "\\sig\\", text, sizeof(text))) {
		fn_006baa90(connection, 1, "Unexpected data was received from the server.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	int *entry = (int *)state[0x418 / 4];
	int save = state[0x100 / 4];
	for (; entry; entry = (int *)entry[0x50 / 4]) {
		if (entry[3] == id && entry[0] == 0x65) {
			if (!profile)
				profile = fn_006bdd80(connection, id);
			entry[0] = 0x66;
			save = 1;
		}
	}
	if (!profile && state[0x100 / 4])
		profile = fn_006bdd80(connection, id);
	if (save) {
		free((void *)profile[6]);
		profile[6] = 0;
		profile[6] = (int)_strdup(text);
	}
	if (state[0x100 / 4])
		fn_006be890(connection, profile, &info);
	fn_006bbda0_callback callback;
	callback.function = (void *)((int *)request)[3];
	callback.param = (void *)((int *)request)[4];
	if (callback.function) {
		fn_006be190_reply *reply = (fn_006be190_reply *)malloc(sizeof(fn_006be190_reply));
		if (!reply) {
			fn_006baac0(connection, "Out of memory.");
			return 1;
		}
		fn_006be190(&info, reply);
		reply->field_0 = 0;
		reply->field_4 = id;
		result = fn_006bfc20(connection, callback.function, callback.param, reply, request, 0);
		if (result)
			return result;
	}
	fn_006bfa60(connection, request);
	return 0;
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

// FUNCTION: STARFLEETOP 0x006be810
int fn_006be810(void **connection, int profile, int id)
{
	int *state = (int *)*connection;
	void *buffer = state + 0x1d8 / 4;
	fn_006bea60(connection, buffer, "\\getprofile\\\\sesskey\\");
	fn_006bea90(connection, buffer, state[0x180 / 4]);
	fn_006bea60(connection, buffer, "\\profileid\\");
	fn_006bea90(connection, buffer, profile);
	fn_006bea60(connection, buffer, "\\id\\");
	fn_006bea90(connection, buffer, id);
	fn_006bea60(connection, buffer, "\\final\\");
	return 0;
}

void fn_006be930(int *profile);

// FUNCTION: STARFLEETOP 0x006be890
int fn_006be890(void **connection, int *profile, fn_006be190_info *info)
{
	int *state = (int *)*connection;
	if (!state[0x100 / 4])
		return 1;
	fn_006be930(profile);
	profile[3] = (int)malloc(sizeof(fn_006be190_info));
	if (profile[3]) {
		*(fn_006be190_info *)profile[3] = *info;
		((fn_006be190_info *)profile[3])->nick = _strdup(info->nick);
		((fn_006be190_info *)profile[3])->email = _strdup(info->email);
		((fn_006be190_info *)profile[3])->first = _strdup(info->first);
		((fn_006be190_info *)profile[3])->last = _strdup(info->last);
		((fn_006be190_info *)profile[3])->homepage = _strdup(info->homepage);
	}
	return profile[3] != 0;
}

void fn_006baac0(void **connection, const char *message);

// HYPOTHESIS: the cache block begins with five separately allocated strings.
// FUNCTION: STARFLEETOP 0x006be930
void fn_006be930(int *profile)
{
	if (profile[3]) {
		free(((char **)profile[3])[0]);
		((char **)profile[3])[0] = NULL;
		free(((char **)profile[3])[1]);
		((char **)profile[3])[1] = NULL;
		free(((char **)profile[3])[2]);
		((char **)profile[3])[2] = NULL;
		free(((char **)profile[3])[3]);
		((char **)profile[3])[3] = NULL;
		free(((char **)profile[3])[4]);
		((char **)profile[3])[4] = NULL;
		free((void *)profile[3]);
		profile[3] = 0;
	}
}

// HYPOTHESIS: the first three buffer fields hold data, capacity and used length.
struct fn_006be9b0_buffer {
	char *data;
	int capacity;
	int length;
	int offset;
};

// FUNCTION: STARFLEETOP 0x006be9b0
int fn_006be9b0(void **connection, void *buffer, const char *text, int length)
{
	if (!text)
		return 0;
	fn_006be9b0_buffer *b = (fn_006be9b0_buffer *)buffer;
	int capacity = b->capacity;
	int used = b->length;
	char *data = b->data;
	if (capacity - used < length) {
		capacity += length < 4096 ? 4096 : length;
		data = (char *)realloc(data, capacity + 1);
		if (!data) {
			fn_006baac0(connection, "Out of memory.");
			return 1;
		}
	}
	char *dest = data + used;
	memcpy(dest, text, length);
	dest[length] = 0;
	b->length += length;
	b->capacity = capacity;
	b->data = data;
	return 0;
}

// FUNCTION: STARFLEETOP 0x006bea60
int fn_006bea60(void **connection, void *buffer, const char *text)
{
	return fn_006be9b0(connection, buffer, text, strlen(text));
}

// FUNCTION: STARFLEETOP 0x006bea90
int fn_006bea90(void **connection, void *buffer, int value)
{
	char text[16];
	sprintf(text, "%d", value);
	return fn_006bea60(connection, buffer, text);
}

// MATCH-ONLY: the diagnostics share the folded return at 0x006c9980.
void LogThreadEvent(char *, long);
typedef void (*fn_006beac0_Message)(void **, const char *, ...);

// FUNCTION: STARFLEETOP 0x006beac0
int fn_006beac0(void **connection, unsigned int socket, void *buffer, int *count, int *closed, const char *tag)
{
	fn_006be9b0_buffer *b = (fn_006be9b0_buffer *)buffer;
	char *data = b->data;
	int capacity = b->capacity;
	int used = b->length;
	int total = 0;
	int done = 0;
	int result;
	do {
		if (used + 4096 > capacity) {
			capacity = used + 4096;
			data = (char *)realloc(data, capacity + 1);
			if (!data) {
				fn_006baac0(connection, "Out of memory.");
				return 1;
			}
		}
		result = recv(socket, data + used, capacity - used, 0);
		if (result == SOCKET_ERROR) {
			if (WSAGetLastError() != WSAEWOULDBLOCK) {
				fn_006baac0(connection, "There was an error reading from a socket.");
				return 3;
			}
		}
		else if (result == 0) {
			done = 1;
			((fn_006beac0_Message)LogThreadEvent)(connection, "RECVXXXX(%s): Connection closed\n", tag);
		}
		else {
			used += result;
			total += result;
		}
		data[used] = 0;
	} while (result != SOCKET_ERROR && !done);
	b->data = data;
	b->length = used;
	b->capacity = capacity;
	*count = total;
	*closed = done;
	return 0;
}

void fn_006baa90(void **connection, int code, const char *message);
int fn_006bfbb0(void **connection, int result, int fatal);

// FUNCTION: STARFLEETOP 0x006bebe0
int fn_006bebe0(void **connection, unsigned int socket, void *buffer, int *closed, int flag, const char *tag)
{
	fn_006be9b0_buffer *b = (fn_006be9b0_buffer *)buffer;
	char *data = b->data;
	int length = b->length;
	int offset = b->offset;
	int remaining = length - offset;
	int sent = 0;
	int done = 0;
	int result;
	if (!remaining)
		return 0;
	do {
		result = send(socket, &data[offset + sent], remaining, 0);
		if (result == SOCKET_ERROR) {
			if (WSAGetLastError() != WSAEWOULDBLOCK) {
				fn_006baa90(connection, 5, "There was an error sending on a socket.");
				fn_006bfbb0(connection, 3, 0);
				return 3;
			}
		}
		else if (result == 0) {
			((fn_006beac0_Message)LogThreadEvent)(connection, "SENDXXXX(%s): Connection closed\n", tag);
			done = 1;
		}
		else {
			remaining -= result;
			sent += result;
		}
	} while (result != SOCKET_ERROR && result != 0 && remaining > 0);
	if (flag) {
		if (sent > 0) {
			memmove(data, data + sent, remaining + 1);
			length -= sent;
		}
	}
	else
		offset += sent;
	b->length = length;
	b->offset = offset;
	*closed = done;
	return 0;
}

int fn_006ba840(void **connection, const char *text, const char *key, char *value, int length);

// FUNCTION: STARFLEETOP 0x006bece0
int fn_006bece0(void *connection, char **buffer, char **message)
{
	fn_006be9b0_buffer *b = (fn_006be9b0_buffer *)buffer;
	char text[16];
	char *end = strchr(b->data, '\n');
	if (end) {
		if (strncmp(end - 5, "\\msg\\", 5) != 0)
			return 3;
		*end = 0;
		if (strncmp(b->data, "\\m\\1", 4) != 0)
			return 3;
		if (!fn_006ba840((void **)connection, b->data, "\\len\\", text, sizeof(text)))
			return 3;
		int length = atoi(text) + 1;
		if (b->length > end - b->data + length) {
			if (end[length])
				return 3;
			char *copy = (char *)malloc(length);
			if (!copy) {
				fn_006baac0((void **)connection, "Out of memory.");
				return 1;
			}
			memcpy(copy, end + 1, length);
			*message = copy;
			b->length += b->data - length - end - 1;
			memcpy(b->data, end + length + 1, b->length);
		}
		else {
			*end = '\n';
			*message = NULL;
		}
	}
	return 0;
}

void fn_006ba750(char *dest, const char *src, int size);

// HYPOTHESIS: the records handed to the callbacks; only their offsets and sizes are proved.
struct fn_006bee50_message {
	int id, date;
	char *text;
};

struct fn_006bee50_request {
	int id, date;
	char reason[1028];
};

struct fn_006bee50_status {
	int id, date, index;
};

struct fn_006bee50_reply {
	int id, value;
};

// HYPOTHESIS: a buddy's status, held at +8 of its profile entry.
struct fn_006bee50_buddy {
	int index;
	int status;
	char *statusText;
	char *location;
	unsigned int address;
	int port;
};

// The callbacks are pairs from +0x190 in the connection.
// FUNCTION: STARFLEETOP 0x006bee50
int fn_006bee50(void **connection, char *message)
{
	int *state = (int *)*connection;
	char text[4096];
	char value[16];
	char string[256];
	fn_006bbda0_callback callback;
	int *profile;
	fn_006bee50_buddy *buddy;
	char *found;
	int type;
	int id;
	int date;
	int port;
	int result;

	if (!fn_006ba840(connection, message, "\\bm\\", text, sizeof(text))) {
		fn_006baa90(connection, 1, "Unexpected data was received from the server.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	type = atoi(text);
	if (!fn_006ba840(connection, message, "\\f\\", text, sizeof(text))) {
		fn_006baa90(connection, 1, "Unexpected data was received from the server.");
		fn_006bfbb0(connection, 3, 1);
		return 3;
	}
	id = atoi(text);
	if (!fn_006ba840(connection, message, "\\date\\", text, sizeof(text)))
		date = time(NULL);
	else
		date = atoi(text);
	switch (type) {
	case 1:
		callback = ((fn_006bbda0_callback *)(state + 0x190 / 4))[3];
		if (callback.function) {
			fn_006bee50_message *arg = (fn_006bee50_message *)malloc(sizeof(fn_006bee50_message));
			if (!arg) {
				fn_006baac0(connection, "Out of memory.");
				return 1;
			}
			if (!fn_006ba840(connection, message, "\\msg\\", text, sizeof(text))) {
				fn_006baa90(connection, 1, "Unexpected data was received from the server.");
				fn_006bfbb0(connection, 3, 1);
				return 3;
			}
			arg->text = (char *)malloc(strlen(text) + 1);
			if (!arg->text) {
				fn_006baac0(connection, "Out of memory.");
				return 1;
			}
			strcpy(arg->text, text);
			arg->id = id;
			arg->date = date;
			result = fn_006bfc20(connection, callback.function, callback.param, arg, 0, 2);
			if (result)
				return result;
		}
		break;
	case 2:
		profile = fn_006bdd80(connection, id);
		if (!profile) {
			fn_006baac0(connection, "Out of memory.");
			return 1;
		}
		if (!fn_006ba840(connection, message, "\\msg\\", text, sizeof(text))) {
			fn_006baa90(connection, 1, "Unexpected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		found = strstr(text, "|signed|");
		if (!found) {
			fn_006baa90(connection, 1, "Unexpected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		*found = 0;
		found += 8;
		if (strlen(found) != 32) {
			fn_006baa90(connection, 1, "Unexpected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		free((void *)profile[4]);
		profile[4] = 0;
		profile[4] = (int)_strdup(found);
		profile[5]++;
		callback = ((fn_006bbda0_callback *)(state + 0x190 / 4))[1];
		if (callback.function) {
			fn_006bee50_request *arg = (fn_006bee50_request *)malloc(sizeof(fn_006bee50_request));
			if (!arg) {
				fn_006baac0(connection, "Out of memory.");
				return 1;
			}
			fn_006ba750(arg->reason, text, 1025);
			arg->id = id;
			arg->date = date;
			result = fn_006bfc20(connection, callback.function, callback.param, arg, 0, 6);
			if (result)
				return result;
		}
		break;
	case 100:
		profile = fn_006bdd80(connection, id);
		if (!profile) {
			fn_006baac0(connection, "Out of memory.");
			return 1;
		}
		if (!profile[2]) {
			profile[2] = (int)malloc(sizeof(fn_006bee50_buddy));
			if (!profile[2]) {
				fn_006baac0(connection, "Out of memory.");
				return 1;
			}
			memset((void *)profile[2], 0, sizeof(fn_006bee50_buddy));
			((fn_006bee50_buddy *)profile[2])->index = state[0x414 / 4]++;
		}
		buddy = (fn_006bee50_buddy *)profile[2];
		if (!fn_006ba840(connection, message, "\\msg\\", text, sizeof(text))) {
			fn_006baa90(connection, 1, "Unexpected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		if (!fn_006ba840(connection, text, "|s|", value, sizeof(value))) {
			fn_006baa90(connection, 1, "Unexpected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		buddy->status = atoi(value);
		free(buddy->statusText);
		buddy->statusText = NULL;
		if (!fn_006ba840(connection, text, "|ss|", string, sizeof(string)))
			string[0] = 0;
		buddy->statusText = _strdup(string);
		if (!buddy->statusText) {
			fn_006baac0(connection, "Out of memory.");
			return 1;
		}
		free(buddy->location);
		buddy->location = NULL;
		if (!fn_006ba840(connection, text, "|ls|", string, sizeof(string)))
			string[0] = 0;
		buddy->location = _strdup(string);
		if (!buddy->location) {
			fn_006baac0(connection, "Out of memory.");
			return 1;
		}
		if (!fn_006ba840(connection, text, "|ip|", value, sizeof(value)))
			buddy->address = 0;
		else
			buddy->address = htonl(atoi(value));
		if (!fn_006ba840(connection, text, "|p|", value, sizeof(value)))
			buddy->port = 0;
		else
			buddy->port = htons((unsigned short)atoi(value));
		callback = ((fn_006bbda0_callback *)(state + 0x190 / 4))[2];
		if (callback.function) {
			fn_006bee50_status *arg = (fn_006bee50_status *)malloc(sizeof(fn_006bee50_status));
			if (!arg) {
				fn_006baac0(connection, "Out of memory.");
				return 1;
			}
			arg->id = id;
			arg->index = buddy->index;
			arg->date = date;
			result = fn_006bfc20(connection, callback.function, callback.param, arg, 0, 5);
			if (result)
				return result;
		}
		break;
	case 101:
		if (!fn_006ba840(connection, message, "\\msg\\", text, sizeof(text))) {
			fn_006baa90(connection, 1, "Unexpected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		found = strstr(text, "|p|");
		if (!found) {
			fn_006baa90(connection, 1, "Unexpected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		found += 3;
		if (!found[0]) {
			fn_006baa90(connection, 1, "Unexpected data was received from the server.");
			fn_006bfbb0(connection, 3, 1);
			return 3;
		}
		port = atoi(found);
		callback = ((fn_006bbda0_callback *)(state + 0x190 / 4))[4];
		if (callback.function) {
			fn_006bee50_reply *arg = (fn_006bee50_reply *)malloc(sizeof(fn_006bee50_reply));
			if (!arg) {
				fn_006baac0(connection, "Out of memory.");
				return 1;
			}
			arg->id = id;
			arg->value = port;
			result = fn_006bfc20(connection, callback.function, callback.param, arg, 0, 0);
			if (result)
				return result;
		}
		break;
	}
	return 0;
}
