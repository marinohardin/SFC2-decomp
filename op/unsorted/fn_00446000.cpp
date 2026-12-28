// Unit:      unsorted/fn_00446000.cpp
// Functions: 0x004466ba to 0x00446d3d, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipSystemMask.h"
#include "unsorted/tShip.h"
#include "unsorted/tStoresState.h"
#include "unsorted/tEntity.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tDroneRack.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tTransporterSystem.h"
#include "unsorted/fn_004a9803_Object.h"
#include "unsorted/tDamageControlGroupSystem.h"
#include "unsorted/tEngineeringOfficerSystem.h"
#include "unsorted/fn_0040a5f5_Object.h"

extern long g_0083bb28;	// what a tObfuscatedNumber adds to its value

template<>
void std::vector< tTransporterHoldItem >::push_back( const tTransporterHoldItem& _X );

// MATCH-ONLY: inline readers and writers for 0x004466ba. It loads each count at its full width before
// it stores the low part, and addresses the per-weapon arrays index first, as when both go through
// inline functions; written out as plain assignments they load a word and address base first.
// HYPOTHESIS: the original had such members on the classes; their names are not known.
inline int fn_inline_get(const int &value) { return value; }
inline int fn_inline_get(const long &value) { return value; }
inline short fn_inline_get(const short &value) { return value; }
inline void fn_inline_set1a(tStoresState *stores, int i, short value) { stores->m0c.m1a[i] = value; }
inline void fn_inline_set4c(tStoresState *stores, int i, short value) { stores->m0c.m4c[i] = value; }
inline void fn_inline_set7e(tStoresState *stores, int i, short value) { stores->m0c.m7e[i] = value; }
inline void fn_inline_setb0(tStoresState *stores, int i, short value) { stores->m0c.mb0[i] = value; }
inline void fn_inline_set116(tStoresState *stores, int i, short value) { stores->m116[i] = value; }
inline void fn_inline_set148(tStoresState *stores, int i, short value) { stores->m148[i] = value; }
// The three that clear an entry take the pointer and the index by reference: with the pointer by
// value the zero is loaded before the pointer is, with the index by value the base comes first.
inline void fn_inline_clear1a(tStoresState *&stores, const int &i) { stores->m0c.m1a[i] = 0; }
inline void fn_inline_clear4c(tStoresState *&stores, const int &i) { stores->m0c.m4c[i] = 0; }
inline void fn_inline_clear7e(tStoresState *&stores, const int &i) { stores->m0c.m7e[i] = 0; }

// Fills the stores' state from the ship: its weapons (the drone racks with their counts), shuttles,
// transported items, marines, engineers and the counts of the system slot 78 returns.
// HYPOTHESIS: not exact in one instruction only: the store that clears mb0[i] addresses the index
// first in the original ([edi+ecx-0x5a]) and the base first here.
// FUNCTION: STARFLEETOP 0x004466ba
void tShipSystemMask::fn_004466ba(tObject_0042496f *ship)
{
	if (ship)
	{
		tDamageState *&damage = (tDamageState *&) field_0xe4;
		tBaseWeapon **weapons = (tBaseWeapon **) ((tShipSystems *) ship->field_0xad4)->vfunction58();
		((tStoresState *) field_0xe8)->m0c.m0c = true;
		((tStoresState *) field_0xe8)->m0c.m0d = true;
		((tStoresState *) field_0xe8)->m0c.m0e = 0;
		((tStoresState *) field_0xe8)->m0c.m0f = 0;
		((tStoresState *) field_0xe8)->m0c.m10 = 0;
		((tStoresState *) field_0xe8)->m0c.m12 = 0;
		((tStoresState *) field_0xe8)->m0c.m14 = 0;
		((tStoresState *) field_0xe8)->m0c.m16 = 0;
		((tStoresState *) field_0xe8)->m0c.m18 = 0;
		for (int i = 0; i < 25; i++)
		{
			fn_inline_set116((tStoresState *) field_0xe8, i, -1);
			fn_inline_clear1a((tStoresState *&) field_0xe8, i);
			fn_inline_clear4c((tStoresState *&) field_0xe8, i);
			fn_inline_clear7e((tStoresState *&) field_0xe8, i);
			((tStoresState *) field_0xe8)->m0c.mb0[i] = 0;
			if (weapons[i])
			{
				fn_inline_set116((tStoresState *) field_0xe8, i, (short) ((signed char) damage->field_0x57[i] / (signed char) damage->field_0x3e[i] * 1000.0f));
				switch (weapons[i]->fWeaponType)
				{
				case 0: case 1: case 2: case 3: case 4: case 5: case 6:
				case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
				case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
				case 24: case 25: case 26: case 27: case 28: case 29: case 30:
				case 32: case 33: case 34: case 35: case 36:
				case 57: case 58: case 59:
					fn_inline_set148((tStoresState *) field_0xe8, i, weapons[i]->vfunction129());
					break;
				case 37: case 38: case 39: case 40: case 41: case 42: case 43: case 44:
				case 45: case 46: case 47:
					{
						tDroneRack *rack = (tDroneRack *) weapons[i];
						char type = rack->field_470;
						char kind = rack->field_471;
						((tStoresState *) field_0xe8)->m0c.m0e = type;
						((tStoresState *) field_0xe8)->m0c.m0f = kind;
					}
					fn_inline_set7e((tStoresState *) field_0xe8, i, fn_inline_get(((tDroneRack *) weapons[i])->field_474));
					fn_inline_set4c((tStoresState *) field_0xe8, i, ((tDroneRack *) weapons[i])->field_480 - g_0083bb28);
					fn_inline_set1a((tStoresState *) field_0xe8, i, ((tDroneRack *) weapons[i])->field_47c - g_0083bb28);
					fn_inline_setb0((tStoresState *) field_0xe8, i, fn_inline_get(((tDroneRack *) weapons[i])->field_4b8));
					((tStoresState *) field_0xe8)->m0c.m10 = ((tDroneRack *) weapons[i])->field_4bc;
					((tStoresState *) field_0xe8)->m0c.m12 += ((tStoresState *) field_0xe8)->m0c.m7e[i];
					((tStoresState *) field_0xe8)->m0c.m16 += ((tStoresState *) field_0xe8)->m0c.m1a[i];
					((tStoresState *) field_0xe8)->m0c.m18 += ((tStoresState *) field_0xe8)->m0c.m4c[i];
					((tStoresState *) field_0xe8)->m0c.m14 += ((tStoresState *) field_0xe8)->m0c.m1a[i] + ((tStoresState *) field_0xe8)->m0c.m4c[i];
					break;
				}
			}
		}

		tShuttleBaySystem *shuttles = (tShuttleBaySystem *) ((tShipSystems *) ship->field_0xad4)->vfunction89();
		if (shuttles)
		{
			((tStoresState *) field_0xe8)->mf1 = shuttles->vfunction106();
			((tStoresState *) field_0xe8)->mf0 = shuttles->vfunction105();
			((tStoresState *) field_0xe8)->mf2 = shuttles->vfunction104() + shuttles->fn_0044fa4c();
			((tStoresState *) field_0xe8)->mf2 += shuttles->vfunction109();
			((tStoresState *) field_0xe8)->mf2 += shuttles->vfunction107();
			((tStoresState *) field_0xe8)->mf2 += shuttles->vfunction108();
			for (int i = 0; i < 4; i++)
			{
				((tStoresState *) field_0xe8)->m182[i] = shuttles->vfunction134(i) + shuttles->vfunction116(i);
				((tStoresState *) field_0xe8)->m17e[i] = shuttles->vfunction135(i);
				((tStoresState *) field_0xe8)->m17a[i] = shuttles->vfunction136(i);
				((tStoresState *) field_0xe8)->m186[i] = shuttles->vfunction110(i);
				((tStoresState *) field_0xe8)->m18c[i] = shuttles->vfunction112(i);
			}
		}
		else
		{
			((tStoresState *) field_0xe8)->mf1 = 0;
			((tStoresState *) field_0xe8)->mf0 = 0;
			((tStoresState *) field_0xe8)->mf2 = 0;
			((tStoresState *) field_0xe8)->mf5 = 0;
			((tStoresState *) field_0xe8)->mf8 = 0;
			((tStoresState *) field_0xe8)->mfb = 0;
			for (int i = 0; i < 4; i++)
			{
				((tStoresState *) field_0xe8)->m182[i] = 0;
				((tStoresState *) field_0xe8)->m17e[i] = 0;
				((tStoresState *) field_0xe8)->m17a[i] = 0;
				((tStoresState *) field_0xe8)->m186[i] = 0;
				((tStoresState *) field_0xe8)->m18c[i] = "";
			}
		}

		tTransporterSystem *transporters = (tTransporterSystem *) ((tShipSystems *) ship->field_0xad4)->vfunction88();
		if (transporters)
		{
			((tStoresState *) field_0xe8)->fn_004525bb();
			for (int i = 0; i < 29; i++)
			{
				int count = transporters->fn_00456a73(i);
				if (count > 0)
				{
					tTransporterHoldItem item;
					item.m_10 = count;
					item.m_0c = i;
					((tStoresState *) field_0xe8)->mfc.push_back(item);
				}
			}
		}

		fn_004a9803_Object *marines = (fn_004a9803_Object *) ((tShipSystems *) ship->field_0xad4)->vfunction84();
		if (marines)
		{
			((tStoresState *) field_0xe8)->m112[0] = marines->fn_004380e2(true);
			((tStoresState *) field_0xe8)->m10f[0] = fn_inline_get(*(short *) marines->pad9a);
			((tStoresState *) field_0xe8)->m10c[0] = fn_inline_get(marines->field_98);
		}

		tEngineeringOfficerSystem *engineer = (tEngineeringOfficerSystem *) ((tShipSystems *) ship->field_0xad4)->vfunction77();
		if (engineer)
		{
			((tStoresState *) field_0xe8)->m10f[2] = 0;
			tDamageControlGroupSystem *group = (tDamageControlGroupSystem *) ((tShipSystems *) ship->field_0xad4)->vfunction71();
			if (group)
				((tStoresState *) field_0xe8)->m10f[2] = group->fn_00438c64();
			((tStoresState *) field_0xe8)->m112[2] = fn_inline_get(engineer->field_b0);
			if (((tStoresState *) field_0xe8)->m112[2] == -1)
				((tStoresState *) field_0xe8)->m112[2] = ((tStoresState *) field_0xe8)->m10f[2];
			((tStoresState *) field_0xe8)->m10c[2] = ((tStoresState *) field_0xe8)->m10f[2] * 5;
		}
		else
		{
			((tStoresState *) field_0xe8)->m10c[2] = 0;
			((tStoresState *) field_0xe8)->m112[2] = 0;
			((tStoresState *) field_0xe8)->m10f[2] = 0;
		}

		fn_0040a5f5_Object *system = (fn_0040a5f5_Object *) ((tShipSystems *) ship->field_0xad4)->vfunction79();
		if (system)
		{
			((tStoresState *) field_0xe8)->m112[1] = fn_inline_get(system->field_0xf0);
			((tStoresState *) field_0xe8)->m10f[1] = fn_inline_get(system->field_0x100);
			((tStoresState *) field_0xe8)->m10c[1] = fn_inline_get(system->field_0xfc);
		}
	}
}
