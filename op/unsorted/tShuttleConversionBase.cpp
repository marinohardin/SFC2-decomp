#include "unsorted/tShuttleConversionBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShuttleBaySystem.h"

// HYPOTHESIS: the conversion time (the class header records 2.0); the constructor loads it from 0x007a11d8.
extern float g_007a11d8;

// FUNCTION: STARFLEETOP 0x004a9f83
tShuttleConversionBase::tShuttleConversionBase( tEntity *pEntity, long n )
{
	field_0c = pEntity->fID;
	field_08 = n;
	field_10 = g_007a11d8;
	field_14 = 0;
	field_16 = 0;
}

// FUNCTION: STARFLEETOP 0x004a9fb1
unsigned short tShuttleConversionBase::vfunction9()
{
	return field_16;
}

// FUNCTION: STARFLEETOP 0x004a9fb6
// FUNCTION: STARFLEETOP 0x004a9fd2
tShuttleConversionBase::~tShuttleConversionBase()
{
}

// FUNCTION: STARFLEETOP 0x004a9fd9
bool tShuttleConversionBase::vfunction3()
{
	// MATCH-ONLY: the two locals; passing the members directly pushes them from memory.
	long n = field_08;
	tID id = field_0c;
	return fn_004a9f1d( id, n ) > 0;
}

// FUNCTION: STARFLEETOP 0x004a9ff2
bool tShuttleConversionBase::vfunction4()
{
	return fn_004aa000( field_0c, field_08 );
}

// Lowers the bay's count of kind n by one, if it is above zero.
// FUNCTION: STARFLEETOP 0x004aa000
bool fn_004aa000( tID id, long n )
{
	if( fn_004a9f1d( id, n ) > 0 )
	{
		tObject_0042496f *ship = (tObject_0042496f *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f( id );
		if( ship )
		{
			tShuttleBaySystem *bay = (tShuttleBaySystem *)ship->field_0xad4->vfunction89();
			if( bay )
			{
				switch( n )
				{
				case 0:
					bay->vfunction123( bay->vfunction104() - 1 );
					break;
				case 1:
					bay->vfunction130( bay->vfunction109() - 1 );
					break;
				case 2:
					bay->vfunction129( bay->vfunction108() - 1 );
					break;
				case 3:
					bay->vfunction128( bay->vfunction107() - 1 );
					break;
				case 4:
					bay->vfunction126( bay->vfunction127() - 1 );
					break;
				default:
					return false;
				}
				return true;
			}
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x004aa0d1
void tShuttleConversionBase::vfunction5()
{
	if( !field_14 )
	{
		fn_004aa0ed( field_0c, field_08 );
		field_14 = 1;
	}
}

// Raises the bay's count of kind n by one, if 0x004aa1be allows it.
// FUNCTION: STARFLEETOP 0x004aa0ed
bool fn_004aa0ed( tID id, long n )
{
	if( fn_004aa1be( id, n ) )
	{
		tObject_0042496f *ship = (tObject_0042496f *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f( id );
		if( ship )
		{
			tShuttleBaySystem *bay = (tShuttleBaySystem *)ship->field_0xad4->vfunction89();
			if( bay )
			{
				switch( n )
				{
				case 0:
					bay->vfunction123( bay->vfunction104() + 1 );
					break;
				case 1:
					bay->vfunction130( bay->vfunction109() + 1 );
					break;
				case 2:
					bay->vfunction129( bay->vfunction108() + 1 );
					break;
				case 3:
					bay->vfunction128( bay->vfunction107() + 1 );
					break;
				case 4:
					bay->vfunction126( bay->vfunction127() + 1 );
					break;
				default:
					return false;
				}
				return true;
			}
		}
	}
	return false;
}

// HYPOTHESIS: kinds 1 to 4 need only a shuttle bay; kind 0 also a count (slot 103) below slot 105's.
// FUNCTION: STARFLEETOP 0x004aa1be
bool fn_004aa1be( tID id, long kind )
{
	tObject_0042496f *ship = (tObject_0042496f *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f( id );
	if( ship )
	{
		tShuttleBaySystem *bay = (tShuttleBaySystem *)ship->field_0xad4->vfunction89();
		if( bay )
		{
			switch( kind )
			{
			case 0:
				return bay->vfunction104() < bay->vfunction106();
			case 1:
				return true;
			case 2:
				return true;
			case 3:
				return true;
			case 4:
				return true;
			}
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x004aa225
unsigned short tShuttleConversionBase::vfunction6( float fElapsed )
{
	if( field_14 )
		return 0;
	if( field_10 <= 0.0 )
		return 100;
	field_10 -= fElapsed;
	if( field_10 <= 0.0 )
	{
		field_10 = 0.0f;
		// The kind here, where vfunction5 passes field_08.
		fn_004aa0ed( field_0c, field_04 );
		field_16 = 100;
		return 100;
	}
	field_16 = (unsigned short)( ( g_007a11d8 - field_10 ) * 100.0 / g_007a11d8 );
	if( field_16 > 98 )
		field_16 = 98;
	return field_16;
}
