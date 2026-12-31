// Unit:      unsorted/tShipSystemMask_00445A14.cpp
// Functions: 0x00445a14 to 0x00445fe1, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipSystemMask.h"
#include "unsorted/tShip.h"
#include "unsorted/tStoresState.h"
#include "unsorted/tEntity.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tIndividualShipSystem.h"

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

// FUNCTION: STARFLEETOP 0x00445a14
tShipSystemMask &tShipSystemMask::operator=(const tShipSystemMask &other)
{
	// HYPOTHESIS: the three getters are declared non-const, so the source's constness is cast away.
	tShipSystemMask &source = (tShipSystemMask &) other;
	tDamageState *damage = (tDamageState *) source.fn_00447cf2();
	tStoresState *stores = (tStoresState *) source.fn_00447ce4();
	tOfficerList *officers = (tOfficerList *) source.fn_00447ceb();
	((tDamageState *) field_0xe4)->fn_00450e41(*damage);
	((tStoresState *) field_0xe8)->fn_004457b7(*stores);
	*(tOfficerList *) field_0xec = *officers;
	field_0x4 = other.field_0x4;
	strcpy(field_0x5, other.field_0x5);
	field_0x88 = other.field_0x88;
	return *this;
}

// Takes the two levels of each weapon and system of the ship into tDamageState, the reverse of
// 0x00445fe1. Entry 13 is written twice, as in the original.
// FUNCTION: STARFLEETOP 0x00445a8c
void tShipSystemMask::fn_00445a8c(tObject_0042496f *ship)
{
	if (ship && ship->field_0xad4)
	{
		tShipSystems *systems = (tShipSystems *) ship->field_0xad4;
		tIndividualShipSystem **weapons = (tIndividualShipSystem **) systems->vfunction58();
		for (int i = 0; i < 25; i++)
		{
			if (weapons[i])
			{
				((tDamageState *) field_0xe4)->field_0x3e[i] = weapons[i]->vfunction11();
				((tDamageState *) field_0xe4)->field_0x57[i] = weapons[i]->vfunction10();
			}
		}

		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction59())
		{
			((tDamageState *) field_0xe4)->field_0xc[0] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[0] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction60())
		{
			((tDamageState *) field_0xe4)->field_0xc[1] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[1] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction61())
		{
			((tDamageState *) field_0xe4)->field_0xc[2] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[2] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction62())
		{
			((tDamageState *) field_0xe4)->field_0xc[3] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[3] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction63())
		{
			((tDamageState *) field_0xe4)->field_0xc[4] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[4] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction64())
		{
			((tDamageState *) field_0xe4)->field_0xc[5] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[5] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction68())
		{
			((tDamageState *) field_0xe4)->field_0xc[6] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[6] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction69())
		{
			((tDamageState *) field_0xe4)->field_0xc[7] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[7] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction71())
		{
			((tDamageState *) field_0xe4)->field_0xc[8] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[8] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction72())
		{
			((tDamageState *) field_0xe4)->field_0xc[9] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[9] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction73())
		{
			((tDamageState *) field_0xe4)->field_0xc[10] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[10] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction74())
		{
			((tDamageState *) field_0xe4)->field_0xc[11] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[11] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction75())
		{
			((tDamageState *) field_0xe4)->field_0xc[12] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[12] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction76())
		{
			((tDamageState *) field_0xe4)->field_0xc[13] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[13] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction87())
		{
			((tDamageState *) field_0xe4)->field_0xc[14] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[14] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction88())
		{
			((tDamageState *) field_0xe4)->field_0xc[15] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[15] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction76())
		{
			((tDamageState *) field_0xe4)->field_0xc[13] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[13] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction89())
		{
			((tDamageState *) field_0xe4)->field_0xc[16] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[16] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction91())
		{
			((tDamageState *) field_0xe4)->field_0xc[17] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[17] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction92())
		{
			((tDamageState *) field_0xe4)->field_0xc[18] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[18] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction93())
		{
			((tDamageState *) field_0xe4)->field_0xc[19] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[19] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction95())
		{
			((tDamageState *) field_0xe4)->field_0xc[20] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[20] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction96())
		{
			((tDamageState *) field_0xe4)->field_0xc[21] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[21] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction97())
		{
			((tDamageState *) field_0xe4)->field_0xc[22] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[22] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction99())
		{
			((tDamageState *) field_0xe4)->field_0xc[23] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[23] = system->vfunction10();
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction100())
		{
			((tDamageState *) field_0xe4)->field_0xc[24] = system->vfunction11();
			((tDamageState *) field_0xe4)->field_0x25[24] = system->vfunction10();
		}
	}
}

// Gives each weapon and system of the ship the two levels tDamageState holds for it. Entry 8
// takes the constant 6 in place of its own first level.
// HYPOTHESIS: the levels are signed here; tDamageState declares its four arrays unsigned.
// FUNCTION: STARFLEETOP 0x00445fe1
void tShipSystemMask::fn_00445fe1(tObject_0042496f *ship)
{
	if (ship && ship->field_0xad4)
	{
		tShipSystems *systems = (tShipSystems *) ship->field_0xad4;
		tIndividualShipSystem **weapons = (tIndividualShipSystem **) systems->vfunction58();
		for (int i = 0; i < 25; i++)
		{
			if (weapons[i])
			{
				weapons[i]->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0x3e[i] << 7);
				weapons[i]->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x57[i] << 7);
			}
		}

		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction59())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[0] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[0] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction60())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[1] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[1] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction61())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[2] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[2] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction62())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[3] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[3] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction63())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[4] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[4] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction64())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[5] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[5] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction68())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[6] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[6] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction69())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[7] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[7] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction71())
		{
			system->vfunction57(6 << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[8] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction72())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[9] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[9] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction73())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[10] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[10] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction74())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[11] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[11] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction75())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[12] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[12] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction87())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[14] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[14] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction88())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[15] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[15] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction76())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[13] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[13] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction89())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[16] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[16] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction91())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[17] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[17] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction92())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[18] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[18] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction93())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[19] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[19] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction95())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[20] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[20] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction96())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[21] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[21] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction97())
		{
			if ((signed char) ((tDamageState *) field_0xe4)->field_0xc[22])
			{
				system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[22] << 7);
				system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[22] << 7);
			}
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction99())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[23] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[23] << 7);
		}
		if (tIndividualShipSystem *system = (tIndividualShipSystem *) systems->vfunction100())
		{
			system->vfunction57((signed char) ((tDamageState *) field_0xe4)->field_0xc[24] << 7);
			system->vfunction55((signed char) ((tDamageState *) field_0xe4)->field_0x25[24] << 7);
		}
		systems->vfunction40();
	}
}
