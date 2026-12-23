// Unit:      unsorted/tNetMsg_kTransportMen.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include <vector>

#include "unsorted/tTransporterHoldItem.h"

#include "unsorted/tTransporterSystem.h"
#include "unsorted/tNetMsg_kTransportMen.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tShieldSystem.h"
#include "unsorted/tShipSystems.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: the system slot 76 of a ship's system set returns; it counts something and shows
// the count in a value object. Its class is not known.
class fn_004182a8_object
{
public:
	// Takes one off the count; false when there is none.
	bool fn_004182a8();

	char pad00[0xb0];
	int field_b0;
	tMinMaxFloat field_b4;
};

// FUNCTION: STARFLEETOP 0x00456a73
int tTransporterSystem::fn_00456a73(int aID)
{
	bool found = false;
	for (std::vector<tTransporterHoldItem>::iterator it = m_c4.begin(); it != m_c4.end(); it++) {
		if (it->m_0c == aID && it->m_10 > 0)
			found = true;
	}
	return found;
}

// FUNCTION: STARFLEETOP 0x00456aa5
bool tTransporterSystem::fn_00456aa5( int id, tEntityShip *source, tEntityShip *target )
{
	bool result = false;
	tNetMsg_kTransportMen msg;

	if ( g_008e1060.fn_004235fa( id ) && source )
	{
		tShieldSystem *shield = 0;
		int state = fn_00456f83( source, target, &shield );
		if ( state == -1 && target->fTeam == source->fTeam )
		{
			tShieldSystem *other = 0;
			state = fn_00456f83( target, source, &other );
			if ( other )
			{
				other->vfunction105();
				state = fn_00456f83( source, target, &shield );
			}
		}
		if ( ( state == 0 || state == 1 ) && fn_00456e51( source, target ) )
		{
			if ( state == 1 )
				shield->vfunction105();
			msg.field_8 = field_80 >= 0 ? field_80 : id;
			int destination = vfunction37();
			msg.field_c = destination;
			msg.field_10 = field_c0;
			if ( field_c0 == 2 )
			{
				fn_004182a8_object *to = (fn_004182a8_object *)( (tShipSystems *)source->field_ad4 )->vfunction77();
				fn_004182a8_object *from = (fn_004182a8_object *)( (tShipSystems *)field_2c )->vfunction77();
				if ( from && to && from->fn_004182a8() )
				{
					tMinMaxFloat *shown = &to->field_b4;
					shown->vfunction3( (float)++to->field_b0 );
					result = true;
					gNetControl.mQueueMsg( &msg, 0x24, destination, 250.0 );
					fn_0045621a( 1 );
				}
			}
			else
			{
				tTransporterSystem *system = (tTransporterSystem *)( (tShipSystems *)source->field_ad4 )->vfunction88();
				if ( system && fn_00456e0d( field_c0, 1 ) )
				{
					system->fn_00456d81( field_c0, 1 );
					result = true;
					gNetControl.mQueueMsg( &msg, 0x24, destination, 250.0 );
					fn_0045621a( 1 );
				}
			}
		}
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x00456c50
bool tTransporterSystem::fn_00456c50( int id, tEntityShip *source, tEntityShip *target )
{
	bool result = false;
	tNetMsg_kTransportMen msg;

	if ( ( id >= 0 || field_80 >= 0 ) && source->field_86c != 0x11 )
	{
		tShieldSystem *shield = 0;
		int state = fn_00456f83( source, target, &shield );
		if ( ( state == 0 || state == 1 ) && fn_00456e51( source, target ) )
		{
			fn_00456e0d( field_c0, 1 );
			if ( state == 1 )
				shield->vfunction105();
			msg.field_4 = 3;
			msg.field_8 = field_80 >= 0 ? field_80 : id;
			msg.field_c = vfunction37();
			msg.field_10 = field_c0;
			gNetControl.mQueueMsg( &msg, 0x24, msg.field_c, 250.0 );
			fn_0045621a( 1 );
			result = true;
		}
		else
			g_0084b47c->vfunction7( 0x73, -1 );
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x00456d81
void tTransporterSystem::fn_00456d81(int aID, int aCount)
{
	bool found = false;
	for (std::vector<tTransporterHoldItem>::iterator it = m_c4.begin(); it != m_c4.end(); it++) {
		if (it->m_0c == aID) {
			it->m_10 += aCount;
			found = true;
		}
	}
	if (!found) {
		tTransporterHoldItem item;
		item.m_0c = aID;
		item.m_10 = aCount;
		if (aCount > 0)
			m_c4.push_back(item);
	}
}
