// Unit:      unsorted/fn_0072DB80.cpp
// Functions: 0x0072db80 to 0x0072de50, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <vector>

// MATCH-ONLY: the library's vector for bytes as an explicit specialization, with the members the
// buffer names; it only declares operator= (0x0054d732): VC6 emits the library's body even where a
// specialization of the member is declared.
namespace std
{
template<> class vector< unsigned char, allocator< unsigned char > >
{
public:
	typedef allocator< unsigned char > _A;
	typedef unsigned char* iterator;
	typedef const unsigned char* const_iterator;
	typedef unsigned int size_type;

	vector( const vector& _X );	// defined in unsorted/nDatabase__tDatabaseObjectUpdate.cpp
	~vector()
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = 0, _Last = 0, _End = 0;
	}
	vector& operator=( const vector& _X );	// defined in unsorted/fn_0054D732.cpp
	iterator begin() { return ( _First ); }
	const_iterator begin() const { return ( (const_iterator)_First ); }
	iterator end() { return ( _Last ); }
	const_iterator end() const { return ( (const_iterator)_Last ); }
	size_type size() const { return ( _First == 0 ? 0 : _Last - _First ); }
	const unsigned char& operator[]( size_type _P ) const { return ( *( begin() + _P ) ); }
	void push_back( const unsigned char& _X ) { insert( end(), 1, _X ); }
	void insert( iterator _P, size_type _M, const unsigned char& _X );
	void insert( iterator _P, const_iterator _F, const_iterator _L );

protected:
	void _Destroy( iterator _F, iterator _L ) { for( ; _F != _L; ++_F ) allocator.destroy( _F ); }

	_A allocator;
	iterator _First, _Last, _End;
};
}
#define DATASTORE_INLINE_BUFFER_INSERT	// MATCH-ONLY: the class above declares both members itself
#define DATASTORE_NO_VECTOR_COPY

// MATCH-ONLY: the entry's bytes are its buffer here, so the compiler writes its destructor.
#define FN_0072DD20_ENTRY_BUFFER
#include "Common/DataStore/DataStoreBuffer.h"
#define MESSAGE_CACHE_ADDRESS tConstSmartPtr<tAddress>	// MATCH-ONLY: slot 11 assigns fe0
#include "unsorted/nSwitch__tMessageCache.h"

// The SDK's inline destructor of the buffer, expanded into the destructor below as in the
// original.
inline nDataStore::tBuffer::~tBuffer()
{
}

// FUNCTION: STARFLEETOP 0x0072db80 ??1fn_0072dd20_entry@@QAE@XZ

// MATCH-ONLY: never called; deleting an array takes the destructor's address, so VC6 emits the
// destructor above out of line.
void fn_0072db80_use( fn_0072dd20_entry* entries )
{
	delete[] entries;
}

#include <list>

#include "unsorted/tJobManager.h"

// The SDK's inline tOptex members, as in unsorted/fn_0072B000.cpp; Optex.h declares them only.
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
			::WaitForSingleObject( fEvent, INFINITE );

			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
	}
}

inline void tOptex::Leave()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections) {
			::LeaveCriticalSection(&fpSharedInfo->fCriticalSection);
		} else {
			--fpSharedInfo->fRecurseCount;
			if (fpSharedInfo->fRecurseCount > 0) {
				::InterlockedDecrement(&fpSharedInfo->fLockCount);
			} else {
				fpSharedInfo->fThreadId = 0;
				if (::InterlockedDecrement(&fpSharedInfo->fLockCount) > 0)
					::SetEvent(fEvent);
			}
		}
	}
}

#include "unsorted/fn_0071f1d0_guard.h"

// MATCH-ONLY: the SDK's smart pointer assignment, defined here because SmartPtr.h only declares
// it; the original inlines it.
template< typename tnPtr >
inline tnPtr* tConstSmartPtr<tnPtr>::operator=( const tnPtr* pPtr )
{
	if( fObject != pPtr )
	{
		if( fObject != NULL )
		{
			fObject->Release();
		}

		if( pPtr )
		{
			fObject = const_cast<tnPtr*>( pPtr );
			fObject->AddRef();
		}
		else
		{
			fObject = NULL;
		}
	}

	return fObject;
}

// MATCH-ONLY: tOptex with its Enter expanded, under a name of its own: the original expands it in
// slot 11, where VC6 leaves the plain inline member above as a call.
class fn_0072dbb0_optex : public tOptex
{
public:
	__forceinline void Lock()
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
				::WaitForSingleObject( fEvent, INFINITE );

				fpSharedInfo->fThreadId = threadId;
				fpSharedInfo->fRecurseCount = 1;
			}
		}
	}
};

// MATCH-ONLY: tOptex::tGuard on that lock.
class fn_0072dbb0_guard
{
public:
	__forceinline fn_0072dbb0_guard( tOptex* optex ) : fOptex( (fn_0072dbb0_optex*)optex )
	{
		fNeedToLeave = true;
		fOptex->Lock();
	}
	__forceinline ~fn_0072dbb0_guard()
	{
		if( fNeedToLeave )
			fOptex->Leave();
	}

protected:
	bool				fNeedToLeave;
	fn_0072dbb0_optex*	fOptex;
};

// Slot 11: keeps the address that replaced the one the messages were sent to.
// FUNCTION: STARFLEETOP 0x0072dbb0
void nSwitch::tMessageCache::fn_slot11( tConstSmartPtr<tAddress> address )
{
	fn_0072dbb0_guard guard( &fb4 );
	fe0 = address.Get();
}

// MATCH-ONLY: the wrapper whose Lock (0x0071bcf0) the original shares, folded, with the cache's
// own; the evidence names only this one.
typedef tSingleAccessWrapper< std::list< tJobManager::tJob > > fn_0072dd20_jobs;

typedef std::vector< fn_0072dd20_entry > fn_0072dd20_messages;

// MATCH-ONLY: the access pointer to the messages, constructed by that Lock: the call hands it this
// object as its hidden argument, so VC6 builds the result where the caller wants it. A call that
// returns the pointer under the other type is copied instead.
template<> class tAccessPointer< fn_0072dd20_messages, tSingleAccessWrapper< fn_0072dd20_messages > >
{
public:
	tAccessPointer( tSingleAccessWrapper< fn_0072dd20_messages >& wrapper )
	{
		typedef void (fn_0072dd20_jobs::*iLock)( void* );
		fn_0072dd20_jobs::iPtr (fn_0072dd20_jobs::*lock)() = &fn_0072dd20_jobs::Lock;
		( ( (fn_0072dd20_jobs&)wrapper ).*(iLock)lock )( this );
	}
	~tAccessPointer();

protected:
	int32u	fAccess[ sizeof( tOptex ) / 4 ];
	fn_0072dd20_messages*	fPointer;
	const tSingleAccessWrapper< fn_0072dd20_messages >*	fPointerGuard;
};

// Locks the messages and returns the access pointer.
// FUNCTION: STARFLEETOP 0x0072dd20
tSingleAccessWrapper< std::vector< fn_0072dd20_entry > >::iPtr nSwitch::tMessageCache::fn_0072dd20()
{
	fn_0071f1d0_guard guard( &fb4 );
	return tSingleAccessWrapper< fn_0072dd20_messages >::iPtr( fc8 );
}

// The library's insert of _M copies, for the cache's messages.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0072de50
template<> void std::vector< fn_0072dd20_entry >::insert( iterator _P, size_type _M, const fn_0072dd20_entry& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0072de50_use( fn_0072dd20_messages* messages, const fn_0072dd20_entry& value )
{
	void (fn_0072dd20_messages::*insert)( fn_0072dd20_entry*, unsigned int, const fn_0072dd20_entry& ) = &fn_0072dd20_messages::insert;
	( messages->*insert )( messages->begin(), 1, value );
}
