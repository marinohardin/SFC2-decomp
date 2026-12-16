#include "unsorted/tShuttleConversionBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tDroneRack.h"

extern long g_0083bb28;

// HYPOTHESIS: true when the ship's drone racks together hold at least six drones, or three
// once a rack whose field_470 is 1 is counted.
// FUNCTION: STARFLEETOP 0x004aa497
bool tShuttleConvertToScatterPack::vfunction3()
{
	if( !tShuttleConversionBase::vfunction3() )
		return false;
	tObject_0042496f *ship = (tObject_0042496f *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f( field_0c );
	if( !ship )
		return false;
	short i;
	int need;
	short total = 0;
	tBaseWeapon **weapons = (tBaseWeapon **)ship->field_0xad4->vfunction58();
	for( i = 0; i < 25; i++ )
	{
		tDroneRack *rack = dynamic_cast<tDroneRack *>( weapons[i] );
		if( rack )
		{
			if( rack->field_470 == 1 )
				need = 3;
			else
				need = 6;
			total += rack->field_480 - g_0083bb28;
			if( total >= need )
				return true;
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x004aa6a1
// FUNCTION: STARFLEETOP 0x004aa6bd
tShuttleConvertToScatterPack::~tShuttleConvertToScatterPack()
{
}
