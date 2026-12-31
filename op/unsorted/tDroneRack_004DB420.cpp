// MATCH-ONLY: tDroneRack.h declares vfunction134 for this unit only.
#define TDRONERACK_DECLARES_SLOT_134 1

#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tDroneRack.h"
#include "unsorted/tNetMsg_kCreateSeeker.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "Tiger/tcrandsequence.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tEntityShip.h"

extern long g_0083bb28;
extern int g_0085600c[];
extern tEntityMgr g_008e1060;

// HYPOTHESIS: a flag under which each shot is reported through 0x004d8916.
extern bool g_0092eabd;
void fn_004d8916(int param_1, int param_2, float param_3, int param_4, int param_5);

// HYPOTHESIS: launches the loaded drones: one, or with field_478 set one from every rack that has
// finished reloading. Each create message is delayed by the angle passed in and a random roll. The
// symbol table lists it under the message's destructor, but it only has a local of that type.
// FUNCTION: STARFLEETOP 0x004db420
void tDroneRack::fn_004db420(float param_1)
{
	tNetMsg_kCreateSeeker msg;
	msg.field_04 = fTarget;
	msg.field_0d = field_c4;
	msg.field_0c = fWeaponType;
	if (fn_004db1d8())
	{
		msg.field_0e = field_470;
		msg.field_10 = g_0085600c[field_470];
		if (g_0092eabd)
		{
			tEntity *ship = (tEntity *)vfunction33();
			int shipID = -1;
			if (ship)
				shipID = ship->fID;
			// MATCH-ONLY: the cast; 0x004d8916 is claimed with its text parameter as an int.
			fn_004d8916(shipID, fTarget, 0.0f, msg.field_10, (int)"Drone Launcher");
		}
		msg.field_12 = field_471;
		float travel = param_1 * 4.444f;
		// HYPOTHESIS: the object at 0x0090be9c is a tCRandomSequence, as in 0x004da4b6.
		int32u roll =((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(6) + 1;
		double delay = roll * 50 + travel;
		int launched = 0;
		for (int i = 0; i < field_474; i++)
		{
			if (field_478 == 0 && launched)
				break;
			if (field_484[i] <= 0.0f)
			{
				launched++;
				field_484[i] = field_4b4;
				msg.field_08 = g_008e1060.mGetNextPlayerID();
				gNetControl.mQueueMsg(&msg, 0xb, vfunction37(), delay);
				roll = ((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(6) + 1;
				delay = roll * 50 + travel;
			}
		}
		field_47c -= launched;
		vfunction103();
	}
}

// FUNCTION: STARFLEETOP 0x004db5fd
bool tDroneRack::vfunction134()
{
	// HYPOTHESIS: the object at 0x2c is the owner's tShipSystems, as in vfunction136.
	int docked = ((tShipSystems *)field_2c)->vfunction4();
	tEntityShip *ship = (tEntityShip *)((tShipSystems *)field_2c)->vfunction108();
	if (!docked && ship && !ship->fn_00419c87())
		return false;
	return field_47c - g_0083bb28 > 0 && vfunction106() > 0 && vfunction64();
}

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

// FUNCTION: STARFLEETOP 0x004db869
// FUNCTION: STARFLEETOP 0x004db85d
// FUNCTION: STARFLEETOP 0x004db853
tDroneRackA_Creator g_DroneRackA_Creator;

// FUNCTION: STARFLEETOP 0x004dd25c
void tDroneRack::vfunction65(char param_1)
{
	field_fc = param_1;
}
