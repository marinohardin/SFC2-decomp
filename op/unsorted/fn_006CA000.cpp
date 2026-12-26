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
	unsigned char pad_00[0x20];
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
	unsigned char pad_2c[0x14];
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
	unsigned char pad_dc[0x0c];
	char *field_e8;
	int field_ec;
	unsigned char pad_f0[0x24];
};

extern int g_00c7e1fc;							// entries in the table
extern int g_00c7e200;							// entries in use
extern fn_006ca080_connection *g_00c7e204;		// the table

void fn_006ca420(fn_006ca420_buffer *buffer);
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
