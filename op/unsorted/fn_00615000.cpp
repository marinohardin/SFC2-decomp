// Unit:      unsorted/fn_00615000.cpp
// Functions: 0x00615023 to 0x00615ff0, 30 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include "unsorted/fn_0060f950_Object.h"
#include "unsorted/fn_00616000_DirectPlayHolder.h"
#include "unsorted/fn_00616000_DirectPlayObject.h"
#include "unsorted/fn_00616000_Error.h"
#include "unsorted/fn_00614460_Error.h"
#include <dplay.h>

extern c_tNetControl_8D00 *g_00c3b628;

void fn_006123b0( const char* pText );

// HYPOTHESIS: the analysis ends this function at 0x00615123, after its catch block. The bytes up to
// there match this body; the return path after it, and so the result, is not compared.
// FUNCTION: STARFLEETOP 0x00615060
long fn_0060f950_Object::fn_00615060( const GUID* guid, char* password )
{
	long hr;
	DPSESSIONDESC2 desc;
	memset( &desc, 0, sizeof( desc ) );
	desc.dwSize = sizeof( desc );
	desc.guidInstance = *guid;
	desc.lpszPasswordA = password;
	try
	{
		hr = ( (fn_0060f950_Object *)g_00c3b628 )->fn_00614d70( &desc, 1 );
		if ( hr < 0 )
			throw fn_00614460_Error( hr, "mDPJoinSession failed", fn_00619a20_Context() );
	}
	catch ( fn_00614460_Error& e )
	{
		fn_006123b0( e.v1() );
	}
	return hr;
}

// HYPOTHESIS: adds a player to a group (slot 3 fits IDirectPlay4::AddPlayerToGroup). The bytes
// compared end before the catch block's return path, so the result after a catch is not compared.
// FUNCTION: STARFLEETOP 0x00615ff0
long fn_0060f950_Object::fn_00615ff0( int a, int b )
{
	long hr;
	try
	{
		fn_00616000_DirectPlayObject* pObject = ( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject;
		if ( pObject == 0 )
			throw fn_00616000_Error( "fDirectPlayObject", fn_00619a20_Context() );
		return pObject->v3( a, b );
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
	return hr;
}
