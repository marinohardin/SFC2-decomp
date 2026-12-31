// Unit:      unsorted/nSwitch__tGetConnectionIP.cpp
// Functions: 0x00726760 to 0x00726a50, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define DATASTORE_INLINE_NUMBER_WRITE	// MATCH-ONLY: StreamOut inlines the int32 writes
#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the base copy constructor in the throw tables is 0x004283d4
#define EXCEPTION_OUT_OF_LINE_BOUNDS_DTOR	// MATCH-ONLY: the destructor in the throw tables is 0x005b3315
#define DATASTORE_BUFFER_FILE "..\\Common\\DataStore\\DataStoreBuffer.cpp"	// MATCH-ONLY: StreamIn's inlined reads throw with the original's file and line
#include "unsorted/fn_00428430_vector.h"	// MATCH-ONLY: StreamOut calls the game's range insert (0x00428430)
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nSwitch__tGetConnectionIP.h"
#include "unsorted/fn_00726840_vector.h"	// MATCH-ONLY: StreamOut expands the range insert for its last number

// FUNCTION: STARFLEETOP 0x00726760
nSwitch::tGetConnectionIP::tGetConnectionIP( const tAddress& address, int32 param_2, int32 param_3 ) :
	field_0c( address ),
	field_54( param_2 ),
	field_58( param_3 )
{
}

// The deleting destructor of the request; the compiler generates it.
// HYPOTHESIS: every byte agrees; the difference is the name of the destructor it calls (0x00714750),
// which the symbol table gives to a preference pair's and fn_00714380.cpp claims as the request's.
// FUNCTION: STARFLEETOP 0x007267d0 ??_GtGetConnectionIP@nSwitch@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x007267f0
nSwitch::tGetConnectionIP::tGetConnectionIP()
{
}

// FUNCTION: STARFLEETOP 0x00726840
void nSwitch::tGetConnectionIP::StreamOut( nDataStore::tOutput& output ) const
{
	( (fn_00726840_output&)( output << field_0c << field_54 ) ).fn_write( field_58 );
}

// MATCH-ONLY: the SDK's inline read; DataStoreInput.h only declares it.
inline nDataStore::tInput& nDataStore::tInput::operator>>( int32s& value )
{
	Read( (byte*)&value, sizeof( value ) );

	return *this;
}

// FUNCTION: STARFLEETOP 0x00726a50
void nSwitch::tGetConnectionIP::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_54 >> field_58;
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x00726b90
void fn_00726b90()
{
	atexit( fn_004bd431 );
}
