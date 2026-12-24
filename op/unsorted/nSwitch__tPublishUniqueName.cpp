// Unit:      unsorted/nSwitch__tPublishUniqueName.cpp
// Functions: 0x007230b0 to 0x007232d0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/DataStore/Streamable.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tCentralObjectDirectory.h"

namespace nSwitch
{

	// Name from the exe's RTTI (.?AVtPublishUniqueName@nSwitch@@), vftable 0x007bb974. The base and
	// the members are the ones the destructor 0x00723270 destroys.
	class tPublishUniqueName : public nDataStore::tStreamable
	{
	public:
		tPublishUniqueName* scalar_deleting_destructor( unsigned char flags );
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: the handler 0x007230b0 reads both members; how the original reaches them is unknown.
		friend class tCentralObjectDirectory;

		tUniqueName field_0c;
		tAddress field_3c;
	};

};

// HYPOTHESIS: 0x00716040 writes an address to a stream, like an operator<<; not recovered.
std::ostream& __cdecl fn_00716040( std::ostream& stream, int32u* address );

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
#line 52 "nSwitch__tPublishUniqueName.cpp"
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
using namespace nSwitch;
// HYPOTHESIS: slot 26 returns a smart pointer by value, which is dropped here; ObjectDirectory.h
// declares such a result as the hidden argument, so the release is written out.
// FUNCTION: STARFLEETOP 0x007230b0
void tCentralObjectDirectory::fn_007230b0( const nDataStore::tBuffer* buffer )
{
	tPublishUniqueName message;
	nDataStore::tInput input( buffer );
	input >> message;

	int32u result;
	fn_slot26( &result, (int32u)&message.field_0c, (int32u)&message.field_3c );
	if( result != NULL )
	{
		( (tAddress*)result )->Release();
	}

	fn_00716040( nLog::info, (int32u*)&message.field_0c ) << " published under SwitchID: " << message.field_3c.fn_00717300() << " and ObjectID: " << message.field_3c.fn_00717440() << nLog::report;
}

namespace nSwitch
{

// The destructor is implicit: it stores no vtable pointer, so the class declares none.
// FUNCTION: STARFLEETOP 0x00723270 ??1tPublishUniqueName@nSwitch@@UAE@XZ

// FUNCTION: STARFLEETOP 0x007232d0
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tPublishUniqueName* tPublishUniqueName::scalar_deleting_destructor( unsigned char flags )
{
	this->tPublishUniqueName::~tPublishUniqueName();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

};
