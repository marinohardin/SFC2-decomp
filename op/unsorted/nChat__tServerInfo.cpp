#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the original calls the out-of-line operator<<( const std::string& ) (0x0042a116)
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)

//	unsorted/nChat__tServerInfo.cpp
//
//	nChat::tServerInfo's stream functions.

#include "unsorted/nChat__tServerInfo.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x005c89be ??1tServerInfo@nChat@@UAE@XZ

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005cb20d
void fn_005cb20d()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005cb219
nChat::tServerInfo::tServerInfo()
{
}

// FUNCTION: STARFLEETOP 0x005cb291 ??_GtServerInfo@nChat@@UAEPAXI@Z

// HYPOTHESIS: sets every member; the last string comes by value.
// FUNCTION: STARFLEETOP 0x005cb2ad
void nChat::tServerInfo::fn_005cb2ad( const std::string& param_1, int32 param_2, const std::string& param_3, const std::string& param_4, std::string param_5 )
{
	field_0c = param_1;
	field_1c = param_2;
	field_20 = param_3;
	field_30 = param_4;
	field_40 = param_5;
}

// FUNCTION: STARFLEETOP 0x005cb32d
void nChat::tServerInfo::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << (int32u)field_1c << field_20 << field_30 << field_40;
}

// FUNCTION: STARFLEETOP 0x005cb368
void nChat::tServerInfo::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_1c >> field_20 >> field_30 >> field_40;
}
