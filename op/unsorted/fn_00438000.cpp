// Unit:      unsorted/fn_00438000.cpp
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004a9803_Object.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tEntity.h"

// FUNCTION: STARFLEETOP 0x0043800f
unsigned short fn_004a9803_Object::fn_0043800f( short param_1 )
{
	short count = (short)(param_1 * 32.0f);
	if( count < field_94 )
		field_94 -= count;
	else
		field_94 = 0;
	return (unsigned short)(field_94 * (1.0f / 32.0f));
}

// MATCH-ONLY: the scale 32.0f at 0x007961b0, read as a global that a call could change: with a
// literal the compiler moves the conversion past the calls, which the original does not.
extern float g_007961b0;

// FUNCTION: STARFLEETOP 0x00438070
bool fn_004a9803_Object::fn_00438070( short param_1, int param_2 )
{
	short count = (short)(param_1 * g_007961b0);
	tEntity *ship = (tEntity *)field_2c->vfunction108();
	if( ship )
	{
		// The original stores the result and does not use it.
		// MATCH-ONLY: volatile keeps the store.
		int team = ship->fTeam;
		volatile int relation = gObject_0090be60->fn_00427581( team, param_2 );
		int left = (int)(field_94 - count);
		if( left >= 0 )
		{
			field_94 = left;
			return true;
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x004380e2
unsigned short fn_004a9803_Object::fn_004380e2( bool param_1 )
{
	return (unsigned short)((param_1 ? field_94 : field_9c) * (1.0f / 32.0f));
}

// HYPOTHESIS: the strength left, the bridges and the boarding parties, as a part of the highest.
// FUNCTION: STARFLEETOP 0x00438105
float fn_004a9803_Object::fn_00438105()
{
	if( field_c0 > 0.0f )
	{
		int first = field_b0 ? field_b0->vfunction10() : 0;
		int second = field_b4 ? field_b4->vfunction10() : 0;
		int third = field_b8 ? field_b8->vfunction10() : 0;
		int fourth = field_bc ? field_bc->vfunction10() : 0;
		float strength = (first + second + third + fourth) * 32.0f + field_94;
		if( strength > field_c0 )
			field_c0 = strength;
		return strength / field_c0;
	}
	return 0.0f;
}
