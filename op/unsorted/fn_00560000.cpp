// Unit:      unsorted/fn_00560000.cpp
// Functions: 0x00560116 to 0x005602ac, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Callback.h"
#include "Common/DataStore/DataStoreInput.h"

namespace nDataStore
{

// The game's out-of-line copy of the SDK's inline Close.
// FUNCTION: STARFLEETOP 0x0056027f
inline tBuffer* tInput::Close( bool cleanUpBuffer )
{
	tBuffer* buffer = NULL;
	if( fBuffer != NULL )
	{
		if( cleanUpBuffer )
		{
			delete const_cast<tBuffer*>( fBuffer );
		}
		else
		{
			buffer = const_cast<tBuffer*>( fBuffer );
		}
		fBuffer = NULL;
	}
	return buffer;
}

}

// MATCH-ONLY: taking its address makes VC6 emit the inline Close above.
nDataStore::tBuffer* (nDataStore::tInput::*gEmitInputClose)( bool ) = &nDataStore::tInput::Close;

// The SDK's template body, which Common/Callback.h leaves to the units that instantiate it.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

// The deleting destructor of tCallback<const nDataStore::tBuffer*>.
// ~tCallback is expanded in it, so no source line leads to it.
// FUNCTION: STARFLEETOP 0x005602ac ??_G?$tCallback@PBVtBuffer@nDataStore@@@@UAEPAXI@Z

// MATCH-ONLY: serves the function above, which VC6 emits with the class's vftable.
template class tCallback< const nDataStore::tBuffer* >;
