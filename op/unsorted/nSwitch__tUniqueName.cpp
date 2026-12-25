// Unit:      unsorted/nSwitch__tUniqueName.cpp
// Functions: 0x00714f10 to 0x00715ed0, 11 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in fn_00428313.cpp (0x00428313)
#include <new>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/fn_0053f5ad_owner.h"
#include "unsorted/nSwitch__tUniqueName.h"

// MATCH-ONLY: the linker shares one empty body (0x006dfe40) between the _Destroy of every vector of
// plain values, and the symbol table names it for unsigned short; the cast calls it by that name.
struct fn_006dfe40_access : public std::vector< int16u >
{
	void Destroy( int16u* first, int16u* last ) { _Destroy( first, last ); }
};

template<> inline void std::vector< int8u >::_Destroy( iterator _F, iterator _L )
{
	( (fn_006dfe40_access*)this )->Destroy( (int16u*)_F, (int16u*)_L );
}

// The library's vector<unsigned char>::clear, which the stream operator in StreamIn expands.
// MATCH-ONLY: specialized because the range erase it calls is claimed on fn_0053f5ad_owner
// (0x0053f5ad).
template<> inline void std::vector< int8u >::clear()
{
	( (fn_0053f5ad_owner*)this )->fn_0053f5ad( (char*)begin(), (char*)end() );
}

// The SDK's inline tOptex members, which Optex.h only declares. TryEnter stays a call.
// MATCH-ONLY: the SDK declares no throw() on the destructor; without it the unwind state store
// before the member's destructor stays (as in unsorted/fn_0071B690.cpp).
inline tOptex::~tOptex() throw()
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

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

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

// FUNCTION: STARFLEETOP 0x00715750
tUniqueName::~tUniqueName()
{
	// HYPOTHESIS: waits for a user of the name to finish.
	tOptex::tGuard guard( &fAccess );
}

// FUNCTION: STARFLEETOP 0x00715cd0
void tUniqueName::StreamIn( nDataStore::tInput& input )
{
	tOptex::tGuard guard( &fAccess );

	input >> field_20;
}

// FUNCTION: STARFLEETOP 0x00715ed0
void tUniqueName::StreamOut( nDataStore::tOutput& output ) const
{
	// HYPOTHESIS: the original's optex is mutable; the cast does the same here.
	tOptex::tGuard guard( const_cast< tOptex* >( &fAccess ) );

	output << field_20;
}

}
