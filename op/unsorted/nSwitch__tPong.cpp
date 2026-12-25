// Unit:      unsorted/nSwitch__tPong.cpp
// Functions: 0x00714aa0 to 0x00714ac0, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Switch/Switch.h"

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
#line 22 "nSwitch__tPong.cpp"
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

namespace nSwitch
{

	// Name and base from the exe's RTTI, vftable 0x007bb678. No destructor is declared: the handler
	// below stores no vftable before it calls the base's.
	// HYPOTHESIS: 0x00714a90 is the thunk the deleting destructor calls to destroy the object.
	class tPong : public nDataStore::tStreamable
	{
	public:
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );
		void fn_00714a90();
		void* scalar_deleting_destructor(unsigned char flags);
	};

// FUNCTION: STARFLEETOP 0x00714aa0
void* tPong::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	fn_00714a90();
	if (flags & 1)
		::operator delete(this);
	return this;
}

}

// HYPOTHESIS: the handler for message type 5: reads the pong and does nothing with it. The message
// is the data store buffer the reader takes.
// FUNCTION: STARFLEETOP 0x00714ac0
void nSwitch::tSwitch::fn_00714ac0( void* message )
{
	tPong pong;
	nDataStore::tInput input( (const nDataStore::tBuffer*)message );
	input >> pong;
}
