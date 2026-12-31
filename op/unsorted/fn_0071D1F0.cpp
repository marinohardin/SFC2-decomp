#include "unsorted/fn_0041a2f0_ostream.h"	// MATCH-ONLY: the stream's members are called, never emitted here
#include "Switch/DataHandler.h"
#include "Common/Log/LogStream.h"
#include "unsorted/fn_0074d41f_Object.h"
// HYPOTHESIS: 0x00716040 writes an address to a stream, like an operator<<; not recovered.
std::ostream& __cdecl fn_00716040( std::ostream& stream, int32u* address );

// FUNCTION: STARFLEETOP 0x0071d220
void nSwitch::tDataHandler::fn_0071d220( tRefCount* packet )
{
	// HYPOTHESIS: the packet's fields are not recovered: a word at +0x50, a 0x14 byte
	// object at +0x54 and the flag at +0x68 that says whether the object is set.
	if( !f_38 )
	{
		void* second = NULL;
		if( *( (char*)packet + 0x6c ) != 0 )
		{
			second = (char*)packet + 0x54;
		}
		fn_slot5( *(int32u*)( (char*)packet + 0x50 ), (int32u)second );
	}
	else
	{
		fn_00716040( nLog::info, (int32u*)&f_7c ) << " skipped handling packet " << *(long*)( (char*)packet + 0x50 ) << " while waiting to be deleted" << nLog::report;
	}
	packet->Release();
	fn_slot2();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fda9; its name is not known.
// FUNCTION: STARFLEETOP 0x0071d2d0
fn_0074d41f_Object g_00c7fda9;

#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0071d2f0 is not defined in a unit yet.
void fn_0071d2f0();

// FUNCTION: STARFLEETOP 0x0071d2e0
void fn_0071d2e0()
{
	atexit(fn_0071d2f0);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fda8; its name is not known.
// FUNCTION: STARFLEETOP 0x0071d330
// FUNCTION: STARFLEETOP 0x0071d320
// FUNCTION: STARFLEETOP 0x0071d310
fn_0074d8ad_Object g_00c7fda8;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0071d3c0
void fn_0071d3c0()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0071d3d0
void fn_0071d3d0()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0071d3e0
void fn_0071d3e0()
{
	atexit(fn_004bd431);
}

// MATCH-ONLY: the explicit instantiation makes this unit emit the deleting destructor, which has
// no source line of its own.
template class tInterlockedScalar< long >;
