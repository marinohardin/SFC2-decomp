// Unit:      unsorted/tSFCFileDatabaseMgr__tSFCDatabaseInfo.cpp
// Functions: 0x005763b8 to 0x005763f9, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSFCFileDatabaseMgr.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"

// The constructor (op/UNITS.tsv puts it in unsorted/fn_0057627F.cpp); it also makes this unit
// emit the destructor.
// FUNCTION: STARFLEETOP 0x0057631b
tSFCFileDatabaseMgr::tSFCDatabaseInfo::tSFCDatabaseInfo() : field_002c(false)
{
}

// FUNCTION: STARFLEETOP 0x00576356 ??_GtSFCDatabaseInfo@tSFCFileDatabaseMgr@@UAEPAXI@Z

// The implicit destructor, emitted with the vtable that the constructor above refers to.
// FUNCTION: STARFLEETOP 0x005763b8 ??1tSFCDatabaseInfo@tSFCFileDatabaseMgr@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005763ed
void tSFCFileDatabaseMgr::tSFCDatabaseInfo::StreamOut( nDataStore::tOutput& output ) const
{
	tDatabaseInfo::StreamOut( output );
}

// FUNCTION: STARFLEETOP 0x005763f9
void tSFCFileDatabaseMgr::tSFCDatabaseInfo::StreamIn( nDataStore::tInput& input )
{
	iObjectVersion version = fObjectVersion;
	fObjectVersion = 1;

	switch( version )
	{
	case 0:
		input >> fField1c >> field_0030;
		field_002c = true;
		fField0c = field_0030.m_d4;
		break;
	case 1:
		tDatabaseInfo::StreamIn( input );
		break;
	default:
		throw "Unsupported version";
	}
}
