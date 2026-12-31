// Unit:      unsorted/fn_0056BFA8.cpp
// Functions: 0x0056bfa8 to 0x0056bfa8, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Settings.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabaseSingle.h"
#include "unsorted/tSFCFileDatabaseMgr.h"

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0056bf9c _$E27
fn_004bd431_Object g_0056bf9c_object;

// FUNCTION: STARFLEETOP 0x0056bfa8
nAsyncDatabaseProcedure::tAsyncDatabaseSingle::tAsyncDatabaseSingle() :
	fField08( "Auto Save" ),
	fField20( false )
{
	long english;
	fn_005d481f()->GetValue( "Language/Settings/English", &english );
	fField08 = english ? "Auto Save" : "Automatisch gespeichert";

	fDatabase = static_cast<fn_0056c414_Database*>( fn_00576475()->GetCurDB() );
	if( !fDatabase )
	{
		fn_0056c1af();
	}

	fn_005d481f()->GetValue( "Database/FileDB/AutoSaveFrequency", &fField18 );
	fn_005d481f()->GetValue( "Database/FileDB/AutoSaveOnExit", &fField1C );
}
