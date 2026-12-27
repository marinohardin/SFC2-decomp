// Unit:      unsorted/nSwitch__tUniqueName.cpp
// Functions: 0x00714f10 to 0x00715ed0, 11 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in fn_00428313.cpp (0x00428313)
#define UNIQUE_NAME_OPTEX fn_004296c8_optex	// MATCH-ONLY: ~tUniqueName expands ~tOptex
#define VECTOR_BYTE_INLINE_RESERVE	// MATCH-ONLY: 0x00715cd0 expands reserve
#define VECTOR_BYTE_INLINE_ASSIGN	// MATCH-ONLY: 0x00715500 expands the assignment
#define VECTOR_BYTE_OWN_CLEAR// MATCH-ONLY: clear and _Destroy are defined below
#define VECTOR_BYTE_OWN_DESTROY
#include "unsorted/fn_00428430_vector.h"
#include <new>
#include "unsorted/fn_00429a18_guard.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/OSVersion.h"
#include "Common/Thread/Optex.inl"
#include "unsorted/fn_0053f5ad_owner.h"
#include "unsorted/fn_00715500_Object.h"
#include "unsorted/nSwitch__tUniqueName.h"

// MATCH-ONLY: the linker shares one empty body (0x006dfe40) between the _Destroy of every vector of
// plain values, and the symbol table names it for unsigned short; the cast calls it by that name.
struct fn_006dfe40_access : public std::vector< int16u >
{
	void Destroy( int16u* first, int16u* last ) { _Destroy( first, last ); }
};

inline void std::vector< int8u >::_Destroy( iterator _F, iterator _L )
{
	( (fn_006dfe40_access*)this )->Destroy( (int16u*)_F, (int16u*)_L );
}

// The library's vector<unsigned char>::clear, which the stream operator in StreamIn expands.
// MATCH-ONLY: specialized because the range erase it calls is claimed on fn_0053f5ad_owner
// (0x0053f5ad).
inline void std::vector< int8u >::clear()
{
	( (fn_0053f5ad_owner*)this )->fn_0053f5ad( (char*)begin(), (char*)end() );
}

// The SDK's inline tOptex members, which Optex.h only declares. TryEnter stays a call.
inline void tOptex::Wait()
{
	::WaitForSingleObject( fEvent, INFINITE );
}

inline void tOptex::Enter()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return;
	}

	if( fUseCriticalSections )
	{
		::EnterCriticalSection( &( fpSharedInfo->fCriticalSection ) );
		return;
	}

	if( TryEnter() )
	{
		return;
	}

	int32u threadId = ::GetCurrentThreadId();

	if( ::InterlockedIncrement( &fpSharedInfo->fLockCount ) == 1 )
	{
		fpSharedInfo->fThreadId = threadId;
		fpSharedInfo->fRecurseCount = 1;
	}
	else
	{
		if( fpSharedInfo->fThreadId == threadId )
		{
			fpSharedInfo->fRecurseCount++;
		}
		else
		{
			Wait();

			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
	}
}

inline void tOptex::Leave()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else
		{
			--fpSharedInfo->fRecurseCount;
			if( fpSharedInfo->fRecurseCount > 0 )
			{
				::InterlockedDecrement( &fpSharedInfo->fLockCount );
			}
			else
			{
				fpSharedInfo->fThreadId = 0;
				if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
				{
					::SetEvent( fEvent );
				}
			}
		}
	}
}

class fn_007134c0_Object;
fn_007134c0_Object* fn_007134c0();

// MATCH-ONLY: reaches the members of a tUniqueName; it adds nothing to it.
struct fn_00715500_access : public nSwitch::tUniqueName
{
	friend class fn_00715500_Object;
};

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00714f10
void* tUniqueName::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tUniqueName::~tUniqueName();
	if (flags & 1)
		::operator delete(this);
	return this;
}

// MATCH-ONLY: the casts: 0x007134c0 returns the switch's tThreadState (unsorted/fn_00713000.cpp), and
// the assignment is declared on fn_00715500_Object.
// FUNCTION: STARFLEETOP 0x00715380
tUniqueName::tUniqueName( const tUniqueName& copy ) :
	fAccess( ( (tThreadState*)fn_007134c0() )->DefaultThreadObjectUse() )
{
	( (fn_00715500_Object*)this )->fn_00715500( (int32u)&copy );
}

}

// HYPOTHESIS: tUniqueName's operator=, under the class and signature its callers name it by.
// FUNCTION: STARFLEETOP 0x00715500
int fn_00715500_Object::fn_00715500( int32u arg )
{
	fn_00715500_access* name = (fn_00715500_access*)this;
	const fn_00715500_access* copy = (const fn_00715500_access*)arg;
	fn_00429a18_guard guard( (tOptex*)&name->fAccess );

	if( name != copy )
	{
		name->field_20 = copy->field_20;
	}
	return (int)name;
}

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00715750
tUniqueName::~tUniqueName()
{
	// HYPOTHESIS: waits for a user of the name to finish.
	fn_00429a18_guard guard( (tOptex*)&fAccess );
}

// FUNCTION: STARFLEETOP 0x00715cd0
void tUniqueName::StreamIn( nDataStore::tInput& input )
{
	fn_00429a18_guard guard( (tOptex*)&fAccess );

	input >> field_20;
}

// FUNCTION: STARFLEETOP 0x00715ed0
void tUniqueName::StreamOut( nDataStore::tOutput& output ) const
{
	// HYPOTHESIS: the original's optex is mutable; the cast does the same here.
	fn_00429a18_guard guard( (tOptex*)&fAccess );

	output << field_20;
}

}
