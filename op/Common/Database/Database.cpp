// Common/Database/Database.cpp

#include <time.h>

#include "Common/Database/Database.h"
#include "Common/Database/DatabaseObject.h"
#include "Common/Log/LogStream.h"
#include "Common/OSVersion.h"
#include "Common/Thread/ThreadPool.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "unsorted/fn_00706890_Tree.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_007133b0_tree.h"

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

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

template< typename tnResult >
inline tCallback<tnResult>::~tCallback()
{}

// The library's pop_back; the lock entries have no destructor to run.
template< class _Ty, class _A >
inline void std::deque<_Ty, _A>::pop_back()
{
	if( !empty() )
	{
		if( --_Size == 0 )
		{
			_Offset = 0;
		}
	}
}

// MATCH-ONLY: the library's _Erase of the map by ID, which the original expanded in its destructor.
class fn_00703be0_tree : public fn_007133b0_tree
{
public:
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			_Erase( _Right( next ) );
			next = _Left( next );
			std::_Destroy( &_Value( root ) );
			_Freenode( root );
		}
	}
	// Calls the tree's _Buynode (0x00707230), which the original shares between the two maps.
	void	init()	{ _Init(); }
};

// MATCH-ONLY: as fn_00703be0_tree, for the map by allocator; its _Erase is called by the name it is
// claimed under.
class fn_00703b10_tree : public fn_007061d0_tree
{
public:
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			( (fn_00706890_Tree *)this )->fn_00706890( (fn_00706890_Node *)_Right( next ) );
			next = _Left( next );
			std::_Destroy( &_Value( root ) );
			_Freenode( root );
		}
	}
};

// MATCH-ONLY: the library's range erases, which the original expanded in the maps' destructors and
// called in the database's. They end in the begin() the original shares between its trees
// (0x006dc5c0), and call the single-element erase by the name it is claimed under.
template<> inline fn_007133b0_tree::iterator fn_007133b0_tree::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	( (fn_00703be0_tree *)this )->eraseNodes( _Root() );
	_Root() = _Nil, _Size = 0;
	_Lmost() = _Head, _Rmost() = _Head;
	fn_006dc5c0_tree::iterator first = ( (fn_006dc5c0_tree *)this )->begin();
	return *(iterator *)&first;
}

template<> inline fn_007061d0_tree::iterator fn_007061d0_tree::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			( (fn_007064b0_tree *)this )->erase( (fn_007064b0_tree::iterator&)_F++ );
		return ( _F );
	}
	( (fn_00703b10_tree *)this )->eraseNodes( _Root() );
	_Root() = _Nil, _Size = 0;
	_Lmost() = _Head, _Rmost() = _Head;
	fn_006dc5c0_tree::iterator first = ( (fn_006dc5c0_tree *)this )->begin();
	return *(iterator *)&first;
}

// MATCH-ONLY: the library's bodies, on the range erases above.
template<> inline fn_007133b0_tree::~_Tree()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

template<> inline fn_007061d0_tree::~_Tree()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

template<> inline void fn_007061d0_tree::_Init()
{
	( (fn_00703be0_tree *)this )->init();
}

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x007038e0
tDatabase::tLockInfo::tLockInfo( int32u lockID, long param_2, tDatabaseObject* pObject )
	: field_00( true ), field_04( lockID ), field_08( param_2 ), field_0c( pObject )
{
}

// FUNCTION: STARFLEETOP 0x00703940
tDatabase::tDatabase( tDatabaseStorage* storage )
	: fAccess( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() ),
	fDatabaseStorage( storage ),
	fNextLockID( 1 ),
	fAlarm( NULL ),
	fAlarmCB( NULL )
{
	fDatabaseStorage->RecoverData( this );

	fAlarm = new tHeartbeatTimer;
	fAlarmCB = new tMemberCallback< tDatabase, int32u >( this, &tDatabase::OnTick );
	fAlarm->StartTimer( 60000, 60000, fAlarmCB, 0 );

	if( tThreadPool::Instance()->GetMaxThreads() == 1 )
		fSingleThreaded = true;
	else
		fSingleThreaded = false;
}

// The destructors of the database's two maps are the compiler's own.
// HYPOTHESIS: 0x00703b10 has the original's instructions; the SDK library's names for its calls to
// 0x00706890 and 0x007064b0 are this map's _Erase and erase, which are claimed under other names.
// FUNCTION: STARFLEETOP 0x00703b10 ??1?$map@JV?$vector@PAVtDatabaseObject@nDatabase@@V?$allocator@PAVtDatabaseObject@nDatabase@@@std@@@std@@U?$less@J@2@V?$allocator@V?$vector@PAVtDatabaseObject@nDatabase@@V?$allocator@PAVtDatabaseObject@nDatabase@@@std@@@std@@@2@@std@@QAE@XZ

// FUNCTION: STARFLEETOP 0x00703be0 ??1?$map@VtID@nDatabase@@PAVtDatabaseObject@2@U?$less@VtID@nDatabase@@@std@@V?$allocator@PAVtDatabaseObject@nDatabase@@@5@@std@@QAE@XZ

// FUNCTION: STARFLEETOP 0x00703af0
// FUNCTION: STARFLEETOP 0x00703cb0
tDatabase::~tDatabase()
{
	tOptex::tGuard guard( &fAccess );

	if( fAlarm )
	{
		fAlarm->StopTimer();
		delete fAlarm;
		fAlarm = NULL;
	}

	if( fAlarmCB )
	{
		delete fAlarmCB;
		fAlarmCB = NULL;
	}

	delete fDatabaseStorage;
}

// FUNCTION: STARFLEETOP 0x00703ea0
void tDatabase::OnTick( int32u context )
{
	tOptex::tGuard guard( &fAccess );

	long now = time( NULL );
	bool timedOut = false;

	for( std::deque< tLockInfo >::iterator it = fLocks.begin(); it != fLocks.end(); it++ )
	{
		if( it->field_00 && it->field_08 < now )
		{
			if( it->field_0c )
				nLog::info << "Lock timed out!  (" << it->field_0c->SQLTableName() << ")" << nLog::report;
			else
				nLog::info << "Lock timed out!  Object deleted." << nLog::report;

			it->field_00 = false;
			if( it->field_0c && it->field_0c->GetID().IsValid() )
				it->field_0c->UnLock();

			timedOut = true;
		}
	}

	if( timedOut )
		CompactLocks();
}

// FUNCTION: STARFLEETOP 0x00704120
const tDatabaseObject* tDatabase::GetObjectA( const tID& id ) const
{
	tOptex::tGuard guard( &fAccess );

	std::map< tID, tDatabaseObject* >::const_iterator it = field_2c.find( id );
	if( it != field_2c.end() )
		return (*it).second;

	return NULL;
}

}

// HYPOTHESIS: Enter, TryEnter and Wait are inline (Flush expands all three) but defined only
// here, after GetObjectA, which still calls the out-of-line Enter.
inline bool tOptex::TryEnter()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return false;
	}

	if( fUseCriticalSections )
	{
		return false;
	}

	int32u threadId = ::GetCurrentThreadId();

	bool thisThreadOwnsTheOptex = false;
	int32u spinCount = fpSharedInfo->fSpinCount;

	do
	{
		thisThreadOwnsTheOptex = ( 0 == ( *( OSSPECIFIC::OS_InterlockedCompareExchange ) )( &fpSharedInfo->fLockCount, 1, 0 ) );

		if( thisThreadOwnsTheOptex )
		{
			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
		else
		{
			if( fpSharedInfo->fThreadId == threadId )
			{
				::InterlockedIncrement( &fpSharedInfo->fLockCount );
				fpSharedInfo->fRecurseCount++;
				thisThreadOwnsTheOptex = TRUE;
			}
		}
	} while( !thisThreadOwnsTheOptex && ( spinCount-- > 0 ) );

	return( thisThreadOwnsTheOptex );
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

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x00704290
void tDatabase::Flush()
{
	tOptex::tGuard guard( &fAccess );

	fDatabaseStorage->Flush();
}

// FUNCTION: STARFLEETOP 0x00704420
void tDatabase::Store( const tDatabaseObject* pObject )
{
	tOptex::tGuard guard( &fAccess );

	fDatabaseStorage->Store( pObject->GetID() );
}

// FUNCTION: STARFLEETOP 0x007045a0
void tDatabase::Store( const tDatabaseObject& object )
{
	tOptex::tGuard guard( &fAccess );

	fDatabaseStorage->Store( object.GetID() );
}

}
