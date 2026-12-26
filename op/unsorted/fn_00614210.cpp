// Unit:      unsorted/fn_00614210.cpp
// Functions: 0x00614210 to 0x00614f10, 31 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_00614270_owner.h"










// FUNCTION: STARFLEETOP 0x00614210
fn_00614270_owner::fn_00614270_owner()
{
	field_00 = 0;
	field_1c = 0;
	field_20 = 0;
}

// FUNCTION: STARFLEETOP 0x00614270
fn_00614270_owner::~fn_00614270_owner()
{
}

#include "unsorted/fn_00614510_owner.h"
// The class is in the header above; empty lines keep the line numbers.
#include "unsorted/fn_00614330_Owner.h"

// HYPOTHESIS: the original stores field_0c after it pushes the call's argument; this stores it
// before. Everything else matches.
// FUNCTION: STARFLEETOP 0x00614300
fn_00614330_Owner::fn_00614330_Owner()
{
	((LARGE_INTEGER *)&field_10)->QuadPart = 0;
	if ( QueryPerformanceFrequency( (LARGE_INTEGER *)&field_10 ) )
		field_0c = true;
}

// FUNCTION: STARFLEETOP 0x00614330
long fn_00614330_Owner::fn_00614330()
{
	if ( field_0c )
	{
		LARGE_INTEGER* pCount = (LARGE_INTEGER *)pad18;
		QueryPerformanceCounter( pCount );
		return (long)( pCount->QuadPart * 1000 / ((LARGE_INTEGER *)&field_10)->QuadPart );
	}
	return timeGetTime();
}

extern long g_00c3b634;

// FUNCTION: STARFLEETOP 0x00614380
long fn_00614330_Owner::fn_00614380()
{
	g_00c3b634 = fn_00614330();
	return fn_00614330() - field_08;
}

// HYPOTHESIS: the message sent: the time, a zero and the caller's value.
struct fn_006143c0_Message
{
	long	field_0;
	long	field_4;
	int		field_8;
};

#include "unsorted/fn_00616000_DirectPlayHolder.h"

extern c_tNetControl_8D00 *g_00c3b628;

// FUNCTION: STARFLEETOP 0x006143c0
void fn_00614330_Owner::fn_006143c0( int a, int b, int c )
{
	fn_006143c0_Message message;
	message.field_0 = fn_00614330();
	message.field_8 = c;
	message.field_4 = 0;
	if ( a )
		( (fn_00616000_DirectPlayHolder *)g_00c3b628 )->fn_006161f0( b, a, &message, sizeof( message ), 0, 2 );
}

#include "unsorted/fn_00614460_Error.h"
#include "unsorted/fn_00616000_DirectPlayHolder.h"
#include "unsorted/fn_00616000_DirectPlayObject.h"

// HYPOTHESIS: gives the text of a DirectPlay result.
fn_0060f640_str fn_006173a0( long hr );
void fn_006123b0( const char* pText );

// HYPOTHESIS: the connection callback 0x00614520 hands to EnumConnections.
int __stdcall fn_00619dc0( const GUID* pId, void* pConnection, unsigned long size, const void* pName, unsigned long flags, void* pContext );

// The name is not used: the base always gets the same text.
// HYPOTHESIS: the analysis ends this function at 0x006144f1, after its catch block. The bytes up
// to there match this body; the return path after it is not compared.
// FUNCTION: STARFLEETOP 0x00614460
fn_00614460_Error::fn_00614460_Error( long hr, const char* pName, const fn_00619a20_Context& context )
	: fn_00619b50_Error( "Windows API Call Failed", fn_00619a20_Context() ), fResult( hr )
{
	if ( context.fD )
	{
		try
		{
			fn_006123b0( fn_006173a0( hr ).fn_0060f6d0() );
		}
		catch ( ... )
		{
		}
	}
}

// FUNCTION: STARFLEETOP 0x00614510
void fn_00614510_owner::fn_00614510(char a1)
{
	m_4 = a1;
}

// HYPOTHESIS: the analysis ends this function at 0x0061460b, after its catch blocks. The bytes up
// to there match this body; the return path after it, and so the result, is not compared.
// FUNCTION: STARFLEETOP 0x00614520
long fn_00616000_DirectPlayHolder::fn_00614520( const GUID* pApplication, std::map< long, long >** ppProviders )
{
	long hr;
	if ( fDirectPlayObject == 0 )
		fn_006169e0();
	std::map< long, long >* pProviders = &fProviders;
	fn_00616fd0( pProviders );
	try
	{
		if ( pProviders == 0 )
			throw fn_00616000_Error( "&fConnectionDescriptions", fn_00619a20_Context() );
		hr = fDirectPlayObject->EnumConnections( pApplication, fn_00619dc0, pProviders, 1 );
		if ( hr < 0 )
			throw fn_00614460_Error( hr, "EnumConnections failed", fn_00619a20_Context() );
		fn_00616700();
		*ppProviders = pProviders;
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
	catch ( fn_00614460_Error& e )
	{
		fn_006123b0( e.v1() );
	}
	return hr;
}

// FUNCTION: STARFLEETOP 0x00614990
void fn_00616000_DirectPlayHolder::fn_00614990()
{
	if ( field_40 )
		fn_00616aa0();
	field_40 = 0;
}
