// Unit:      unsorted/fn_006CB000.cpp
// Functions: 0x006cb080 to 0x006cbea0, 23 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <winsock.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "unsorted/fn_006ca080_connection.h"
#include "unsorted/fn_006cc070_owner.h"
#include "unsorted/fn_006cc0f0_slot.h"

void fn_006bf550(int);
int fn_006cbb10(void *object);
int fn_006cbb60(fn_006cc070_owner *owner);
int fn_006cbc60(fn_006cc070_owner *owner);
int fn_006cc0f0(fn_006cc070_owner *owner);
struct fn_006cc530_record;
void *fn_006c15c0(fn_006c1510_pool *pool, int index);
void fn_006c15e0(fn_006c1510_pool *pool, void *element);
fn_006cc530_record *fn_006cc730(unsigned long address, unsigned short port, int param_3, fn_006bf5f0_table *table);
unsigned long fn_006cc900(fn_006cc530_record *record);
int fn_006cc910(fn_006cc0f0_server *server);
extern "C" DWORD WINAPI GetTickCount(void);
void fn_006c1560(fn_006c1510_pool *pool);
void fn_006bf660(fn_006bf5f0_table *table);
void fn_006bf560();
fn_006c1510_pool *fn_006c1510(unsigned long size, unsigned long count, void (*param)(void *));
fn_006bf5f0_table *fn_006bf5f0(int size, int buckets, int count, int (*hash)(const void *, int), int (*compare)(const void *, const void *), void (*release)(void *));
void fn_006cc510(void *element);
int fn_006cca60(const void *element, int buckets);
int fn_006ccae0(const void *a, const void *b);
void fn_006ccb10(void *element);
int fn_006ca450(fn_006ca420_buffer *buffer, const char *data, int length);
void fn_006ca5f0(fn_006ca080_connection *connection, int, int);
int fn_006cacb0(fn_006ca080_connection *connection, char *data, int *length);
int fn_006cb9a0(fn_006cc070_owner *owner);
int fn_006cb9f0(fn_006cc070_owner *owner, int, int, int);
int fn_006cb620(fn_006cc070_owner *owner);
int fn_006cb690(fn_006cc070_owner *owner);
int fn_006cb740(fn_006cc070_owner *owner, const char *filter);
void fn_006cb8e0(fn_006cc070_owner *owner, int param_1);
void fn_006cb900(int *state);
int fn_006cc460(fn_006cc070_owner *owner);
int fn_006cc4f0(fn_006cc070_owner *owner);
void fn_006ccfc0(unsigned char *data, int length, char *text);
// HYPOTHESIS: the parameter types; the call shows two pointers, each followed by a length.
void fn_006cd0a0(unsigned char *key, int keyLength, unsigned char *data, int length);

// HYPOTHESIS: only the text at +0xf4 and its length at +0x100 are known.
struct fn_006cb320_record
{
	unsigned char pad_00[0xf4];
	char field_f4[0x0c];
	int field_100;
};

int fn_006cb1f0(fn_006ca080_connection *connection, char *data, int length);
int fn_006cb2f0(char *record);
void fn_006cb320(fn_006cb320_record *record, const char *data, int length);

// HYPOTHESIS: takes received bytes, undoing the chunked encoding when the reply uses it.
// FUNCTION: STARFLEETOP 0x006cb080
int fn_006cb080(fn_006ca080_connection *connection, char *data, int length)
{
	if (connection->field_f0)
	{
		while (length > 0)
		{
			if (connection->field_108 == 0)
			{
				char *end = strchr(data, '\n');
				if (end != 0)
				{
					fn_006cb320((fn_006cb320_record *)connection, data, end - data - 1);
					end++;
					length -= end - data;
					data = end;
					connection->field_104 = fn_006cb2f0((char *)connection);
					if (connection->field_104 == -1)
					{
						connection->field_dc = 1;
						connection->field_30 = 7;
						return 0;
					}
					if (connection->field_104 == 0)
						connection->field_108 = 3;
					else
						connection->field_108 = 1;
				}
				else
				{
					fn_006cb320((fn_006cb320_record *)connection, data, length);
					return 1;
				}
			}
			else if (connection->field_108 == 1)
			{
				int count = min(connection->field_104, length);
				if (!fn_006cb1f0(connection, data, count))
					return 0;
				data += count;
				length -= count;
				connection->field_104 -= count;
				if (connection->field_104 == 0)
					connection->field_108 = 2;
			}
			else if (connection->field_108 == 2)
			{
				char *end = strchr(data, '\n');
				if (end == 0)
					return 1;
				end++;
				length -= end - data;
				data = end;
				connection->field_f4[0] = 0;
				connection->field_100 = 0;
				connection->field_104 = 0;
				connection->field_108 = 0;
			}
			else if (connection->field_108 == 3)
			{
				connection->field_dc = 1;
				return 1;
			}
			else
			{
				return 0;
			}
		}
		return 1;
	}
	return fn_006cb1f0(connection, data, length);
}

// HYPOTHESIS: hands received bytes to the entry's buffer (0), its file (1) or its progress callback only (2).
// For any other kind both locals stay unset: the original loads them from an argument's stack slot.
// FUNCTION: STARFLEETOP 0x006cb1f0
int fn_006cb1f0(fn_006ca080_connection *connection, char *data, int length)
{
	char *bytes;
	int count;

	connection->field_e0 += length;
	if (connection->field_e0 == connection->field_e4 || connection->field_110)
		connection->field_dc = 1;

	if (connection->field_08 == 0)
	{
		if (!fn_006ca450(&connection->field_a8, data, length))
			return 0;
		bytes = connection->field_a8.field_04;
		count = connection->field_a8.field_0c;
	}
	else if (connection->field_08 == 1)
	{
		if ((int)fwrite(data, 1, length, connection->field_28) != length)
		{
			connection->field_dc = 1;
			connection->field_30 = 13;
			return 0;
		}
		bytes = data;
		count = length;
	}
	else if (connection->field_08 == 2)
	{
		bytes = data;
		count = length;
	}
	fn_006ca5f0(connection, (int)bytes, count);
	return 1;
}

// HYPOTHESIS: the argument is an unknown record holding hexadecimal text at +0xf4.
// FUNCTION: STARFLEETOP 0x006cb2f0
int fn_006cb2f0(char *record)
{
	int value;
	if (sscanf(record + 0xf4, "%x", &value) != 1)
		return -1;
	return value;
}

// HYPOTHESIS: appends bytes to a record's text, which holds ten at most.
// FUNCTION: STARFLEETOP 0x006cb320
void fn_006cb320(fn_006cb320_record *record, const char *data, int length)
{
	if (record->field_100 < 10)
	{
		if (10 - record->field_100 < length)
			length = 10 - record->field_100;
		memcpy(record->field_f4 + record->field_100, data, length);
		record->field_100 += length;
		record->field_f4[record->field_100] = 0;
	}
}

// HYPOTHESIS: receives the reply's body until no bytes are waiting or the entry is done.
// FUNCTION: STARFLEETOP 0x006cb380
void fn_006cb380(fn_006ca080_connection *connection)
{
	char data[8192];
	int length;
	int result;

	while (!connection->field_dc)
	{
		length = sizeof(data);
		result = fn_006cacb0(connection, data, &length);
		if (result == 3 || result == 1)
			return;
		if (result == 2)
		{
			connection->field_dc = 1;
			return;
		}
		if (!fn_006cb080(connection, data, length))
			return;
	}
}

class fn_005db409_owner;

// HYPOTHESIS: makes the record of unsorted/fn_006cc070_owner.h, with a number of query slots. The
// signature is the one its caller 0x005daf4f uses; the sixth argument is not read.
// FUNCTION: STARFLEETOP 0x006cb410
void* fn_006cb410( const char* a1, const char* a2, const char* a3, int count, void (*callback)( int, int, fn_005db409_owner*, int, int ), int a6, void* context )
{
	fn_006cc070_owner *owner = (fn_006cc070_owner *)malloc(sizeof(fn_006cc070_owner));

	owner->field_00 = 0;
	owner->field_04 = fn_006c1510(4, 0x40, fn_006cc510);
	owner->field_94 = fn_006bf5f0(4, 500, 4, fn_006cca60, fn_006ccae0, fn_006ccb10);
	owner->field_6c = count;
	owner->field_08 = (fn_006cc0f0_slot *)malloc(count * sizeof(fn_006cc0f0_slot));
	memset(owner->field_08, 0, count * sizeof(fn_006cc0f0_slot));
	strcpy(owner->field_0c, a1);
	strcpy(owner->field_2c, a3);
	strcpy(owner->field_4c, a2);
	owner->field_78 = (fn_006cc0f0_callback)callback;
	owner->field_7c = (unsigned long)context;
	owner->field_80 = "";
	owner->field_98 = 0;
	fn_006bf560();
	return owner;
}

// HYPOTHESIS: releases the record of unsorted/fn_006cc070_owner.h and ends Winsock.
// FUNCTION: STARFLEETOP 0x006cb530
void fn_006cb530(void *object)
{
	fn_006cc070_owner *owner = (fn_006cc070_owner *)object;

	fn_006c1560(owner->field_04);
	fn_006bf660(owner->field_94);
	operator delete(owner->field_08);
	operator delete(owner);
	WSACleanup();
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
int fn_006cb590(int, int, int, int);

// FUNCTION: STARFLEETOP 0x006cb570
int fn_006cb570(int a1, int a2)
{
	return fn_006cb590(a1, a2, 0, 5);
}

// HYPOTHESIS: asks the master server for a list; 4 means a query is already running. The signature
// is the one its caller 0x006cb570 uses: a record, a flag, a filter text or 0, and a list kind.
// FUNCTION: STARFLEETOP 0x006cb590
int fn_006cb590(int object, int a2, int filter, int kind)
{
	fn_006cc070_owner *owner = (fn_006cc070_owner *)object;
	int result;

	if (owner->field_00 != 0)
		return 4;
	owner->field_90 = kind;
	result = fn_006cb690(owner);
	if (result != 0)
		return result;
	result = fn_006cb740(owner, (const char *)filter);
	if (result != 0)
		return result;
	if (kind != 6 && kind != 7)
	{
		result = fn_006cb620(owner);
		if (result != 0)
			return result;
	}
	owner->field_70 = 0;
	owner->field_74 = 0;
	owner->field_98 = fn_006cc4f0(owner);
	if (a2 == 0)
		fn_006cb900((int *)owner);
	return 0;
}

// HYPOTHESIS: opens one socket per query slot, keeping as many slots as could be opened.
// FUNCTION: STARFLEETOP 0x006cb620
int fn_006cb620(fn_006cc070_owner *owner)
{
	int i;

	for (i = 0; i < owner->field_6c; i++)
	{
		owner->field_08[i].field_00 = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
		if (owner->field_08[i].field_00 == INVALID_SOCKET)
		{
			if (i == 0)
				return 1;
			owner->field_6c = i;
			break;
		}
		owner->field_08[i].field_04 = 0;
		owner->field_08[i].field_08 = 0;
	}
	return 0;
}

// HYPOTHESIS: connects the socket at +0x88 to the master server.
// FUNCTION: STARFLEETOP 0x006cb690
int fn_006cb690(fn_006cc070_owner *owner)
{
	sockaddr_in address;
	hostent *entry;

	address.sin_family = AF_INET;
	address.sin_port = htons(28900);
	address.sin_addr.s_addr = inet_addr("master.gamespy.com");
	if (address.sin_addr.s_addr == INADDR_NONE)
	{
		entry = gethostbyname("master.gamespy.com");
		if (entry == 0)
			return 2;
		address.sin_addr.s_addr = *(unsigned long *)entry->h_addr_list[0];
	}
	owner->field_88 = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (owner->field_88 == INVALID_SOCKET)
		return 1;
	if (connect(owner->field_88, (sockaddr *)&address, sizeof(address)) != 0)
	{
		closesocket(owner->field_88);
		return 3;
	}
	return 0;
}

// HYPOTHESIS: answers the master server's challenge, then sends the request for the list.
// FUNCTION: STARFLEETOP 0x006cb740
int fn_006cb740(fn_006cc070_owner *owner, const char *filter)
{
	char buffer[256];
	char text[64];
	char *challenge;
	const char *kind;
	int length;

	length = recv(owner->field_88, buffer, sizeof(buffer) - 1, 0);
	if (length == SOCKET_ERROR)
		return 3;
	buffer[length] = 0;
	challenge = strstr(buffer, "\\secure\\");
	if (challenge == 0)
		return 5;
	challenge += 8;
	fn_006cd0a0((unsigned char *)owner->field_2c, 6, (unsigned char *)challenge, 6);
	fn_006ccfc0((unsigned char *)challenge, 6, text);
	// MATCH-ONLY: the cast hides the "..." of sprintf. Before a variadic call the compiler pops the
	// arguments of the two calls above at once; the original pops them after it, as for a call to
	// a function that is not known to be variadic.
	((int (*)(char *, const char *, const char *, const char *, const char *))sprintf)(buffer, "\\gamename\\%s\\gamever\\%s\\location\\0\\validate\\%s\\final\\\\queryid\\1.1\\", owner->field_4c, "1.6", text);
	length = send(owner->field_88, buffer, strlen(buffer), 0);
	if (length == SOCKET_ERROR || length == 0)
		return 3;
	if (owner->field_90 == 6)
	{
		kind = "groups";
		owner->field_9c = 0;
	}
	else if (owner->field_90 == 7)
	{
		kind = "info2";
		owner->field_9c = 0;
	}
	else
		kind = "cmp";
	if (filter != 0)
		sprintf(buffer, "\\list\\%s\\gamename\\%s\\where\\%s\\final\\", kind, owner->field_0c, filter);
	else
		sprintf(buffer, "\\list\\%s\\gamename\\%s\\final\\", kind, owner->field_0c);
	length = send(owner->field_88, buffer, strlen(buffer), 0);
	if (length == SOCKET_ERROR || length == 0)
		return 3;
	fn_006cb8e0(owner, 1);
	return 0;
}

// FUNCTION: STARFLEETOP 0x006cb8e0
void fn_006cb8e0(fn_006cc070_owner *owner, int param_1)
{
	owner->field_00 = param_1;
	owner->field_78(owner, 1, owner->field_7c, 0, 0);
}

// HYPOTHESIS: the argument points at a state word that fn_006cbb10 eventually clears.
// FUNCTION: STARFLEETOP 0x006cb900
void fn_006cb900(int *state)
{
	while (*state != 0)
	{
		fn_006cbb10(state);
		fn_006bf550(10);
	}
}

// HYPOTHESIS: starts a query; 4 means one is already running.
// FUNCTION: STARFLEETOP 0x006cb930
int fn_006cb930(void *object, int a2, int a3, int a4, int a5)
{
	fn_006cc070_owner *owner = (fn_006cc070_owner *)object;
	int result;

	if (owner->field_00 != 0)
		return 4;
	result = fn_006cb620(owner);
	if (result != 0)
		return result;
	result = fn_006cb9a0(owner);
	if (result != 0)
		return result;
	result = fn_006cb9f0(owner, a3, a4, a5);
	if (result != 0)
		return result;
	owner->field_70 = 0;
	owner->field_74 = 0;
	if (a2 == 0)
		fn_006cb900((int *)owner);
	return 0;
}

// HYPOTHESIS: opens the socket at +0x88 and allows it to broadcast.
// FUNCTION: STARFLEETOP 0x006cb9a0
int fn_006cb9a0(fn_006cc070_owner *owner)
{
	int on = 1;

	owner->field_88 = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (owner->field_88 == INVALID_SOCKET)
		return 1;
	return setsockopt(owner->field_88, SOL_SOCKET, SO_BROADCAST, (const char *)&on, sizeof(on)) != 0;
}

// HYPOTHESIS: broadcasts the status request to each port of a range.
// FUNCTION: STARFLEETOP 0x006cb9f0
int fn_006cb9f0(fn_006cc070_owner *owner, int first, int last, int step)
{
	sockaddr_in address;
	short port;

	address.sin_family = AF_INET;
	address.sin_addr.s_addr = INADDR_BROADCAST;
	for (port = first; port <= last; port += step)
	{
		address.sin_port = htons(port);
		sendto(owner->field_88, "\\status\\", 8, 0, (sockaddr *)&address, sizeof(address));
	}
	fn_006cb8e0(owner, 2);
	owner->field_8c = GetTickCount();
	return 0;
}

// HYPOTHESIS: the index of the server with this address and port among the first count, or -1.
// FUNCTION: STARFLEETOP 0x006cba70
int fn_006cba70(fn_006cc070_owner *owner, unsigned long address, int port, int count)
{
	int i;

	for (i = 0; i < count; i++)
	{
		fn_006cc530_record *record = *(fn_006cc530_record **)fn_006c15c0(owner->field_04, i);
		if (port == fn_006cc910((fn_006cc0f0_server *)record) && fn_006cc900(record) == address)
			return i;
	}
	return -1;
}

// HYPOTHESIS: creates a server entry and appends it to the pool.
// FUNCTION: STARFLEETOP 0x006cbad0
fn_006cc530_record *fn_006cbad0(fn_006cc070_owner *owner, unsigned long address, unsigned short port, int param_3)
{
	fn_006cc530_record *record = fn_006cc730(address, port, param_3, owner->field_94);
	fn_006c15e0(owner->field_04, &record);
	return record;
}

// HYPOTHESIS: runs one step of the query named by the state word.
// FUNCTION: STARFLEETOP 0x006cbb10
int fn_006cbb10(void *object)
{
	fn_006cc070_owner *owner = (fn_006cc070_owner *)object;

	switch (owner->field_00)
	{
	case 0:		// MATCH-ONLY: written out, it gives the original's four-entry jump table.
		return 0;
	case 1:
		return fn_006cbc60(owner);
	case 2:
		return fn_006cbb60(owner);
	case 3:
		return fn_006cc0f0(owner);
	}
	return 0;
}

// HYPOTHESIS: collects the answers to the broadcast; three seconds after it was sent, closes the
// socket and goes on to query the servers found.
// FUNCTION: STARFLEETOP 0x006cbb60
int fn_006cbb60(fn_006cc070_owner *owner)
{
	fd_set set;
	timeval timeout = {0, 0};
	char buffer[1500];
	sockaddr_in from;
	int fromlen = sizeof(from);
	int result;

	for (;;)
	{
		FD_ZERO(&set);
		FD_SET(owner->field_88, &set);
		result = select(FD_SETSIZE, &set, 0, 0, &timeout);
		if (result == SOCKET_ERROR || result == 0)
			break;
		result = recvfrom(owner->field_88, buffer, sizeof(buffer) - 1, 0, (sockaddr *)&from, &fromlen);
		if (result == SOCKET_ERROR)
			continue;
		if (strstr(buffer, "\\final\\") != 0)
			fn_006cbad0(owner, from.sin_addr.s_addr, ntohs(from.sin_port), 5);
	}
	if (GetTickCount() - owner->field_8c > 3000)
	{
		closesocket(owner->field_88);
		owner->field_88 = INVALID_SOCKET;
		fn_006cb8e0(owner, 3);
	}
	return 0;
}

// HYPOTHESIS: the bytes received from the master server that are not used yet, and their number. The
// size is the 0x7ff the receive call allows, and one.
extern char g_00c7e208[0x800];
extern int g_00c7ea5c;

int fn_006cbea0(fn_006cc070_owner *owner, char *data, int length);

// HYPOTHESIS: receives a part of the master server's list and makes an entry for each address and
// port in it (six bytes); lists of the kinds 6 and 7 go to fn_006cbea0.
// FUNCTION: STARFLEETOP 0x006cbc60
int fn_006cbc60(fn_006cc070_owner *owner)
{
	fd_set set;
	timeval timeout = {0, 0};
	int result;
	char *data;
	unsigned long address;
	unsigned short port;

	FD_ZERO(&set);
	FD_SET(owner->field_88, &set);
	result = select(FD_SETSIZE, &set, 0, 0, &timeout);
	if (result <= 0)
		return 0;
	result = recv(owner->field_88, g_00c7e208 + g_00c7ea5c, sizeof(g_00c7e208) - 1 - g_00c7ea5c, 0);
	if (result == SOCKET_ERROR || result == 0)
	{
		closesocket(owner->field_88);
		owner->field_88 = INVALID_SOCKET;
		g_00c7ea5c = 0;
		fn_006cc460(owner);
		fn_006cb8e0(owner, 3);
		return 3;
	}
	g_00c7ea5c += result;
	data = g_00c7e208;
	while (data - g_00c7e208 <= g_00c7ea5c - 6)
	{
		if (strncmp(data, "\\final\\", 7) == 0 || owner->field_74 != 0)
		{
			closesocket(owner->field_88);
			owner->field_88 = INVALID_SOCKET;
			g_00c7ea5c = 0;
			if (owner->field_90 != 6 && owner->field_90 != 7)
				fn_006cb8e0(owner, 3);
			else
				fn_006cb8e0(owner, 0);
			return 0;
		}
		if (g_00c7ea5c < 6)
			break;
		if (owner->field_90 != 6 && owner->field_90 != 7)
		{
			memcpy(&address, data, 4);
			data += 4;
			memcpy(&port, data, 2);
			data += 2;
			if (fn_006cba70(owner, address, ntohs(port), owner->field_98) == -1)
				fn_006cbad0(owner, address, ntohs(port), owner->field_90);
		}
		else
		{
			result = fn_006cbea0(owner, data, g_00c7ea5c - (data - g_00c7e208));
			if (result < 0)
				owner->field_74 = 1;
			else if (result == 0)
				break;
			else
				data += result;
		}
	}
	g_00c7ea5c -= data - g_00c7e208;
	memmove(g_00c7e208, data, g_00c7ea5c);
	return 0;
}

// HYPOTHESIS: the number of field names in the list's heading, and the names themselves (20 at most).
extern int g_00c7ea08;
extern char *g_00c7ea0c[20];

int fn_006cc0b0(const char *text, int length, int count);
void *fn_006cc070(fn_006cc070_owner *owner, char **param_1, int param_2, char *param_3, unsigned long param_4);
void fn_006bf6a0(fn_006bf5f0_table *table, void *element);

// HYPOTHESIS: reads one item of a list sent as text: the number of fields (state 0), a field's name
// (1) or a server's values (2). Returns the bytes used, 0 when the item is incomplete, -1 on an error.
// FUNCTION: STARFLEETOP 0x006cbea0
int fn_006cbea0(fn_006cc070_owner *owner, char *data, int length)
{
	int used;
	int i;
	void *server;
	char *name;
	char text[64];

	switch (owner->field_9c)
	{
	case 2:
		used = fn_006cc0b0(data, length, g_00c7ea08 + 1);
		if (used == -1)
			return 0;
		server = fn_006cc070(owner, g_00c7ea0c, g_00c7ea08, data, owner->field_90);
		data[used - 1] = '\\';
		owner->field_78(owner, 2, owner->field_7c, (fn_006cc0f0_server *)server, 0);
		return used - 1;
	case 1:
		used = fn_006cc0b0(data, length, 2);
		if (used == -1)
			return 0;
		strncpy(text, data + 1, used - 2);
		text[used - 2] = 0;
		name = _strdup(text);
		fn_006bf6a0(owner->field_94, &name);
		for (i = 0; i < g_00c7ea08; i++)
		{
			if (g_00c7ea0c[i] == 0)
			{
				g_00c7ea0c[i] = name;
				if (i == g_00c7ea08 - 1)
					owner->field_9c = 2;
				return used - 1;
			}
		}
		return -1;
	case 0:
		used = fn_006cc0b0(data, length, 3);
		if (used == -1)
			return 0;
		if (used < 12)
			return -1;
		strncpy(text, data + 12, used - 12);
		text[used - 13] = 0;
		g_00c7ea08 = atoi(text);
		if (g_00c7ea08 > 20)
			break;
		owner->field_9c = 1;
		for (i = 0; i < g_00c7ea08; i++)
			g_00c7ea0c[i] = 0;
		return used - 1;
	}
	return -1;
}
