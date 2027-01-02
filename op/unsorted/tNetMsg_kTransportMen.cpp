// Unit:      unsorted/tNetMsg_kTransportMen.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include <vector>

#include "unsorted/tTransporterHoldItem.h"

#include "unsorted/tTransporterSystem.h"
#include "unsorted/tNetMsg_kTransportMen.h"
#include "unsorted/tEngineeringOfficerSystem.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tShieldSystem.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/c_008cc580.h"

extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;
extern c_008cc580 *g_008cc580;
extern long g_00918734;
extern float g_00795bf0;
// HYPOTHESIS: data the scrolling text takes by address as its third argument; its type is not
// known, and tScrollText_Base declares that argument as a long.
extern const char g_0079e440[];

// HYPOTHESIS: carries out the order the panel gave the transporters (field_b0): 2 beams men over,
// 3 is a hit and run raid, 5 beams a unit from the target and 6 beams one to it. An order that
// cannot be carried out warns the player; order 6 with unit 3 skips the checks.
// FUNCTION: STARFLEETOP 0x00456276
void tTransporterSystem::fn_00456276()
{
	tNetMsg_kTransportMen msg;
	tEntityShip *ship = (tEntityShip *)vfunction33();
	if ( ( ship && !g_00967af4->vfunction4() ) || ( field_b0 == 6 && field_c0 == 3 ) )
	{
		if ( ship && ship->vfunction32() == true && !( field_b0 == 6 && field_c0 == 3 ) )
		{
			int id = field_2c->vfunction108()->field_1c;
			if ( ( (tObject_00525081 *)&g_008e1060 )->fn_00525081() == id )
				g_0096908c->vfunction5( "TransWarn", 1, (long)g_0079e440, g_00795bf0 );
			return;
		}
		fn_owner_slot79_result *helm = (fn_owner_slot79_result *)( (tShipSystems *)ship->field_ad4 )->vfunction80();
		if ( helm && helm->fn_0043c019() && !( field_b0 == 6 && field_c0 == 3 ) )
		{
			int id = field_2c->vfunction108()->field_1c;
			if ( ( (tObject_00525081 *)&g_008e1060 )->fn_00525081() == id )
				g_0096908c->vfunction5( "TransWarn", 2, (long)g_0079e440, g_00795bf0 );
			return;
		}

		int ownID = vfunction37();
		int targetID = vfunction38();
		tEntityShip *target;
		if ( field_80 >= 0 )
			target = (tEntityShip *)g_008e1060.fn_0042496f( field_80 );
		else
			target = (tEntityShip *)g_008e1060.fn_0042496f( targetID );
		tEntityShip *own = (tEntityShip *)g_008e1060.fn_0042496f( ownID );
		static tObject_0040ce21 marker( "Here there be whales" );
		if ( target && own )
		{
			if ( target->field_934 == 7 )
			{
				int id = field_2c->vfunction108()->field_1c;
				if ( ( (tObject_00525081 *)&g_008e1060 )->fn_00525081() == id )
					g_0096908c->vfunction5( "TransWarn", 5, (long)g_0079e440, g_00795bf0 );
				return;
			}
			if ( !dc_HasReadyTransporter() && !( field_b0 == 6 && field_c0 == 3 ) )
			{
				g_0084b47c->vfunction7( 0x73, -1 );
				field_80 = -1;
				int id = field_2c->vfunction108()->field_1c;
				if ( ( (tObject_00525081 *)&g_008e1060 )->fn_00525081() == id )
					g_0096908c->vfunction5( "TransWarn", 3, (long)g_0079e440, g_00795bf0 );
				return;
			}
			int ready = dc_CountReadyTransporters();
			if ( ready < 1 && !( field_b0 == 6 && field_c0 == 3 ) )
			{
				g_0084b47c->vfunction7( 0x73, -1 );
				field_80 = -1;
				int id = field_2c->vfunction108()->field_1c;
				if ( ( (tObject_00525081 *)&g_008e1060 )->fn_00525081() == id )
					g_0096908c->vfunction5( "TransWarn", 4, (long)g_0079e440, g_00795bf0 );
				return;
			}

			bool sent = false;
			switch ( field_b0 )
			{
			case 6:
				if ( field_c0 == 3 && g_008cc580->fn_vtbl_10( "Debug", "TransportCaptain", 0 ) )
					break;
				if ( ( targetID >= 0 || field_80 >= 0 ) && dc_HasHoldItem( field_c0 ) )
				{
					if ( !gObject_0092deb4->vfunction57() )
						sent = fn_00456aa5( targetID, target, own );
					else
						sent = fn_00456c50( targetID, target, own );
				}
				break;
			case 5:
				if ( field_c0 > 0x80 )
					field_c0 -= 0x80;
				if ( ( targetID >= 0 || field_80 >= 0 ) && !g_00918734 && g_008e1060.fn_004235fa( targetID ) )
				{
					tShieldSystem *shield = 0;
					int state = dc_CheckShieldsAndFindSecondShipShield( target, own, &shield );
					if ( state == -1 && own->fTeam == target->fTeam )
					{
						tShieldSystem *other = 0;
						state = dc_CheckShieldsAndFindSecondShipShield( own, target, &other );
						if ( other )
						{
							other->vfunction105();
							state = dc_CheckShieldsAndFindSecondShipShield( target, own, &shield );
						}
					}
					if ( ( state == 0 || state == 1 ) && dc_AreUncloakedAndInTransportRange( target, own ) )
					{
						if ( state == 1 )
							shield->vfunction105();
						if ( field_c0 == 2 )
						{
							tEngineeringOfficerSystem *from = (tEngineeringOfficerSystem *)( (tShipSystems *)target->field_ad4 )->vfunction77();
							tEngineeringOfficerSystem *to = (tEngineeringOfficerSystem *)( (tShipSystems *)field_2c )->vfunction77();
							if ( to && from && from->fn_004182a8() )
							{
								msg.field_4 = 3;
								msg.field_8 = targetID;
								msg.field_c = ownID;
								msg.field_10 = field_c0;
								gNetControl.mQueueMsg( &msg, 0x24, ownID, 250.0 );
								fn_0045621a( 1 );
								tMinMaxFloat *shown = &to->field_b4;
								shown->vfunction3( (float)++to->field_b0 );
								sent = true;
							}
						}
						else
						{
							tTransporterSystem *system = (tTransporterSystem *)( (tShipSystems *)target->field_ad4 )->vfunction88();
							if ( system && system->dc_RemoveHoldItems( field_c0, 1 ) )
							{
								dc_AddHoldItems( field_c0, 1 );
								sent = true;
							}
						}
					}
				}
				break;
			case 3:
				if ( ( targetID >= 0 || field_80 >= 0 ) && target->field_86c != 0x11 )
				{
					tID otherID = target->fID;
					tID shipID = ship->fID;
					int relation = gObject_0090be60->fn_004275ae( shipID, otherID );
					if ( relation == 2 || relation == 3 || relation == 1 )
						return;
					tShieldSystem *shield = 0;
					int state = dc_CheckShieldsAndFindSecondShipShield( target, own, &shield );
					if ( ( state == 0 || state == 1 ) && dc_AreUncloakedAndInTransportRange( target, own ) )
					{
						if ( state == 1 )
							shield->vfunction105();
						msg.field_4 = field_b4 ? 1 : 2;
						msg.field_8 = field_80 >= 0 ? field_80 : targetID;
						msg.field_10 = field_b8;
						msg.field_c = ownID;
						gNetControl.mQueueMsg( &msg, 0x24, ownID, 250.0 );
						fn_0045621a( 1 );
						sent = true;
					}
				}
				break;
			case 2:
				if ( ( targetID >= 0 || field_80 >= 0 ) && target->field_86c != 0x11 )
				{
					tShieldSystem *shield = 0;
					int state = dc_CheckShieldsAndFindSecondShipShield( target, own, &shield );
					if ( state != 0 && state != 1 )
					{
						// HYPOTHESIS: the two calls are the same; the original tests the state and
						// does not use the result.
						if ( state < 0 )
							g_0084b47c->vfunction7( 0x73, -1 );
						else
							g_0084b47c->vfunction7( 0x73, -1 );
					}
					else if ( dc_AreUncloakedAndInTransportRange( target, own ) )
					{
						if ( state == 1 )
							shield->vfunction105();
						msg.field_4 = 0;
						msg.field_8 = field_80 >= 0 ? field_80 : targetID;
						if ( ready < field_bc.m00 - g_0083bb28 )
							field_bc = ready;
						msg.field_10 = field_bc.m00 - g_0083bb28;
						msg.field_c = ownID;
						gNetControl.mQueueMsg( &msg, 0x24, ownID, 500.0 );
						fn_0045621a( field_bc.m00 - g_0083bb28 );
						sent = true;
					}
					else
						g_0084b47c->vfunction7( 0x73, -1 );
				}
				break;
			}

			field_80 = -1;
			if ( sent )
			{
				int order = field_b0;
				tEntityShip *sender = (tEntityShip *)vfunction33();
				if ( sender && sender->vfunction59() >= 0 )
				{
					sender->vfunction61();
					int id = sender->fID;
					if ( ( (tObject_00525081 *)&g_008e1060 )->fn_00525081() == id )
						g_0096908c->vfunction5( "WeaselWarning", 4, (long)g_0079e440, g_00795bf0 );
				}
				if ( order == 6 )
					own->fn_004102d9( 0x10000, field_c0, target->fID, own->fID, 0 );
				else if ( order == 5 )
				{
					own->fn_004102d9( 0x10000, field_c0, own->fID, target->fID, 0 );
					return;	// MATCH-ONLY: makes the compiler keep the first call's code for both
				}
			}
		}
		else
			field_80 = -1;
	}
	else
	{
		int id = field_2c->vfunction108()->field_1c;
		if ( ( (tObject_00525081 *)&g_008e1060 )->fn_00525081() == id )
			g_0096908c->vfunction5( "TransWarn", 0, (long)g_0079e440, g_00795bf0 );
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00456a72 _$E16

// FUNCTION: STARFLEETOP 0x00456a73
int tTransporterSystem::dc_HasHoldItem(int aID)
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
		int state = dc_CheckShieldsAndFindSecondShipShield( source, target, &shield );
		if ( state == -1 && target->fTeam == source->fTeam )
		{
			tShieldSystem *other = 0;
			state = dc_CheckShieldsAndFindSecondShipShield( target, source, &other );
			if ( other )
			{
				other->vfunction105();
				state = dc_CheckShieldsAndFindSecondShipShield( source, target, &shield );
			}
		}
		if ( ( state == 0 || state == 1 ) && dc_AreUncloakedAndInTransportRange( source, target ) )
		{
			if ( state == 1 )
				shield->vfunction105();
			msg.field_8 = field_80 >= 0 ? field_80 : id;
			int destination = vfunction37();
			msg.field_c = destination;
			msg.field_10 = field_c0;
			if ( field_c0 == 2 )
			{
				tEngineeringOfficerSystem *to = (tEngineeringOfficerSystem *)( (tShipSystems *)source->field_ad4 )->vfunction77();
				tEngineeringOfficerSystem *from = (tEngineeringOfficerSystem *)( (tShipSystems *)field_2c )->vfunction77();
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
				if ( system && dc_RemoveHoldItems( field_c0, 1 ) )
				{
					system->dc_AddHoldItems( field_c0, 1 );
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
		int state = dc_CheckShieldsAndFindSecondShipShield( source, target, &shield );
		if ( ( state == 0 || state == 1 ) && dc_AreUncloakedAndInTransportRange( source, target ) )
		{
			dc_RemoveHoldItems( field_c0, 1 );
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
void tTransporterSystem::dc_AddHoldItems(int aID, int aCount)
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
