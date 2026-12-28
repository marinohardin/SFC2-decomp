// Unit:      unsorted/fn_006BE000.cpp
// Functions: 0x006be010 to 0x006bee50, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <winsock.h>
#include "fn_006be190_info.h"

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
