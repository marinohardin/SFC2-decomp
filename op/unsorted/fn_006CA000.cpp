// Unit:      unsorted/fn_006CA000.cpp
// Functions: 0x006ca080 to 0x006cadf0, 23 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <winsock.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "unsorted/fn_006ca080_connection.h"

// MATCH-ONLY: fn_006cadf0 holds the macro form of isspace, which <ctype.h> gives to C sources only.
#undef isspace
#define isspace(c) (MB_CUR_MAX > 1 ? _isctype(c, _SPACE) : _pctype[c] & _SPACE)

extern int g_00c7e1fc;							// entries in the table
extern int g_00c7e200;							// entries in use
extern fn_006ca080_connection *g_00c7e204;		// the table

int fn_006ca370(fn_006ca420_buffer *buffer, int extra);
void fn_006ca420(fn_006ca420_buffer *buffer);
int fn_006ca450(fn_006ca420_buffer *buffer, const char *data, int length);
void fn_006ca590(fn_006ca420_buffer *buffer);
void fn_006ca5f0(fn_006ca080_connection *connection, int, int);
int fn_006ca6c0(fn_006ca080_connection *connection);
void fn_006bf560();
int fn_006bf590(SOCKET socket, int);
int fn_006ca8c0(SOCKET socket, int *, int *, int *);
int fn_006cacb0(fn_006ca080_connection *connection, char *data, int *length);
int fn_006cad40(fn_006ca080_connection *connection);
int fn_006cb080(fn_006ca080_connection *connection, char *data, int length);

// HYPOTHESIS: finds a free entry, growing the table by four when there is none.
// FUNCTION: STARFLEETOP 0x006ca080
int fn_006ca080()
{
	int i;
	int oldCount;
	int newCount;
	fn_006ca080_connection *table;

	for (i = 0; i < g_00c7e1fc; i++)
	{
		if (g_00c7e204[i].field_00 == 0)
			return i;
	}

	oldCount = g_00c7e1fc;
	newCount = g_00c7e1fc + 4;
	table = (fn_006ca080_connection *)realloc(g_00c7e204, newCount * sizeof(fn_006ca080_connection));
	if (table == 0)
		return -1;
	g_00c7e204 = table;
	g_00c7e1fc = newCount;
	for (i = oldCount; i < newCount; i++)
		g_00c7e204[i].field_00 = 0;
	return oldCount;
}

// HYPOTHESIS: releases everything an entry holds and marks it unused. The blocks go to 0x0072eec0,
// which the symbol table names as the global operator delete; the original may have written free.
// FUNCTION: STARFLEETOP 0x006ca110
int fn_006ca110(fn_006ca080_connection *connection)
{
	if (connection == 0)
		return 0;
	if (connection->field_00 == 0)
		return 0;
	if (connection->field_04 < 0)
		return 0;
	if (connection->field_04 >= g_00c7e1fc)
		return 0;

	operator delete(connection->field_10);
	operator delete(connection->field_14);
	operator delete(connection->field_20);
	operator delete(connection->field_24);
	operator delete(connection->field_d8);
	operator delete(connection->field_e8);
	if (connection->field_28 != 0)
		fclose(connection->field_28);
	if (connection->field_40 != INVALID_SOCKET)
	{
		shutdown(connection->field_40, 2);
		closesocket(connection->field_40);
	}
	fn_006ca420(&connection->field_48);
	fn_006ca420(&connection->field_68);
	fn_006ca420(&connection->field_88);
	fn_006ca420(&connection->field_a8);
	connection->field_00 = 0;
	g_00c7e200--;
	return 1;
}

// HYPOTHESIS: calls the function given for every entry in use.
// FUNCTION: STARFLEETOP 0x006ca1f0
void fn_006ca1f0(void (*callback)(fn_006ca080_connection *))
{
	int i;

	if (g_00c7e200 > 0)
	{
		for (i = 0; i < g_00c7e1fc; i++)
		{
			if (g_00c7e204[i].field_00 != 0)
				callback(&g_00c7e204[i]);
		}
	}
}

// HYPOTHESIS: prepares an entry for another request, to the address waiting in field_e8.
// FUNCTION: STARFLEETOP 0x006ca240
void fn_006ca240(fn_006ca080_connection *connection)
{
	connection->field_0c = 0;
	operator delete(connection->field_10);
	connection->field_10 = connection->field_e8;
	connection->field_e8 = 0;
	operator delete(connection->field_14);
	connection->field_14 = 0;
	connection->field_18 = 0;
	connection->field_1c = 0;
	operator delete(connection->field_20);
	connection->field_20 = 0;
	shutdown(connection->field_40, 2);
	closesocket(connection->field_40);
	connection->field_40 = INVALID_SOCKET;
	fn_006ca590(&connection->field_48);
	fn_006ca590(&connection->field_68);
	fn_006ca590(&connection->field_88);
	connection->field_cc = 0;
	connection->field_d0 = 0;
	connection->field_d4 = 0;
	operator delete(connection->field_d8);
	connection->field_d8 = 0;
	connection->field_ec++;
}

// HYPOTHESIS: gives a buffer a block of its own.
// FUNCTION: STARFLEETOP 0x006ca300
int fn_006ca300(int owner, fn_006ca420_buffer *buffer, int size, int increment)
{
	if (owner == 0)
		return 0;
	if (buffer == 0)
		return 0;
	if (size <= 0)
		return 0;
	if (increment <= 0)
		return 0;

	buffer->field_00 = owner;
	buffer->field_04 = 0;
	buffer->field_08 = 0;
	buffer->field_0c = 0;
	buffer->field_10 = 0;
	buffer->field_14 = increment;
	buffer->field_18 = 0;
	buffer->field_1c = 0;
	if (!fn_006ca370(buffer, size))
		return 0;
	*buffer->field_04 = 0;
	return 1;
}

// HYPOTHESIS: makes a buffer's block larger.
// FUNCTION: STARFLEETOP 0x006ca370
int fn_006ca370(fn_006ca420_buffer *buffer, int extra)
{
	char *data;
	int size;

	if (buffer == 0)
		return 0;
	if (extra <= 0)
		return 0;

	size = buffer->field_08 + extra;
	data = (char *)realloc(buffer->field_04, size);
	if (data == 0)
		return 0;
	buffer->field_04 = data;
	buffer->field_08 = size;
	return 1;
}

// HYPOTHESIS: sets a buffer up over a block the caller owns.
// FUNCTION: STARFLEETOP 0x006ca3c0
int fn_006ca3c0(int owner, fn_006ca420_buffer *buffer, char *data, int size)
{
	if (owner == 0)
		return 0;
	if (buffer == 0)
		return 0;
	if (data == 0)
		return 0;
	if (size <= 0)
		return 0;

	buffer->field_00 = owner;
	buffer->field_04 = data;
	buffer->field_08 = size;
	buffer->field_0c = 0;
	buffer->field_14 = 0;
	buffer->field_18 = 1;
	buffer->field_1c = 1;
	*data = 0;
	return 1;
}

// FUNCTION: STARFLEETOP 0x006ca420
void fn_006ca420(fn_006ca420_buffer *buffer)
{
	if (buffer != 0 && buffer->field_04 != 0)
	{
		if (buffer->field_1c == 0)
			operator delete(buffer->field_04);
		memset(buffer, 0, sizeof(fn_006ca420_buffer));
	}
}

// HYPOTHESIS: appends bytes to a buffer, growing it as needed; a length of 0 means a whole string.
// A failure is recorded in the entry that owns the buffer.
// FUNCTION: STARFLEETOP 0x006ca450
int fn_006ca450(fn_006ca420_buffer *buffer, const char *data, int length)
{
	int newLength;

	if (buffer == 0)
		return 0;
	if (data == 0)
		return 0;
	if (length < 0)
		return 0;

	if (length == 0)
		length = strlen(data);
	newLength = buffer->field_0c + length;
	while (newLength + 1 > buffer->field_08)
	{
		if (buffer->field_18 != 0)
		{
			((fn_006ca080_connection *)buffer->field_00)->field_dc = 1;
			((fn_006ca080_connection *)buffer->field_00)->field_30 = 2;
			return 0;
		}
		if (!fn_006ca370(buffer, buffer->field_14))
		{
			((fn_006ca080_connection *)buffer->field_00)->field_dc = 1;
			((fn_006ca080_connection *)buffer->field_00)->field_30 = 1;
			return 0;
		}
	}
	memcpy(buffer->field_04 + buffer->field_0c, data, length);
	buffer->field_0c = newLength;
	buffer->field_04[newLength] = 0;
	return 1;
}

// HYPOTHESIS: appends a "name: value" line.
// FUNCTION: STARFLEETOP 0x006ca530
int fn_006ca530(fn_006ca420_buffer *buffer, const char *name, const char *value)
{
	if (!fn_006ca450(buffer, name, 0))
		return 0;
	if (!fn_006ca450(buffer, ": ", 2))
		return 0;
	if (!fn_006ca450(buffer, value, 0))
		return 0;
	return fn_006ca450(buffer, "\r\n", 2) != 0;
}

// Empties the buffer and keeps its block.
// FUNCTION: STARFLEETOP 0x006ca590
void fn_006ca590(fn_006ca420_buffer *buffer)
{
	buffer->field_0c = 0;
	buffer->field_10 = 0;
}

// HYPOTHESIS: hands an entry's result to its callback; a zero answer to a call with bytes keeps them.
// FUNCTION: STARFLEETOP 0x006ca5a0
void fn_006ca5a0(fn_006ca080_connection *connection)
{
	char *data;
	int length;
	int result;

	if (connection->field_38 == 0)
		return;
	if (connection->field_08 != 0)
	{
		data = 0;
		length = 0;
	}
	else
	{
		data = connection->field_a8.field_04;
		length = connection->field_e0;
	}
	result = connection->field_38(connection->field_04, connection->field_30, data, length, connection->field_3c);
	if (data != 0 && result == 0)
		connection->field_a8.field_1c = 1;
}

// HYPOTHESIS: reports an entry's state and progress to its second callback.
// FUNCTION: STARFLEETOP 0x006ca5f0
void fn_006ca5f0(fn_006ca080_connection *connection, int param_1, int param_2)
{
	if (connection->field_34 != 0)
		connection->field_34(connection->field_04, connection->field_0c, param_1, param_2,
			connection->field_e0, connection->field_e4, (void *)connection->field_3c);
}

// HYPOTHESIS: splits an entry's address and looks its host up.
// FUNCTION: STARFLEETOP 0x006ca630
void fn_006ca630(fn_006ca080_connection *connection)
{
	hostent *host;

	fn_006ca5f0(connection, 0, 0);
	fn_006bf560();
	if (!fn_006ca6c0(connection))
	{
		connection->field_dc = 1;
		connection->field_30 = 3;
		return;
	}

	connection->field_18 = inet_addr(connection->field_14);
	if (connection->field_18 == INADDR_NONE)
	{
		host = gethostbyname(connection->field_14);
		if (host == 0)
		{
			connection->field_dc = 1;
			connection->field_30 = 4;
			return;
		}
		connection->field_18 = *(int *)host->h_addr_list[0];
	}
	connection->field_0c = 1;
	fn_006ca5f0(connection, 0, 0);
}

// HYPOTHESIS: splits an entry's address into host, port and path; 0x0073a6a6 is taken to be _strdup.
// FUNCTION: STARFLEETOP 0x006ca6c0
int fn_006ca6c0(fn_006ca080_connection *connection)
{
	char *start;
	char *end;
	char saved;
	int length;

	start = connection->field_10;
	if (strncmp(start, "http://", 7) == 0)
		start += 7;
	length = strcspn(start, ":/");
	saved = start[length];
	end = start + length;
	*end = 0;
	connection->field_14 = _strdup(start);
	if (connection->field_14 == 0)
		return 0;
	start[length] = saved;

	if (*end == ':')
	{
		end++;
		connection->field_1c = htons((unsigned short)atoi(end));
		if (connection->field_1c == 0)
			return 0;
		do
		{
			end++;
		} while (*end != 0 && *end != '/');
	}
	else
	{
		connection->field_1c = htons(80);
	}

	if (*end == 0)
		end = "/";
	connection->field_20 = _strdup(end);
	while ((start = strchr(connection->field_20, ' ')) != 0)
		*start = '+';
	return connection->field_20 != 0;
}

// HYPOTHESIS: opens an entry's socket, connects it, and moves the entry on.
// FUNCTION: STARFLEETOP 0x006ca7a0
void fn_006ca7a0(fn_006ca080_connection *connection)
{
	int result;
	int writable;
	int failed;
	SOCKADDR_IN address;

	if (connection->field_40 == INVALID_SOCKET)
	{
		connection->field_40 = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
		if (connection->field_40 == INVALID_SOCKET)
		{
			connection->field_dc = 1;
			connection->field_30 = 5;
			connection->field_44 = WSAGetLastError();
			return;
		}
		if (!fn_006bf590(connection->field_40, 0))
		{
			connection->field_dc = 1;
			connection->field_30 = 5;
			connection->field_44 = WSAGetLastError();
			return;
		}

		memset(&address, 0, sizeof(address));
		address.sin_family = AF_INET;
		address.sin_port = connection->field_1c;
		address.sin_addr.s_addr = connection->field_18;
		if (connect(connection->field_40, (SOCKADDR *)&address, sizeof(address)) == SOCKET_ERROR)
		{
			result = WSAGetLastError();
			if (result != WSAEWOULDBLOCK && result != WSAEINPROGRESS)
			{
				connection->field_dc = 1;
				connection->field_30 = 6;
				connection->field_44 = result;
				return;
			}
		}
	}

	result = fn_006ca8c0(connection->field_40, 0, &writable, &failed);
	if (!result || failed)
	{
		connection->field_dc = 1;
		connection->field_30 = 6;
		if (!result)
			connection->field_44 = WSAGetLastError();
	}
	connection->field_0c = 2;
	fn_006ca5f0(connection, 0, 0);
}

// HYPOTHESIS: asks, without waiting, whether a socket can be read, can be written or has failed.
// FUNCTION: STARFLEETOP 0x006ca8c0
int fn_006ca8c0(SOCKET socket, int *readable, int *writable, int *failed)
{
	fd_set readSet;
	fd_set writeSet;
	fd_set exceptSet;
	fd_set *reads;
	fd_set *writes;
	fd_set *excepts;
	timeval timeout;
	int count;

	if (readable != 0)
	{
		FD_ZERO(&readSet);
		FD_SET(socket, &readSet);
		reads = &readSet;
	}
	else
	{
		reads = 0;
	}
	if (writable != 0)
	{
		FD_ZERO(&writeSet);
		FD_SET(socket, &writeSet);
		writes = &writeSet;
	}
	else
	{
		writes = 0;
	}
	if (failed != 0)
	{
		FD_ZERO(&exceptSet);
		FD_SET(socket, &exceptSet);
		excepts = &exceptSet;
	}
	else
	{
		excepts = 0;
	}

	timeout.tv_sec = 0;
	timeout.tv_usec = 0;
	count = select(FD_SETSIZE, reads, writes, excepts, &timeout);
	if (count == SOCKET_ERROR)
		return 0;

	if (readable != 0)
	{
		if (count > 0 && FD_ISSET(socket, reads))
			*readable = 1;
		else
			*readable = 0;
	}
	if (writable != 0)
	{
		if (count > 0 && FD_ISSET(socket, writes))
			*writable = 1;
		else
			*writable = 0;
	}
	if (failed != 0)
	{
		if (count > 0 && FD_ISSET(socket, excepts))
			*failed = 1;
		else
			*failed = 0;
	}
	return 1;
}

// HYPOTHESIS: writes an entry's request once, then sends as much of it as the socket takes.
// FUNCTION: STARFLEETOP 0x006caa30
void fn_006caa30(fn_006ca080_connection *connection)
{
	int writable;
	int failed;
	int sent;
	char *data;
	int length;
	fn_006ca420_buffer *buffer;

	if (connection->field_48.field_0c == 0)
	{
		buffer = &connection->field_48;
		fn_006ca450(buffer, "GET ", 0);
		fn_006ca450(buffer, connection->field_20, 0);
		fn_006ca450(buffer, " HTTP/1.1\r\n", 0);
		fn_006ca530(buffer, "Host", connection->field_14);
		fn_006ca530(buffer, "User-Agent", "GameSpyHTTP/1.0");
		if (connection->field_24 != 0)
			fn_006ca450(buffer, connection->field_24, 0);
		fn_006ca450(buffer, "\r\n", 2);
	}

	while (fn_006ca8c0(connection->field_40, 0, &writable, &failed) && !failed)
	{
		if (!writable)
			return;
		data = connection->field_48.field_04 + connection->field_48.field_10;
		length = connection->field_48.field_0c - connection->field_48.field_10;
		sent = send(connection->field_40, data, length, 0);
		if (sent == SOCKET_ERROR)
			break;
		connection->field_48.field_10 += sent;
		if (connection->field_48.field_10 >= connection->field_48.field_0c)
		{
			connection->field_0c = 3;
			fn_006ca5f0(connection, 0, 0);
			return;
		}
	}

	connection->field_dc = 1;
	connection->field_30 = 5;
	connection->field_44 = WSAGetLastError();
}

// HYPOTHESIS: moves an entry on once 0x006ca8c0 reports its socket ready; 5 is the failure state.
// FUNCTION: STARFLEETOP 0x006cab60
void fn_006cab60(fn_006ca080_connection *connection)
{
	int ready;

	if (!fn_006ca8c0(connection->field_40, &ready, 0, 0))
	{
		connection->field_dc = 1;
		connection->field_30 = 5;
		connection->field_44 = WSAGetLastError();
		return;
	}
	if (ready)
	{
		connection->field_0c = 4;
		fn_006ca5f0(connection, 0, 0);
	}
}

// HYPOTHESIS: receives the reply's first line; what follows it goes to the next buffer.
// FUNCTION: STARFLEETOP 0x006cabc0
void fn_006cabc0(fn_006ca080_connection *connection)
{
	char data[1024];
	int length;
	int result;
	int lineLength;
	int used;
	int extra;
	char *end;

	length = sizeof(data);
	result = fn_006cacb0(connection, data, &length);
	if (result == 3 || result == 1)
		return;
	if (result == 2)
	{
		connection->field_dc = 1;
		connection->field_30 = 7;
		connection->field_44 = WSAGetLastError();
		return;
	}

	if (!fn_006ca450(&connection->field_68, data, length))
		return;
	end = strstr(connection->field_68.field_04, "\r\n");
	if (end != 0)
	{
		*end = 0;
		lineLength = end - connection->field_68.field_04;
		used = lineLength + 2;
		extra = connection->field_68.field_0c - used;
		connection->field_68.field_0c = lineLength;
		if (extra != 0)
			fn_006ca450(&connection->field_88, connection->field_68.field_04 + used, extra);
		if (fn_006cad40(connection))
		{
			connection->field_0c = 5;
			fn_006ca5f0(connection, 0, 0);
		}
	}
}

// HYPOTHESIS: receives into a block and ends it with a zero. 0: bytes came, 1: none waiting,
// 2: the other side closed, 3: the socket failed.
// FUNCTION: STARFLEETOP 0x006cacb0
int fn_006cacb0(fn_006ca080_connection *connection, char *data, int *length)
{
	int result;

	result = recv(connection->field_40, data, *length - 1, 0);
	if (result == SOCKET_ERROR)
	{
		result = WSAGetLastError();
		if (result != WSAEWOULDBLOCK && result != WSAEINPROGRESS)
		{
			connection->field_dc = 1;
			connection->field_30 = 5;
			connection->field_44 = result;
			connection->field_110 = 1;
			return 3;
		}
		return 1;
	}
	if (result == 0)
	{
		connection->field_110 = 1;
		return 2;
	}
	data[result] = 0;
	*length = result;
	return 0;
}

// HYPOTHESIS: reads the version and the status out of the reply's first line, and keeps its text.
// FUNCTION: STARFLEETOP 0x006cad40
int fn_006cad40(fn_006ca080_connection *connection)
{
	int count;
	int offset;
	char *text;

	count = sscanf(connection->field_68.field_04, "HTTP/%d.%d %d %n",
		&connection->field_cc, &connection->field_d0, &connection->field_d4, &offset);
	text = connection->field_68.field_04 + offset;
	if (count == 3 && *text != 0 && connection->field_cc >= 1
		&& connection->field_d4 >= 100 && connection->field_d4 < 600)
	{
		connection->field_d8 = _strdup(text);
		if (connection->field_d8 == 0)
		{
			connection->field_dc = 1;
			connection->field_30 = 1;
			return 0;
		}
		return 1;
	}
	connection->field_dc = 1;
	connection->field_30 = 7;
	return 0;
}

// HYPOTHESIS: receives the reply's header lines, follows a redirect, and passes on what comes after them.
// FUNCTION: STARFLEETOP 0x006cadf0
void fn_006cadf0(fn_006ca080_connection *connection)
{
	char data[4096];
	int length;
	int result;
	int used;
	int extra;
	char *end;
	char *text;

	length = sizeof(data);
	result = fn_006cacb0(connection, data, &length);
	if (result == 3)
		return;
	if (result == 1)
	{
		if (connection->field_88.field_0c == 0)
			return;
	}
	else if (result == 0)
	{
		if (!fn_006ca450(&connection->field_88, data, length))
			return;
	}

	end = strstr(connection->field_88.field_04, "\r\n\r\n");
	if (end != 0)
	{
		end += 2;
		*end = 0;
		extra = connection->field_88.field_0c;
		connection->field_88.field_0c = end - connection->field_88.field_04;
		used = connection->field_88.field_0c + 2;
		extra -= used;

		if (connection->field_d4 / 100 == 3)
		{
			if (connection->field_ec > 10)
			{
				connection->field_dc = 1;
				connection->field_30 = 11;
				return;
			}
			text = strstr(connection->field_88.field_04, "Location:");
			if (text != 0)
			{
				text += 9;
				while (isspace(*text))
					text++;
				for (end = text; *end != 0 && !isspace(*end); end++)
					;
				*end = 0;
				connection->field_e8 = _strdup(text);
				if (connection->field_e8 == 0)
				{
					connection->field_dc = 1;
					connection->field_30 = 1;
				}
				return;
			}
		}

		text = strstr(connection->field_88.field_04, "Content-Length:");
		if (text != 0)
			connection->field_e4 = atoi(text + 16);
		connection->field_f0 = strstr(connection->field_88.field_04, "Transfer-Encoding: chunked") != 0;
		if (connection->field_f0)
		{
			connection->field_f4[0] = 0;
			connection->field_100 = 0;
			connection->field_104 = 0;
			connection->field_108 = 0;
		}
		connection->field_0c = 6;
		if (text != 0 && connection->field_e4 == 0)
		{
			connection->field_dc = 1;
			return;
		}
		if (extra > 0)
			fn_006cb080(connection, connection->field_88.field_04 + used, extra);
	}
	else if (result == 2)
	{
		connection->field_dc = 1;
		connection->field_30 = 7;
		connection->field_44 = WSAGetLastError();
	}
}
