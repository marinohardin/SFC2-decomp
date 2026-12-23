#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tDroneRack.h"

extern long g_0083bb28;

// FUNCTION: STARFLEETOP 0x004db65f
void tDroneRack::vfunction100()
{
	tBaseWeapon::vfunction100();
	float* reload = field_484;
	int count = 4;
	do {
		*reload++ = field_4b4;
	} while (--count);
}

// FUNCTION: STARFLEETOP 0x004db680
void tDroneRack::vfunction102()
{
	if (field_47c - g_0083bb28 > vfunction106())
	{
		// MATCH-ONLY: the local makes the global load before it is added to the count.
		int loaded = vfunction106();
		field_47c = g_0083bb28 + loaded;
	}
	for (int i = vfunction106(); i < 4; i++)
		field_484[i] = field_4b4;
}

// FUNCTION: STARFLEETOP 0x004db6e7
float tDroneRack::vfunction74(float param_1, float param_2)
{
	int count = vfunction106();
	int reloading = 0;
	for (int i = 0; i < count; i++)
	{
		if (field_484[i] > 0.0f)
		{
			reloading++;
			if (field_480 - g_0083bb28 >= reloading)
			{
				field_484[i] -= param_2;
				if (field_484[i] <= 0.0f)
				{
					// MATCH-ONLY: reading the member through a reference here, but not in the
					// increment, keeps the compiler from reusing the value it read.
					long& loaded = field_47c;
					if (count - (loaded - g_0083bb28) > 0)
					{
						field_47c++;
						field_480--;
					}
					field_484[i] = 0.0f;
				}
			}
		}
	}
	if (field_484[0] > field_484[1])
		fn_004d871f(&field_484[0], &field_484[1]);
	if (field_484[0] > field_484[2])
		fn_004d871f(&field_484[0], &field_484[2]);
	if (field_484[0] > field_484[3])
		fn_004d871f(&field_484[0], &field_484[3]);
	if (field_484[1] > field_484[2])
		fn_004d871f(&field_484[1], &field_484[2]);
	if (field_484[1] > field_484[3])
		fn_004d871f(&field_484[1], &field_484[3]);
	if (field_484[2] > field_484[3])
		fn_004d871f(&field_484[2], &field_484[3]);
	return param_1;
}

// FUNCTION: STARFLEETOP 0x004db81c
float tDroneRack::vfunction135(unsigned char param_1)
{
	int count = field_474;
	float lowest = field_4b4;
	if (count >= 0) {
		float* p = field_484;
		int remaining = count + 1;
		do {
			if (lowest > *p)
				lowest = *p;
			p++;
		} while (--remaining);
	}
	return lowest;
}

// FUNCTION: STARFLEETOP 0x004db85d
// FUNCTION: STARFLEETOP 0x004db853
tDroneRackA_Creator g_DroneRackA_Creator;

// FUNCTION: STARFLEETOP 0x004dd25c
void tDroneRack::vfunction65(char param_1)
{
	field_fc = param_1;
}
