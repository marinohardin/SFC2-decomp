// Unit:      unsorted/fn_00714380.cpp
// Functions: 0x00714380 to 0x00714a90, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Switch/ObjectDirectory.h"
#include "Switch/Switch.h"
#include "unsorted/nSwitch__tAssignCentralDirectoryID.h"
#include "unsorted/sfcstreams.h"

// The SDK defines the reader's constructor and Close inline; the handler below expands both.
// The check names the original's file and line; the numbering is restored after it.
inline nDataStore::tInput::tInput( const tBuffer* buffer ) :
	fInputFlags( fDefaultInputFlags ),
	fCleanUpBuffer( false ),
	fGetPos( 0 ),
	fBuffer( buffer )
{
#line 43 "..\\Common\\DataStore\\DataStoreInput.cpp"
	validate( fBuffer );
#line 25 "fn_00714380.cpp"
}

inline nDataStore::tBuffer* nDataStore::tInput::Close( bool cleanUpBuffer )
{
	tBuffer* buffer = const_cast<tBuffer*>( fBuffer );
	if( fBuffer != NULL )
	{
		if( cleanUpBuffer )
		{
			delete buffer;
			buffer = NULL;
		}
		fBuffer = NULL;
	}
	return buffer;
}

// The SDK defines this constructor inline; SmartPtr.h only declares it.
template <class tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( tnPtr* pObject ) :
	tConstSmartPtr<tnPtr>( pObject )
{
}

// HYPOTHESIS: the handler for message type 1: gives the object directory the central directory's
// address. The message is the data store buffer the reader takes.
// MATCH-ONLY: the linker folded the smart pointer's getter with another of the same code; the cast
// reaches it under the name the symbol table has, tSFCStream::mGetVersionNumber (0x006d2800).
// FUNCTION: STARFLEETOP 0x00714380
void nSwitch::tSwitch::fn_00714380( void* message )
{
	tAssignCentralDirectoryID assign;
	nDataStore::tInput input( (const nDataStore::tBuffer*)message );
	input >> assign;

	( (tObjectDirectory*)( (tSFCStream&)f_b4 ).mGetVersionNumber() )->fn_slot12( new tAddress( assign.field_10 ) );
}
