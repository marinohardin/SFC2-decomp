// Unit:      unsorted/fn_006CB000.cpp
// Functions: 0x006cb080 to 0x006cbea0, 23 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <winsock.h>
#include <stdio.h>
#include <string.h>
#include "unsorted/fn_006ca080_connection.h"
#include "unsorted/fn_006cc070_owner.h"
#include "unsorted/fn_006cc0f0_slot.h"

void fn_006bf550(int);
void fn_006cbb10(int *);
void fn_006c1560(fn_006c1510_pool *pool);
void fn_006bf660(fn_006bf5f0_table *table);
int fn_006cb9a0(fn_006cc070_owner *owner);
int fn_006cb9f0(fn_006cc070_owner *owner, int, int, int);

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
