//	fn_004288d1_Data.h: the fields of the 0x20e0-byte object at +0xa44 of a ship.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004288d1_Data_h
#define fn_004288d1_Data_h 1

#include "unsorted/fn_004d703f_Array.h"
#include "unsorted/tObject_00528a11.h"

class tEntityShip;
class fn_004afa40_Array;

// HYPOTHESIS: one weapon's table: how many values, the values, and two more things
// 0x00429130 and 0x004291a7 test.
struct fn_00429103_Table
{
	unsigned char field_00;      // +0x0
	float field_04[4];           // +0x4
	int field_14;                // +0x14
	char field_18[10];           // +0x18
};

// HYPOTHESIS: an object the one below owns, with a counted array at +0x24.
struct fn_00429130_Entry
{
	char pad00[0x24];
	fn_004d703f_Array field_24;  // +0x24
};

// HYPOTHESIS: another, known from 0x00429130 (+0x30) and 0x00429220 (the rest).
struct fn_00429130_Source
{
	char pad00[0x24];
	int field_24;                // +0x24
	int field_28;                // +0x28
	float field_2c;              // +0x2c
	float field_30;              // +0x30
	float field_34;              // +0x34
};

// HYPOTHESIS: the data of fn_004288d1_Object, which its callers also reach as tObject_00429103.
struct fn_004288d1_Data
{
	// HYPOTHESIS: inline in 0x004287d9, which sets the ship and the flag before it builds field_13c.
	fn_004288d1_Data( tEntityShip *pShip ) : field_00( pShip ), field_04( false ) {}

	tEntityShip *field_00;               // +0x0
	bool field_04;                       // +0x4
	fn_00429103_Table *field_08[25];     // +0x8
	fn_00429130_Entry *field_6c[25];     // +0x6c
	fn_00429130_Source *field_d0[25];    // +0xd0
	char pad134[0x8];
	tObject_00528a11 field_13c;          // +0x13c
	char pad160[0x14];
	char field_174[10][0x324];           // +0x174, each a fn_004d703f_Array
	fn_004afa40_Array *field_20dc;       // +0x20dc
};

#endif // fn_004288d1_Data_h
