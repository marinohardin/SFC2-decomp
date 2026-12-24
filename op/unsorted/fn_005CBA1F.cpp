// Unit:      unsorted/fn_005CBA1F.cpp
// Functions: 0x005cba1f to 0x005cbff6, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNotifierAgent.h"
#include "unsorted/nStoredProcedureArguments__tNotifyEvent.h"
#include "Common/Exceptions/BaseException.h"

using nException::tBaseException;
using nStoredProcedureArguments::tNotifyEvent;

// MATCH-ONLY: every function here reads id.GetObjectID(). The linker shares that body with
// tBaseException::GetFile (0x006fd600, both return the field at +0x0c), and the symbol table
// has only the second name, so the calls are written with it.

// FUNCTION: STARFLEETOP 0x005cba1f
void tNotifierAgent::fn_005cba1f( const nDatabase::tID& id )
{
	tNotifyEvent event( 1, 0, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}

// FUNCTION: STARFLEETOP 0x005cba6e
void tNotifierAgent::fn_005cba6e( const nDatabase::tID& id )
{
	tNotifyEvent event( 1, 1, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}

// FUNCTION: STARFLEETOP 0x005cbb0c
void tNotifierAgent::fn_005cbb0c( const nDatabase::tID& id )
{
	tNotifyEvent event( 0, 1, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}

// FUNCTION: STARFLEETOP 0x005cbb5b
void tNotifierAgent::fn_005cbb5b( const nDatabase::tID& id )
{
	tNotifyEvent event( 0, 4, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}

// FUNCTION: STARFLEETOP 0x005cbbaa
void tNotifierAgent::fn_005cbbaa( const nDatabase::tID& id )
{
	tNotifyEvent event( 0, 5, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}

// FUNCTION: STARFLEETOP 0x005cbbf9
void tNotifierAgent::fn_005cbbf9( const nDatabase::tID& id )
{
	tNotifyEvent event( 0, 6, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}

// FUNCTION: STARFLEETOP 0x005cbc48
void tNotifierAgent::fn_005cbc48( const nDatabase::tID& id )
{
	tNotifyEvent event( 0, 7, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}

// FUNCTION: STARFLEETOP 0x005cbc97
void tNotifierAgent::fn_005cbc97( const nDatabase::tID& id )
{
	tNotifyEvent event( 0, 8, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}

// FUNCTION: STARFLEETOP 0x005cbce6
void tNotifierAgent::fn_005cbce6( const nDatabase::tID& id )
{
	tNotifyEvent event( 0, 2, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}

// FUNCTION: STARFLEETOP 0x005cbd35
void tNotifierAgent::fn_005cbd35( const nDatabase::tID& id )
{
	tNotifyEvent event( 0, 3, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}

// FUNCTION: STARFLEETOP 0x005cbd84
void tNotifierAgent::fn_005cbd84( const nDatabase::tID& id )
{
	tNotifyEvent event( 0, 9, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}

// FUNCTION: STARFLEETOP 0x005cbe01
void tNotifierAgent::fn_005cbe01( const nDatabase::tID& id )
{
	tNotifyEvent event( 0, 10, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}

// FUNCTION: STARFLEETOP 0x005cbe74
void tNotifierAgent::fn_005cbe74( const nDatabase::tID& id )
{
	tNotifyEvent event( 0, 11, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}

// FUNCTION: STARFLEETOP 0x005cbec3
void tNotifierAgent::fn_005cbec3( const nDatabase::tID& id )
{
	tNotifyEvent event( 0, 12, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}

// FUNCTION: STARFLEETOP 0x005cbf12
void tNotifierAgent::fn_005cbf12( const nDatabase::tID& id )
{
	tNotifyEvent event( 0, 13, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}

// FUNCTION: STARFLEETOP 0x005cbf61
void tNotifierAgent::fn_005cbf61( const nDatabase::tID& id )
{
	tNotifyEvent event( 0, 14, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}
