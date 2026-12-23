#include "unsorted/tDroneRack.h"
#include "unsorted/tObject_0090b730.h"

long __fastcall fn_005c7fb3(char* param_1);

// The constructor initializes this shared reload offset at 0x004dacd5.
extern long g_0083bb28;
extern int g_00855ff0[];
extern long g_00856044[];
extern int g_0085600c[];
extern const int g_007a6a5c[];

// FUNCTION: STARFLEETOP 0x004dade9
float tDroneRack::vfunction79()
{
	return 1.0f - field_484[0];
}

// FUNCTION: STARFLEETOP 0x004dadf2
float tDroneRack::vfunction109()
{
	return 1.0f - field_484[1];
}

// FUNCTION: STARFLEETOP 0x004dadfb
float tDroneRack::vfunction110()
{
	return 1.0f - field_484[2];
}

// FUNCTION: STARFLEETOP 0x004dae04
float tDroneRack::vfunction111()
{
	return 1.0f - field_484[3];
}

// FUNCTION: STARFLEETOP 0x004db077
void tDroneRack::fn_004db077(int param_1)
{
	field_474 = param_1;
	vfunction57(param_1 << 7);
	vfunction55(field_474 << 7);
	fn_004db152();
}

// FUNCTION: STARFLEETOP 0x004db0af
void tDroneRack::fn_004db0af()
{
	tObject_0090b730* settings = &gObject_0090b730;
	field_470 = 0;

	int state = settings->fn_0060ca4f();
	if (state == 5 || state == 4)
	{
		long level = fn_005c7fb3((char*) settings);
		if (level < 4)
			field_471 = 0;
		else if (level < 17)
			field_471 = 1;
		else
			field_471 = 2;
	}
	else
	{
		if (settings->fn_0060ca9e() == 0)
			field_471 = 0;
		else if (settings->fn_0060ca9e() == 1)
			field_471 = 1;
		else
			field_471 = 2;
	}

	if (fWeaponType == 45)
	{
		field_470 = 3;
		field_471 = 2;
	}
	else if (fWeaponType == 46)
	{
		field_470 = 4;
		field_471 = 1;
	}
	else if (fWeaponType == 47)
		field_470 = 2;
}

// FUNCTION: STARFLEETOP 0x004db152
void tDroneRack::fn_004db152()
{
	field_47c = g_0083bb28;
	float* reload = field_484;
	int count = 4;
	do {
		*reload++ = field_4b4;
	} while (--count);

	// MATCH-ONLY: the original reads the members again after storing field_480, and these two
	// references give that and its order of factors.
	long& done = field_480;
	long& number = field_4b8;
	done = field_474 * number * 4 / g_00856044[field_470]
		+ g_0083bb28 * 2 - field_47c;
	field_480 += (field_4bc - 1) * field_474 * number * 2 / g_00856044[field_470];
}

// FUNCTION: STARFLEETOP 0x004db1d8
int tDroneRack::fn_004db1d8()
{
	int count;
	if (field_478 == 1)
	{
		count = vfunction106();
		int left = field_47c - g_0083bb28;
		if (count > left)
			return left;
	}
	else
		count = field_47c - g_0083bb28 > 0;
	return count;
}

// FUNCTION: STARFLEETOP 0x004db218
void tDroneRack::vfunction124(int param_1)
{
	fHolding = param_1;
}

// FUNCTION: STARFLEETOP 0x004db225
float tDroneRack::vfunction114(unsigned char param_1, int param_2, int param_3)
{
	if (param_3 >= 11)
		param_3 = 10;
	return g_0085600c[field_470] * g_007a6a5c[param_3];
}

// FUNCTION: STARFLEETOP 0x004db253
float tDroneRack::vfunction118(unsigned char param_1)
{
	return g_0085600c[field_470];
}

// FUNCTION: STARFLEETOP 0x004db2dc
int tDroneRack::vfunction149()
{
	return g_00855ff0[field_470];
}
