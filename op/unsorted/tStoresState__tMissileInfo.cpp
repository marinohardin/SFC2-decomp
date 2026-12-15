//	tStoresState__tMissileInfo.cpp: tStoresState::tMissileInfo (RTTI).
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tStoresState.h"

// FUNCTION: STARFLEETOP 0x004514fd
tStoresState::tMissileInfo::tMissileInfo()
	: m0c( false ), m0d( false ), m0e( 0 ), m0f( 0 ), m10( 0 ), m12( 0 ), m14( 0 ), m16( 0 ), m18( 0 )
{
	for( long i = 0; i < 25; i++ )
	{
		m1a[i] = 0;
		m4c[i] = 0;
		m7e[i] = 0;
		mb0[i] = 0;
	}
}
