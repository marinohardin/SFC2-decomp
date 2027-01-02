// Unit:      unsorted/tNotifierAgent_005CC050.cpp
// Functions: 0x005cc050 to 0x005cc7bd, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/BaseTypes.h"
#include <exception>

// MATCH-ONLY: every function here reads id.GetObjectID(). The linker shares that body with
// tBaseException::GetFile (0x006fd600, both return the field at +0x0c), and the symbol table
// has only the second name, so the calls are written with it. GetFile is declared throw() and
// GetObjectID is not: with the throw() VC6 drops the unwind state that 0x005cc16d and the others
// set for the name already copied to the stack. The class is therefore read here without its
// throw() specifications, which are no part of a decorated name.
#define throw()
#include "Common/Exceptions/BaseException.h"
#undef throw

#include "unsorted/tNotifierAgent.h"
#include "unsorted/tNotify.h"
#include "unsorted/nStoredProcedureArguments__tNotifyEvent.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForNotify.h"
#include "Switch/Switch.h"

using nException::tBaseException;
using nStoredProcedureArguments::tNotifyEvent;

// FUNCTION: STARFLEETOP 0x005cc050
void tNotifierAgent::fn_005cc050( const nDatabase::tID& id )
{
	tNotifyEvent event( 3, 0, (int32)( (tBaseException&)id ).tBaseException::GetFile() );
	fn_005cc7a9( event );
}

// FUNCTION: STARFLEETOP 0x005cc09f
void tNotifierAgent::fn_005cc09f( const nSwitch::tUniqueName& name, int32 param_2 )
{
	tNotify notify( 0, 0, -1, name, param_2 );
	fn_005cc7bd( notify );
}

// FUNCTION: STARFLEETOP 0x005cc106
void tNotifierAgent::fn_005cc106( const nSwitch::tUniqueName& name, int32 param_2 )
{
	tNotify notify( 0, 1, -1, name, param_2 );
	fn_005cc7bd( notify );
}

// FUNCTION: STARFLEETOP 0x005cc16d
void tNotifierAgent::fn_005cc16d( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id )
{
	tNotify notify( 0, 4, (int32)( (tBaseException&)id ).tBaseException::GetFile(), name, param_2 );
	fn_005cc7bd( notify );
}

// FUNCTION: STARFLEETOP 0x005cc1e2
void tNotifierAgent::fn_005cc1e2( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id )
{
	tNotify notify( 0, 5, (int32)( (tBaseException&)id ).tBaseException::GetFile(), name, param_2 );
	fn_005cc7bd( notify );
}

// FUNCTION: STARFLEETOP 0x005cc257
void tNotifierAgent::fn_005cc257( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id )
{
	tNotify notify( 0, 6, (int32)( (tBaseException&)id ).tBaseException::GetFile(), name, param_2 );
	fn_005cc7bd( notify );
}

// FUNCTION: STARFLEETOP 0x005cc2cc
void tNotifierAgent::fn_005cc2cc( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id )
{
	tNotify notify( 0, 7, (int32)( (tBaseException&)id ).tBaseException::GetFile(), name, param_2 );
	fn_005cc7bd( notify );
}

// FUNCTION: STARFLEETOP 0x005cc341
void tNotifierAgent::fn_005cc341( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id )
{
	tNotify notify( 0, 8, (int32)( (tBaseException&)id ).tBaseException::GetFile(), name, param_2 );
	fn_005cc7bd( notify );
}

// FUNCTION: STARFLEETOP 0x005cc3b6
void tNotifierAgent::fn_005cc3b6( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id )
{
	tNotify notify( 0, 2, (int32)( (tBaseException&)id ).tBaseException::GetFile(), name, param_2 );
	fn_005cc7bd( notify );
}

// FUNCTION: STARFLEETOP 0x005cc42b
void tNotifierAgent::fn_005cc42b( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id )
{
	tNotify notify( 0, 3, (int32)( (tBaseException&)id ).tBaseException::GetFile(), name, param_2 );
	fn_005cc7bd( notify );
}

// FUNCTION: STARFLEETOP 0x005cc4a0
void tNotifierAgent::fn_005cc4a0( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id )
{
	tNotify notify( 0, 11, (int32)( (tBaseException&)id ).tBaseException::GetFile(), name, param_2 );
	fn_005cc7bd( notify );
}

// FUNCTION: STARFLEETOP 0x005cc515
void tNotifierAgent::fn_005cc515( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id )
{
	tNotify notify( 0, 12, (int32)( (tBaseException&)id ).tBaseException::GetFile(), name, param_2 );
	fn_005cc7bd( notify );
}

// FUNCTION: STARFLEETOP 0x005cc58a
void tNotifierAgent::fn_005cc58a( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id )
{
	tNotify notify( 0, 13, (int32)( (tBaseException&)id ).tBaseException::GetFile(), name, param_2 );
	fn_005cc7bd( notify );
}

// FUNCTION: STARFLEETOP 0x005cc5ff
void tNotifierAgent::fn_005cc5ff( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id )
{
	tNotify notify( 0, 14, (int32)( (tBaseException&)id ).tBaseException::GetFile(), name, param_2 );
	fn_005cc7bd( notify );
}

// FUNCTION: STARFLEETOP 0x005cc674
void tNotifierAgent::fn_005cc674( const nSwitch::tUniqueName& name, int32 param_2 )
{
	tNotify notify( 0, 15, -1, name, param_2 );
	fn_005cc7bd( notify );
}

// FUNCTION: STARFLEETOP 0x005cc6db
void tNotifierAgent::fn_005cc6db( const nSwitch::tUniqueName& name, int32 param_2 )
{
	tNotify notify( 2, 0, -1, name, param_2 );
	fn_005cc7bd( notify );
}

// FUNCTION: STARFLEETOP 0x005cc742
void tNotifierAgent::fn_005cc742( const nSwitch::tUniqueName& name, int32 param_2 )
{
	tNotify notify( 3, 0, -1, name, param_2 );
	fn_005cc7bd( notify );
}

// FUNCTION: STARFLEETOP 0x005cc7a9
void tNotifierAgent::fn_005cc7a9( const nStoredProcedureArguments::tNotifyEvent& event )
{
	field_08->fn_00714020( field_04.Get(), 3, &event );
}

// FUNCTION: STARFLEETOP 0x005cc7bd
void tNotifierAgent::fn_005cc7bd( const tNotify& notify )
{
	nStoredProcedureArguments::tRegisterForNotify request( notify );
	field_08->fn_00714020( field_04.Get(), 2, &request );
}
