// Unit:      unsorted/fn_00714000.cpp
// Functions: 0x00714000 to 0x00714190, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define SWITCH_UNNAMED_MEMBERS 1
#include "unsorted/fn_00428430_vector.h"	// MATCH-ONLY: declares reserve only (0x0053bbc7)
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "Switch/Switch.h"
#include "Switch/SwitchDirectory.h"

// The SDK defines the buffer's constructor inline; the send below expands it.
inline nDataStore::tBuffer::tBuffer( iBufferSize initSize )
{
	fBuffer.reserve( initSize );
}

// MATCH-ONLY: the writer under a name of its own, with the SDK's inline constructor and destructor,
// which the original expands; under the writer's name the unit would emit a copy of ~tOutput
// (0x0053b307) unlike the original's. The check names the original's file and line.
class fn_00714020_output
{
public:
	fn_00714020_output( int32u initSize = 0 )
		: fOutputFlags( tFlags::Get() ), fCleanUpBuffer( true )
	{
		fBuffer = new nDataStore::tBuffer( initSize );
		if( !fBuffer )
		{
			nException::tValidationFailed failed( "fBuffer", "..\\Common\\DataStore\\DataStoreOutput.cpp", 33 );
			failed.ReportException();
		}
	}
	~fn_00714020_output()
	{
		Close( fCleanUpBuffer );
	}
	nDataStore::tBuffer* Close( bool cleanUpBuffer )
	{
		nDataStore::tBuffer* buffer = fBuffer;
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
	nDataStore::tOutput& Get()
	{
		return *(nDataStore::tOutput*)this;
	}
	const nDataStore::tBuffer* GetBuffer() const
	{
		return fBuffer;
	}

private:
	struct tFlags : public nDataStore::tOutput
	{
		static iOutputFlags Get() { return fDefaultOutputFlags; }
	};

	int32u					fOutputFlags;
	bool					fCleanUpBuffer;
	nDataStore::tBuffer*	fBuffer;
};

// FUNCTION: STARFLEETOP 0x00714000
void nSwitch::tSwitch::fn_00714000( tAddress* destination, int flags, const nDataStore::tStreamable* object )
{
	f_b8.Get()->fn_0071faa0( destination, flags, object );
}

// Writes the object into a buffer of its own and sends the buffer.
// MATCH-ONLY: the cast; the buffer is what 0x00714000 is given here, and its claimed symbol
// declares the parameter as a streamable object.
// FUNCTION: STARFLEETOP 0x00714020
void nSwitch::tSwitch::fn_00714020( tAddress* destination, int flags, const nDataStore::tStreamable* object )
{
	fn_00714020_output output;
	output.Get() << *object;
	fn_00714000( destination, flags, (const nDataStore::tStreamable*)output.GetBuffer() );
}

// FUNCTION: STARFLEETOP 0x00714130
std::list< tCallback< long >* >::iterator nSwitch::tSwitch::fn_00714130( tCallback< long >* callback )
{
	return f_b8.Get()->fn_0071fe60( callback );
}

// MATCH-ONLY: the cast; the value passed is the iterator 0x00714130 returned, which the header
// declares as a number.
// FUNCTION: STARFLEETOP 0x00714150
void nSwitch::tSwitch::fn_00714150( int param_1 )
{
	f_b8.Get()->fn_0071fed0( *(std::list< tCallback< long >* >::iterator*)&param_1 );
}

// The classes are in unsorted/fn_00714170_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_00714170_owner.h"

































// FUNCTION: STARFLEETOP 0x00714170
void fn_00714170_owner::fn_00714170()
{
	m_b4->vfunction19();
}

// The classes are in unsorted/fn_00714180_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_00714180_owner.h"


































// FUNCTION: STARFLEETOP 0x00714180
void fn_00714180_owner::fn_00714180()
{
	m_b4->vfunction20();
}

#include "unsorted/fn_005d8703_ptr.h"

// FUNCTION: STARFLEETOP 0x00714190
fn_005d8703_ptr nSwitch::tSwitch::fn_00714190( int32u switchID )
{
	return f_b8.Get()->fn_00720540( switchID );
}
