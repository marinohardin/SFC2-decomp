// Unit:      unsorted/nSwitch__tAssignSwitchID.cpp
// Functions: 0x007141c0 to 0x007141c0, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0041a2f0_ostream.h"
#include <ostream>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Switch/ObjectDirectory.h"
#include "Switch/Switch.h"
#include "Switch/SwitchDirectory.h"
#include "unsorted/nSwitch__tAssignSwitchID.h"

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
#line 27 "nSwitch__tAssignSwitchID.cpp"
}

// HYPOTHESIS: the pointer is cleared in each arm, as in unsorted/nSwitch__tCentralObjectDirectory_007232F0.cpp: with one store
// after them the handler does not keep its zero in a register, as the original does.
inline nDataStore::tBuffer* nDataStore::tInput::Close( bool cleanUpBuffer )
{
	tBuffer* buffer = NULL;
	if( fBuffer != NULL )
	{
		if( cleanUpBuffer )
		{
			delete const_cast<tBuffer*>( fBuffer );
			fBuffer = NULL;
		}
		else
		{
			buffer = const_cast<tBuffer*>( fBuffer );
			fBuffer = NULL;
		}
	}
	return buffer;
}

// MATCH-ONLY: the library's flush, which the stream's specialization only declares; std::endl
// expands it here.
inline std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::flush()
{
	ios_base::iostate state = ios_base::goodbit;
	if( !fail() && rdbuf()->pubsync() == -1 )
		state |= ios_base::badbit;
	setstate( state );
	return *this;
}

// HYPOTHESIS: the handler for message type 0: the central switch gives this switch its ID. The
// message is the data store buffer the reader takes.
// FUNCTION: STARFLEETOP 0x007141c0
void nSwitch::tSwitch::fn_007141c0( void* message )
{
	tAssignSwitchID assign;
	nDataStore::tInput input( (const nDataStore::tBuffer*)message );
	input >> assign;

	f_b8.Get()->fn_0071f630( assign.field_0c );
	( (tObjectDirectory*)f_b4.Get() )->fn_slot11( assign.field_0c );
	f_bc = true;

	nLog::info << "Connected to central switch" << std::endl
		<< "Assigned switch id: " << assign.field_0c << nLog::report;
}
