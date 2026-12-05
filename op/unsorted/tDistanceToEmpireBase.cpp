// Unit:      unsorted/tDistanceToEmpireBase.cpp
#include "Common/DataStore/Streamable.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/Optex.h"

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

class tDistanceToEmpireBase : public nDataStore::tStreamable
{
public:
	tDistanceToEmpireBase();
	// HYPOTHESIS: the two arguments initialise m0c and m10; their types are those of the members.
	tDistanceToEmpireBase( long first, long second );
	tDistanceToEmpireBase( const tDistanceToEmpireBase& other );
	virtual ~tDistanceToEmpireBase();
	virtual void StreamIn( nDataStore::tInput& input );
	long fn_005b649e();
	void fn_005b64bb( float value );
	long fn_005b64dc();
	void fn_005b64f9( long value );
	// HYPOTHESIS: copies the other object's values into this one; the return type is not known.
	void fn_005b63e9( const tDistanceToEmpireBase& other );

protected:
	// HYPOTHESIS: a 32-bit value read under the optex; its type and name are not recovered.
	long m0c;
	// HYPOTHESIS: a 32-bit value read and written under the optex; its type and name are not recovered.
	long m10;
	// HYPOTHESIS: a float (the constructor stores 1.0 through the FPU), written under the optex;
	// its name is not recovered.
	float m14;
	tOptex m18;
};

// The copy constructor expands this destructor; the same definition is in Common/Thread/Thread.cpp.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The SDK's inline destructor; with its body in view the compiler sets no unwind state before
// calling it from ~tDistanceToEmpireBase, as the original does.
// HYPOTHESIS: the original took it from the SDK header; here it is repeated as
// unsorted/tMetaMapHex.cpp does.
inline tOptex::~tOptex()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}

		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}

		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

// FUNCTION: STARFLEETOP 0x005b627d
tDistanceToEmpireBase::tDistanceToEmpireBase() :
	m0c( -2 ),
	m10( -1 ),
	m14( 1.0f ),
	m18( fn_005d4c97()->DefaultThreadObjectUse() )
{
	m18.Enter();
	m18.Leave();
}

// FUNCTION: STARFLEETOP 0x005b630e
tDistanceToEmpireBase::tDistanceToEmpireBase( long first, long second ) :
	m0c( first ),
	m10( second )
{
	m18.Enter();
	m18.Leave();
}

// FUNCTION: STARFLEETOP 0x005b6376
tDistanceToEmpireBase::tDistanceToEmpireBase( const tDistanceToEmpireBase& other )
{
	tOptex::tGuard guard( &m18 );
	fn_005b63e9( other );
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005b62f2
// FUNCTION: STARFLEETOP 0x005b644e
tDistanceToEmpireBase::~tDistanceToEmpireBase()
{
	m18.Enter();
	m18.Leave();
}

// FUNCTION: STARFLEETOP 0x005b649e
long tDistanceToEmpireBase::fn_005b649e()
{
	m18.Enter();
	long value = m0c;
	m18.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005b64bb
void tDistanceToEmpireBase::fn_005b64bb( float value )
{
	m18.Enter();
	m14 = value;
	m18.Leave();
}

// FUNCTION: STARFLEETOP 0x005b64dc
long tDistanceToEmpireBase::fn_005b64dc()
{
	m18.Enter();
	long value = m10;
	m18.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005b64f9
void tDistanceToEmpireBase::fn_005b64f9( long value )
{
	m18.Enter();
	m10 = value;
	m18.Leave();
}

// FUNCTION: STARFLEETOP 0x005b6579
void tDistanceToEmpireBase::StreamIn( nDataStore::tInput& input )
{
	tOptex::tGuard guard( &m18 );
	input >> m0c >> m10 >> m14;
	guard.Leave();
}
