// Unit:      unsorted/fn_006CA000.cpp
// Functions: 0x006ca080 to 0x006cadf0, 23 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <winsock.h>
#include <stdio.h>
#include <stdlib.h>

// HYPOTHESIS: a 0x20-byte buffer of a connection; fn_006ca420 releases it, fn_006ca590 resets it.
struct fn_006ca420_buffer
{
	int field_00;
	char *field_04;				// the bytes
	int field_08;				// size of the block
	int field_0c;
	int field_10;
	int field_14;
	int field_18;
	int field_1c;				// set when the block is not this buffer's to delete
};

// HYPOTHESIS: one entry of the connection table, laid out as the functions below use it.
struct fn_006ca080_connection
{
	int field_00;				// in use
	int field_04;				// index in the table
	int field_08;
	int field_0c;
	char *field_10;
	char *field_14;
	int field_18;
	unsigned short field_1c;
	char *field_20;
	char *field_24;
	FILE *field_28;
	int field_2c;
	int field_30;
	int field_34;
	int (*field_38)(int, int, char *, int, void *);	// called with the result
	void *field_3c;				// passed back to field_38
	SOCKET field_40;
	int field_44;
	fn_006ca420_buffer field_48;
	fn_006ca420_buffer field_68;
	fn_006ca420_buffer field_88;
	fn_006ca420_buffer field_a8;
	unsigned char pad_c8[0x04];
	int field_cc;
	int field_d0;
	int field_d4;
	char *field_d8;
	int field_dc;
	int field_e0;
	int field_e4;
	char *field_e8;
	int field_ec;
	unsigned char pad_f0[0x24];
};

extern int g_00c7e1fc;							// entries in the table
extern int g_00c7e200;							// entries in use
extern fn_006ca080_connection *g_00c7e204;		// the table

int fn_006ca370(fn_006ca420_buffer *buffer, int extra);
void fn_006ca420(fn_006ca420_buffer *buffer);
int fn_006ca450(fn_006ca420_buffer *buffer, const char *data, int length);
void fn_006ca590(fn_006ca420_buffer *buffer);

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
