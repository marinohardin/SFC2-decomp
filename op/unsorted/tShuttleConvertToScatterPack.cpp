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

// HYPOTHESIS: takes the drones one at a time from the fullest rack until six (or three, as
// in vfunction3) are taken, then completes the conversion.
// HYPOTHESIS: not exact: the original works out `need` before it stores the count. An if/else, or
// tObfuscatedNumber's operator= for the store, gives that order but moves the registers. Reading
// the count a second time, in an inline member that takes one off, gives the original's registers
// for `need`, `taken` and `this`, but VC6 then loads the count twice, where the original keeps it.
// FUNCTION: STARFLEETOP 0x004aa524
bool tShuttleConvertToScatterPack::vfunction4()
{
	if( vfunction3() )
	{
		tObject_0042496f *ship = (tObject_0042496f *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f( field_0c );
		if( ship )
		{
			short taken = 0;
			tBaseWeapon **weapons = (tBaseWeapon **)ship->field_0xad4->vfunction58();
			for( ;; )
			{
				tDroneRack *best = 0;
				for( short i = 0; i < 25; i++ )
				{
					tDroneRack *rack = dynamic_cast<tDroneRack *>( weapons[i] );
					if( rack && ( !best || rack->field_480 - g_0083bb28 > best->field_480 - g_0083bb28 ) )
						best = rack;
				}
				if( !best )
					break;
				short drones = best->field_480 - g_0083bb28;
				if( !drones )
					break;
				short need = best->field_470 == 1 ? 3 : 6;
				taken++;
				drones--;
				best->field_480 = drones + g_0083bb28;
				if( taken == need )
					return tShuttleConversionBase::vfunction4();
			}
		}
	}
	return false;
}

// HYPOTHESIS: undoing the conversion puts the drones (three or six, as in vfunction3) back
// into the first drone rack.
// HYPOTHESIS: not exact: the original keeps `need` in ecx and the key in edx, here they are swapped.
// No change: the order or the types of the locals, break for return, the search or either count
// step as an inline. An int `need` passed to an inline add( short ) on the count does give ecx and
// edx, but VC6 then works out need - key + count, where the original takes the key from the count.
// FUNCTION: STARFLEETOP 0x004aa60f
void tShuttleConvertToScatterPack::vfunction5()
{
	if( !field_14 )
	{
		tShuttleConversionBase::vfunction5();
		tObject_0042496f *ship = (tObject_0042496f *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f( field_0c );
		if( ship )
		{
			tBaseWeapon **weapons = (tBaseWeapon **)ship->field_0xad4->vfunction58();
			for( short i = 0; i < 25; i++ )
			{
				tDroneRack *rack = dynamic_cast<tDroneRack *>( weapons[i] );
				if( rack )
				{
					short drones;
					short need;
					if( rack->field_470 == 1 )
						need = 3;
					else
						need = 6;
					drones = rack->field_480 - g_0083bb28;
					drones += need;
					(tObfuscatedNumber &)rack->field_480 = drones;
					return;
				}
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x004aa6a1
// FUNCTION: STARFLEETOP 0x004aa6bd
tShuttleConvertToScatterPack::~tShuttleConvertToScatterPack()
{
}
