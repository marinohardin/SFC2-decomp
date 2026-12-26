// Unit:      unsorted/fn_0061A000.cpp
// Functions: 0x0061a550 to 0x0061a6f0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <malloc.h>

#include "unsorted/fn_00616000_DirectPlayHolder.h"
#include "unsorted/fn_00616000_DirectPlayObject.h"
#include "unsorted/fn_00619b50_Error.h"

void fn_006123b0( const char* pText );

// The thread that waits for DirectPlay's messages, until the second event ends it.
// HYPOTHESIS: agrees with the original up to 0x0061a5e2; the code after the catch handler, which
// the function list has as 0x0061a5e2, 0x0061a5e8 and 0x0061a5f2, is not compared.
// FUNCTION: STARFLEETOP 0x0061a550
unsigned long __stdcall fn_0061a550( void* pArg )
{
	fn_00616000_DirectPlayHolder* pHolder = (fn_00616000_DirectPlayHolder*)pArg;
	HANDLE events[2];
	events[0] = pHolder->f15c;
	events[1] = pHolder->f160;
	try
	{
		while ( WaitForMultipleObjects( 2, events, FALSE, INFINITE ) == WAIT_OBJECT_0 )
			pHolder->fn_0061a610();
		if ( GetLastError() != 0 )
			throw fn_00619b50_Error( "Fail to wait receive thread", fn_00619a20_Context() );
	}
	// HYPOTHESIS: the caught type; the frame has room for a reference that the handler never reads.
	catch ( fn_00619b50_Error& e )
	{
		ExitThread( 0 );
		return 0;
	}
	ExitThread( 0 );
	return 0;
}

// Receives every waiting message, in a buffer that grows to the largest.
// FUNCTION: STARFLEETOP 0x0061a610
void fn_00616000_DirectPlayHolder::fn_0061a610()
{
	unsigned long size = fA8;
	long from;
	long to;
	for ( ;; )
	{
		long hr = fDirectPlayObject->Receive( &from, &to, 1, fAC, &size );
		if ( hr == 0x8877001e )
		{
			if ( fAC == 0 )
			{
				fAC = malloc( size );
				if ( fAC == 0 )
					break;
			}
			else
			{
				operator delete( fAC );
				fAC = malloc( size );
				if ( fAC == 0 )
					break;
			}
			fA8 = size;
		}
		else if ( hr == 0 )
		{
			void* pData = fAC;
			if ( from == 0 )
				fn_0061a6f0( pData );
			else
				fn_0061b050( pData, from, to, size );
		}
		else
			return;
	}
	fn_006123b0( "mReceiveMessages():Couldn't allocate memory.\n" );
}
