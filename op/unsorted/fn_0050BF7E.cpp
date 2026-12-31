#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntity_Weapon.h"
#include "unsorted/tObject_0092deb4.h"

extern double g_00c7c150;

void fn_0050bfaa( void );

#include "unsorted/fn_0050bf7e_Self.h"
#define fn_0050c35e_entry_CTOR	// MATCH-ONLY: see the header
#include "unsorted/fn_0050c35e_entry.h"
#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a guarded static of a common header; its object is not known.
// FUNCTION: STARFLEETOP 0x0050bf04
void fn_0050bf04()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; no unit reads it by name yet.
// FUNCTION: STARFLEETOP 0x0050bf15
tMatrix g_009692e8;

// HYPOTHESIS: four timers; the exe gives no names.
// FUNCTION: STARFLEETOP 0x0050bf2c
fn_0050bf7e_Self g_009692d8;

// FUNCTION: STARFLEETOP 0x0050bf3b
fn_0050bf7e_Self g_009692c8;

// FUNCTION: STARFLEETOP 0x0050bf4a
fn_0050bf7e_Self g_009692b8;

// FUNCTION: STARFLEETOP 0x0050bf59
fn_0050bf7e_Self g_009692a8;

// HYPOTHESIS: the list of up to 25 pairs that unit fn_0050C000.cpp works on.
// FUNCTION: STARFLEETOP 0x0050bf68
fn_0050c35e_entry g_009691e0[25];

// FUNCTION: STARFLEETOP 0x0050bf7e
void __fastcall fn_0050bf7e( fn_0050bf7e_Self *self, int unused, float v )
{
	if (v != 0.0f)
	{
		float t = g_00c7c150;
		float u = v;
		self->m04 = t;
		self->m08 = u;
		self->m00 = 1;
	}
	else
	{
		fn_0050bfaa();
	}
}

// FUNCTION: STARFLEETOP 0x0050bfae
bool __fastcall fn_0050bfae( fn_0050bf7e_Self *self )
{
	double g = g_00c7c150;
	double d = g - self->m04;
	if (d > self->m08)
	{
		self->m00 = 0;
		return true;
	}
	self->m00 = 1;
	return false;
}

extern tEntityMgr g_008e1060;

// HYPOTHESIS: a pair the function below compares its two results with; the first is a ship's
// value at 0x86c or 0x17, the second a number from 1 to 6.
extern int g_008587a4;
extern int g_008587a8;

// HYPOTHESIS: an inline function that gives the relation of a team to the value slot 33 returns;
// the register allocation of 0x0050bfcd shows it. The original name is not known.
inline int fn_0050bfcd_relation( int aTeam )
{
	return gObject_0090be60->fn_00427581(gObject_0092deb4->vfunction33(), aTeam);
}

// HYPOTHESIS: looks through the listed entities for one near the player's ship, or a weapon of
// another owner, that is worth reporting. It returns whether there is one, and in its arguments
// the first whose pair differs from the globals above.
// FUNCTION: STARFLEETOP 0x0050bfcd
bool fn_0050bfcd( int *aClass, int *aReason )
{
	bool found = false;
	int shipClass = -1;
	*aReason = 0;

	tEntity *player = g_008e1060.fn_004249c0(g_008e1060.mGetPlayersControledEntity());
	if (!player)
		return false;

	for (tEntity *entity = g_008e1060.fn_0055f269(); entity; entity = entity->fPrev)
	{
		tEntity_Weapon *weapon = g_008e1060.mCastToWeapon(entity);
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_004249c0(entity);
		tEntity *physical = (tEntity *)g_008e1060.fn_00424a24(entity);

		if (weapon && weapon->vfunction68() != gObject_0092deb4->vfunction13(0))
		{
			ship = (tObject_0042496f *)g_008e1060.fn_0042496f(weapon->vfunction68());
			if (ship)
			{
				int ownerRelation = fn_0050bfcd_relation(ship->field_0x60);
				if (ownerRelation == 5 || ownerRelation == 6)
				{
					if (ship->field_0x870 == 6)
					{
						if (shipClass == -1 && (ship->field_0x86c != g_008587a4 || g_008587a8 != 2))
						{
							*aReason = 2;
							shipClass = ship->field_0x86c;
						}
					}
					else
					{
						if (shipClass == -1 && (ship->field_0x86c != g_008587a4 || g_008587a8 != 1))
						{
							*aReason = 1;
							shipClass = ship->field_0x86c;
						}
					}
					found = true;
				}
			}
		}

		int relation = 0;
		if (physical)
		{
			if (ship)
				relation = fn_0050bfcd_relation(ship->field_0x60);

			tPoint3 offset = player->fCurrPos - physical->fCurrPos;
			float distance = offset * offset;

			switch (physical->vfunction18())
			{
			case 0x1a:
			case 0x1b:
			case 0x1c:
			case 0x1d:
				if (distance < 675.0f * 675.0f && shipClass == -1 && (g_008587a4 != 0x17 || g_008587a8 != 6))
				{
					*aReason = 6;
					shipClass = 0x17;
					found = true;
				}
				break;
			default:
				if (ship && (relation == 5 || relation == 6))
				{
					if (ship->field_0x870 == 6)
					{
						if (distance < 900.0f * 900.0f)
						{
							if (shipClass == -1 && (ship->field_0x86c != g_008587a4 || g_008587a8 != 2))
							{
								*aReason = 2;
								shipClass = ship->field_0x86c;
							}
							found = true;
						}
					}
					else
					{
						if (distance < 450.0f * 450.0f)
						{
							if (shipClass == -1 && (ship->field_0x86c != g_008587a4 || g_008587a8 != 1))
							{
								*aReason = 1;
								shipClass = ship->field_0x86c;
							}
							found = true;
						}
					}
				}
				break;
			case 0x17:
				if (distance < 675.0f * 675.0f && shipClass == -1 && (g_008587a4 != 0x17 || g_008587a8 != 3))
				{
					*aReason = 3;
					shipClass = 0x17;
					found = true;
				}
				break;
			case 0x16:
				if (distance < 675.0f * 675.0f && shipClass == -1 && (g_008587a4 != 0x17 || g_008587a8 != 5))
				{
					*aReason = 5;
					shipClass = 0x17;
					found = true;
				}
				break;
			case 3:
				if (distance < 450.0f * 450.0f && shipClass == -1 && (g_008587a4 != 0x17 || g_008587a8 != 4))
				{
					*aReason = 4;
					shipClass = 0x17;
					found = true;
				}
				break;
			}
		}
	}

	if (shipClass >= 0)
		*aClass = shipClass;
	return found;
}
