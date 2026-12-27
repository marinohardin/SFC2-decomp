// Unit:      unsorted/nSwitch__tMessageCache.cpp
// Functions: 0x0072d7e0 to 0x0072d9b0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <list>

#include "unsorted/fn_00429a18_guard.h"
#define MESSAGE_CACHE_OPTEX fn_004296c8_optex	// MATCH-ONLY: ~tMessageCache expands ~tOptex for fb4
#define MESSAGE_CACHE_ADDRESS tConstSmartPtr<tAddress>	// and releases fe0
// MATCH-ONLY: the entry's bytes are its buffer here, so slot 5 builds and destroys one.
#define FN_0072DD20_ENTRY_BUFFER
#define FN_0072DD20_ENTRY_CONSTRUCTOR
#include "Common/DataStore/DataStoreBuffer.h"
#include "unsorted/nSwitch__tMessageCache.h"
#include "unsorted/fn_0071f1d0_guard.h"
#include "unsorted/tJobManager.h"
#include "Switch/Switch.h"

// MATCH-ONLY: the messages' vector as an explicit specialization that only declares its insert
// (0x0072de50, claimed in unsorted/fn_0072DB80.cpp): VC6 emits the library's body, and with it the
// byte vector's operator=, even where a specialization of the member is declared.
namespace std
{
template<> class vector< fn_0072dd20_entry, allocator< fn_0072dd20_entry > >
{
public:
	typedef fn_0072dd20_entry* iterator;
	typedef unsigned int size_type;

	void insert( iterator _P, size_type _M, const fn_0072dd20_entry& _X );
	iterator end() { return ( _Last ); }
	void push_back( const fn_0072dd20_entry& _X ) { insert( end(), 1, _X ); }

protected:
	char allocator;
	iterator _First, _Last, _End;
};
}
typedef std::vector< fn_0072dd20_entry > fn_0072d9b0_messages;

// MATCH-ONLY: the vector whose destructor (0x0072e610) the original shares, folded, with the
// messages'; the evidence names only this one.
// It is specialized with the destructor alone, declared only, so that it stays a call.
namespace CryptoPP { class Integer; struct EC2NPoint; }
namespace std
{
template<> class vector< pair< CryptoPP::Integer, CryptoPP::EC2NPoint > >
{
public:
	~vector();
};
}
typedef std::vector< std::pair< CryptoPP::Integer, CryptoPP::EC2NPoint > > fn_0072e610_vector;

// The SDK's inline destructor of the buffer, expanded as in the original.
inline nDataStore::tBuffer::~tBuffer()
{
}

// MATCH-ONLY: tOptex with its Leave expanded, under a name of its own: the original expands it for
// the cache's own guard and calls the game's copy (0x004297fa) everywhere else.
class fn_0072d800_optex : public tOptex
{
public:
	__forceinline void Unlock()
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
						::SetEvent( fEvent );
				}
			}
		}
	}
};

// MATCH-ONLY: tOptex::tGuard on that lock.
class fn_0072d800_guard
{
public:
	__forceinline fn_0072d800_guard( void* optex ) : fOptex( (fn_0072d800_optex*)optex )
	{
		fNeedToLeave = true;
		fOptex->Enter();
	}
	__forceinline ~fn_0072d800_guard()
	{
		if( fNeedToLeave )
			fOptex->Unlock();
	}

protected:
	bool				fNeedToLeave;
	fn_0072d800_optex*	fOptex;
};

// MATCH-ONLY: tOptex::tGuard where the original expands its constructor and calls its destructor.
class fn_0072d9b0_guard
{
public:
	__forceinline fn_0072d9b0_guard( tOptex* optex ) : fOptex( optex )
	{
		fNeedToLeave = true;
		fOptex->Enter();
	}
	__forceinline ~fn_0072d9b0_guard()
	{
		( (tOptex::tGuard*)this )->tGuard::~tGuard();
	}

protected:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

// The SDK's inline members, which their headers only declare.
template<> inline void tSingleAccessWrapper< fn_0072d9b0_messages >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer != NULL )
	{
		delete (fn_0072e610_vector*)fpPointer;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

template< typename tPtrType >
inline void tSingleAccessWrapper<tPtrType>::Done() const
{
	fPointerOptex.Leave();
}

// MATCH-ONLY: the wrapper whose Lock (0x0071bcf0) the original shares, folded, with the cache's
// own; the evidence names only this one.
typedef std::list< tJobManager::tJob > fn_0072d9b0_list;
typedef tSingleAccessWrapper< fn_0072d9b0_list > fn_0072d9b0_wrapper;

template<> inline tAccessPointer< fn_0072d9b0_list, fn_0072d9b0_wrapper >::~tAccessPointer()
{
	fn_0072d9b0_guard guard( &fAccess );
	if( fPointer != NULL )
	{
		fPointerGuard->Done();
		fPointer = NULL;
	}
}

template<> inline fn_0072d9b0_list* tAccessPointer< fn_0072d9b0_list, fn_0072d9b0_wrapper >::operator->()
{
	fn_0071f1d0_guard guard( &fAccess );
	return fPointer;
}

// FUNCTION: STARFLEETOP 0x0072d7e0
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
nSwitch::tMessageCache* nSwitch::tMessageCache::scalar_deleting_destructor( unsigned char flags )
{
	this->tMessageCache::~tMessageCache();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x0072d800
nSwitch::tMessageCache::~tMessageCache()
{
	fn_0072d800_guard guard( &fb4 );
	fc8.Delete();
}

// Slot 5: sends the message on when the address was replaced, and keeps it otherwise.
// The casts name the callees by the classes that claim them.
// FUNCTION: STARFLEETOP 0x0072d9b0
void nSwitch::tMessageCache::fn_slot5( int32u arg1, int32u arg2 )
{
	fn_0072d800_guard guard( &fb4 );
	if( fe0.Get() )
		tSwitch::fn_00713b20()->fn_00714000( const_cast<tAddress*>( fe0.Get() ), arg1, (const nDataStore::tStreamable*)arg2 );
	else
		( (fn_0072d9b0_messages*)( (fn_0072d9b0_wrapper&)fc8 ).Lock().operator->() )->push_back( fn_0072dd20_entry( arg1, (const nDataStore::tBuffer*)arg2 ) );
}
