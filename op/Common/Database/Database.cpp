// Common/Database/Database.cpp
#define OPTEX_OWNER_TEST	// MATCH-ONLY: declares tOptex::CurThreadOwnsOptex
#define XTREE_OUT_OF_CLASS_LOWER_BOUND	// MATCH-ONLY: GetObjectA calls it (0x00706ed0)
#define DATABASEID_OUT_OF_LINE_COPY	// MATCH-ONLY: the ID's copy constructor is the out-of-line copy in unsorted/fn_00564870.cpp (0x00564909)
#define ACCESSVIOLATION_OUT_OF_LINE_COPY	// MATCH-ONLY: as above, for the copy constructor at 0x00705cd0
#define XTREE_OUT_OF_LINE_ERASE_NODES	// MATCH-ONLY: and their subtree erases, there too
#define XTREE_OUT_OF_LINE_ERASE	// MATCH-ONLY: the trees' single-element erases are the copies in unsorted/fn_00706000.cpp
#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the base copy constructor in the throw tables is 0x004283d4
#include "Tiger/tstring.h"
#include <time.h>
#include <algorithm>
#include <typeinfo>
#include "Common/Database/Database.h"
#include "Common/Database/DatabaseObject.h"
#include "Common/Database/DatabaseObjectUpdate.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/OSVersion.h"
#include "Common/Thread/ThreadPool.h"
#include "Common/Thread/WaitForObject.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "unsorted/fn_00571a58_owner.h"
namespace std { template<> ostream& operator<<( ostream& _O, const char* _X ); }	// MATCH-ONLY: called (0x00461164), never emitted here
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_007133b0_tree.h"
#include "unsorted/fn_007074e0_iterator.h"	// MATCH-ONLY: the sort's comparison of iterators as the original has it
#include "unsorted/fn_007060e0_insert.h"	// MATCH-ONLY: the insert that the map's expands
#include "unsorted/nDatabase__tAccessViolationOnNonLockedObject.h"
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

// The library's pop_back; the destroy leaves no code, since the lock entries have no destructor.
template< class _Ty, class _A >
inline void std::deque<_Ty, _A>::pop_back()
{
	if( !empty() )
	{
		size_type _Newoff = _Offset + _Size - 1;
		size_type _Block = _Newoff / ( 4096 / sizeof( _Ty ) );
		if( _Mapsize <= _Block )
			_Block -= _Mapsize;
		_Alval.destroy( _Map[ _Block ] + _Newoff % ( 4096 / sizeof( _Ty ) ) );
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
			_Destval( &_Value( root ) );
			_Freenode( root );
		}
	}
	// Calls the tree's _Buynode (0x00707230), which the original shares between the two maps.
	void	init()	{ _Init(); }
};

// MATCH-ONLY: as fn_00703be0_tree, for the map by allocator.
class fn_00703b10_tree : public fn_007061d0_tree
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
};

// MATCH-ONLY: the library's range erases, which the original expanded in the maps' destructors and
// called in the database's. They end in the begin() the original's trees share (0x006dc5c0).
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
			erase( _F++ );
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

// MATCH-ONLY: the vector of objects reaches three bodies the original's linker shares between its
// vectors of pointers, by the names they carry in the symbol table: the destructor (0x00571a7a), the
// insert of m copies (0x005de471) and size (0x00677940).
typedef std::vector< nDatabase::tDatabaseObject* > tObjectVector;
class tCoopThread;
typedef std::vector< tCoopThread* > tCoopThreadVector;
template<> tCoopThreadVector::size_type tCoopThreadVector::size() const;

template<> inline tObjectVector::~vector()
{
	( (fn_005717f7_vector *)this )->fn_005717f7_vector::~fn_005717f7_vector();
}

template<> inline void tObjectVector::resize( size_type _N, nDatabase::tDatabaseObject* const& _X )
{
	if ( size() < _N )
		( (fn_00571a58_owner *)this )->fn_005de471( (fn_00571a58_inner *)end(), _N - size(), (int)&_X );
	else if ( _N < ( (tCoopThreadVector *)this )->size() )
		erase( begin() + _N, end() );
}

// MATCH-ONLY: the vector's _Destroy by the name the symbol table knows the folded copy
// (0x006dfe40) under, for the push_back in AddObjectToDBIndex (0x00705900).
class fn_00705900_vector : public tCoopThreadVector
{
public:
	void	destroyRange( iterator _F, iterator _L )	{ _Destroy( _F, _L ); }
};

template<> __forceinline void tObjectVector::_Destroy( iterator _F, iterator _L )
{
	( (fn_00705900_vector *)this )->destroyRange( (tCoopThread **)_F, (tCoopThread **)_L );
}

// MATCH-ONLY: the vectors of the lock on several objects (0x00704b70) reach bodies the original's
// linker shares between its vectors of four-byte values, by the names the symbol table has for them:
// _Ucopy (0x0068eda0), _Destroy (0x006dfe40), size (0x00677940), insert (0x0072a640), erase
// (0x0071b700) and the copy constructor (0x00706070).
typedef std::vector< int32u > tLockIDVector;
typedef std::vector< tThreadEvent* > tLockEventVector;
template<> tCoopThreadVector::iterator tCoopThreadVector::_Ucopy( const_iterator _F, const_iterator _L, iterator _P );
template<> tObjectVector::vector( const tObjectVector& _X );
template<> std::vector< unsigned long >::iterator std::vector< unsigned long >::insert( iterator _P, const unsigned long& _X );	// 0x0072a640
class fn_00704b70_vector : public tCoopThreadVector
{
public:
	// The library's reserve.
	__forceinline void	reserveRange( size_type _N )
	{
		if( capacity() < _N )
		{
			iterator _S = allocator.allocate( _N, (void*)0 );
			_Ucopy( _First, _Last, _S );
			_Destroy( _First, _Last );
			allocator.deallocate( _First, _End - _First );
			_End = _S + _N;
			_Last = _S + size();
			_First = _S;
		}
	}
};

template<> inline void tLockIDVector::reserve( size_type _N )
{
	( (fn_00704b70_vector *)this )->reserveRange( _N );
}

template<> inline void tLockEventVector::reserve( size_type _N )
{
	( (fn_00704b70_vector *)this )->reserveRange( _N );
}

// The limit makes VC6 call the insert and the erase, as in the original.
#pragma inline_depth( 0 )
template<> inline void tLockIDVector::push_back( const int32u& _X )
{
	insert( _Last, _X );
}

template<> inline tLockEventVector::iterator tLockEventVector::erase( iterator _F, iterator _L )
{
	return (iterator)( (tObjectVector *)this )->erase( (tObjectVector::iterator)_F, (tObjectVector::iterator)_L );
}
#pragma inline_depth()

template<> inline void tLockEventVector::push_back( tThreadEvent* const& _X )
{
	( (tLockIDVector *)this )->push_back( (const int32u&)_X );
}

// 0x0070e300, in unsorted/fn_0070E300.cpp.
tWaitForObject::tResult fn_0070e300( std::vector< tThreadEvent* > events, bool waitForAll, int32u timeout );
typedef tWaitForObject::tResult (*fn_0070e300_objects)( tObjectVector events, bool waitForAll, int32u timeout );

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x007038e0
tDatabase::tLockInfo::tLockInfo( int32u lockID, long param_2, tDatabaseObject* pObject )
	: field_00( true ), field_04( lockID ), field_08( param_2 ), field_0c( pObject )
{
}

// FUNCTION: STARFLEETOP 0x00703900
bool tDatabase::tLockInfo::operator<( const tLockInfo& other ) const
{
	return field_04 < other.field_04;
}

// FUNCTION: STARFLEETOP 0x00703920
bool tDatabase::tLockInfo::operator<( int32u lockID ) const
{
	bool result = field_04 < lockID;
	return result;
}

// FUNCTION: STARFLEETOP 0x00703930
bool tDatabase::tLockInfo::operator==( int32u lockID ) const
{
	bool result = field_04 == lockID;
	return result;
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

	std::map< tID, tDatabaseObject* >::const_iterator it = fMasterIndex.find( id );
	if( it != fMasterIndex.end() )
		return (*it).second;

	return NULL;
}

}
// MATCH-ONLY: the expanded Enter stands on a class that adds nothing to tOptex; the others call the copy at 0x00429717.
class fn_00704290_optex : public tOptex { public: void Enter(); };
#define GUARD_ENTER_OPTEX fn_00704290_optex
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
#include "unsorted/fn_00429a18_guard.h"
inline void tOptex::Wait()
{
	::WaitForSingleObject( fEvent, INFINITE );
}

inline void fn_00704290_optex::Enter()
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
	fn_00429a18_guard guard( &fAccess );

	fDatabaseStorage->Flush();
}

// FUNCTION: STARFLEETOP 0x00704420
void tDatabase::Store( const tDatabaseObject* pObject )
{
	fn_00429a18_guard guard( &fAccess );

	fDatabaseStorage->Store( pObject->GetID() );
}

// FUNCTION: STARFLEETOP 0x007045a0
void tDatabase::Store( const tDatabaseObject& object )
{
	fn_00429a18_guard guard( &fAccess );

	fDatabaseStorage->Store( object.GetID() );
}

}

inline bool tOptex::CurThreadOwnsOptex()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return false;
	}

	int32u threadId = ::GetCurrentThreadId();

	if( fpSharedInfo->fThreadId == threadId )
	{
		return true;
	}

	return false;
}

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x00704720
void tDatabase::RemoveObjectFromDB( tDatabaseObject* pObject )
{
	tOptex::tGuard guard( &fAccess );

	tDatabaseObject* pActualObject = fMasterIndex[ pObject->GetID() ];

// MATCH-ONLY: the throws carry lines 223, 228 and 230 in the exe.
#line 223
	validate_throw( pActualObject != NULL, nException::tBaseException( "Attempt to delete DB object failed because is was not in the master list (deleted already?)!", __FILE__, __LINE__ ) );
	pActualObject->AddReference();

	try
	{
		validate_throw( pActualObject->IsLocked(), nException::tBaseException( "Attempt to delete DB object failed because is was not locked!", __FILE__, __LINE__ ) );
		const iAllocatorID allocID = tDynamicAllocator::Instance()->mGetAllocatorID( typeid( *pActualObject ) );
		validate_throw( allocID != kInvalidAllocatorID, nException::tBaseException( "Attempt to delete DB object failed allocID was invalid", __FILE__, __LINE__ ) );
#line 576

		std::vector< tDatabaseObject* >& objects = field_18[ allocID ];
		std::vector< tDatabaseObject* >::iterator end = std::remove( objects.begin(), objects.end(), pActualObject );
		objects.resize( end - objects.begin() );

		fDatabaseStorage->Free( tID( pActualObject->GetID(), 0 ) );
		UnLock( pActualObject->GetID() );
		fMasterIndex.erase( pActualObject->GetID() );

		pObject->RemoveFromDB();
	}
	catch( ... )
	{
		pActualObject->RemoveReference();
		throw;
	}

	pActualObject->RemoveReference();
}

// FUNCTION: STARFLEETOP 0x00704a10
void tDatabase::Lock( tDatabaseObject* pObject )
{
	tOptex::tGuard guard( &fAccess );
	int32u lockID = fNextLockID++;
	guard.Leave();

	tThreadEvent* pLockEvent = pObject->GetLockEvent();

	do
	{
		if( fSingleThreaded && pObject->IsLocked() )
		{
			tThreadPool::Instance()->EmptyWorkQue( true );
		}
		else
		{
// MATCH-ONLY: the validate carries line 279 in the exe.
#line 279
			validate( fAccess.CurThreadOwnsOptex() == false );
#line 617
			tWaitForObject::Wait( *pLockEvent, INFINITE );
		}
	} while( pObject->Lock( lockID ) == false );

	RecordLock( lockID, pObject );
}

// Locks every object of the list or, when it does not wait, clears the entries it could not lock.
// The loop that gives back the locks already taken never ends: its index is unsigned.
// FUNCTION: STARFLEETOP 0x00704b70
void tDatabase::fn_00704b70( std::vector< tDatabaseObject* >& objects, bool wait )
{
	int32u count = objects.size();

	std::vector< int32u > lockIDs;
	std::vector< tThreadEvent* > events;
	lockIDs.reserve( count );
	events.reserve( count );

	tOptex::tGuard guard( &fAccess );
	int32u i;
	for( i = 0; i < count; i++ )
		lockIDs.push_back( fNextLockID++ );
	if( wait )
		guard.Leave();

	bool locked;
	for( ;; )
	{
		if( wait && !fSingleThreaded )
		{
// MATCH-ONLY: the validate carries line 328 in the exe.
#line 328
			validate( fAccess.CurThreadOwnsOptex() == false );
#line 652
			events.clear();
			for( i = 0; i < count; i++ )
			{
				tDatabaseObject* pObject = objects[ i ];
				if( !pObject->IsDead() )
					events.push_back( pObject->GetLockEvent() );
			}

			if( events.size() > 0 )
				( (fn_0070e300_objects)fn_0070e300 )( (tObjectVector&)events, true, INFINITE );
		}

		locked = true;
		for( i = 0; i < count; i++ )
		{
			tDatabaseObject* pObject = objects[ i ];
			if( pObject->IsDead() )
			{
				pObject->GetLockEvent()->Signal();
			}
			else
			{
				locked = pObject->Lock( lockIDs[ i ] );
				if( !locked )
				{
					if( wait )
					{
						if( i > 0 )
						{
							for( int32u j = i - 1; j >= 0; j-- )
								objects[ j ]->UnLock();
						}
						break;
					}
					objects[ i ] = NULL;
				}
			}
		}

		if( !wait )
			break;
		if( fSingleThreaded )
		{
			if( locked )
				break;
			tThreadPool::Instance()->EmptyWorkQue( true );
		}
		else if( locked )
			break;
	}

	for( i = 0; i < count; i++ )
	{
		if( objects[ i ] && !objects[ i ]->IsDead() )
			RecordLock( lockIDs[ i ], objects[ i ] );
	}
}

// FUNCTION: STARFLEETOP 0x00704fa0
void tDatabase::RecordLock( int32u lockID, tDatabaseObject* pObject )
{
	tOptex::tGuard guard( &fAccess );

	tLockInfo lockInfo( lockID, time( NULL ) + 300, pObject );

	bool needsSort = false;
	if( fLocks.size() > 0 && !( fLocks.back() < lockInfo ) )
		needsSort = true;

	fLocks.push_back( lockInfo );

	if( needsSort )
		std::sort( fLocks.begin(), fLocks.end() );
}

// FUNCTION: STARFLEETOP 0x00705320
void tDatabase::UnLock( tDatabaseObject* pObject )
{
	fn_00429a18_guard guard( &fAccess );

	UnLock( pObject->GetID() );
}

// FUNCTION: STARFLEETOP 0x007054a0
void tDatabase::UnLock( const tID& id )
{
	tOptex::tGuard guard( &fAccess );

	tDatabaseObject* pActualObject = fMasterIndex[ id ];
// MATCH-ONLY: the validate carries line 447 in the exe.
#line 447
	validate( pActualObject );
#line 745

	std::deque< tLockInfo >::iterator it = std::lower_bound( fLocks.begin(), fLocks.end(), pActualObject->GetLockID() );
	if( it != fLocks.end() )
	{
		it->field_00 = false;
		pActualObject->UnLock();
		CompactLocks();
	}
}

// FUNCTION: STARFLEETOP 0x00705690
void tDatabase::CompactLocks()
{
	tOptex::tGuard guard( &fAccess );

	std::deque< tLockInfo >::iterator it = fLocks.begin();
	while( it != fLocks.end() && it->field_00 == false )
	{
		fLocks.pop_front();
		it = fLocks.begin();
	}

	std::deque< tLockInfo >::reverse_iterator rit = fLocks.rbegin();
	while( rit != fLocks.rend() && rit->field_00 == false )
	{
		fLocks.pop_back();
		rit = fLocks.rbegin();
	}
}

// FUNCTION: STARFLEETOP 0x00705780
void tDatabase::RecoverObjectFromStorage( tDatabaseObject* pActualObject )
{
	tOptex::tGuard guard( &fAccess );

// MATCH-ONLY: the validates carry lines 490, 492 and 493 in the exe.
#line 490
	validate( pActualObject );
	const iAllocatorID allocID = tDynamicAllocator::Instance()->mGetAllocatorID( typeid( *pActualObject ) );
	validate( allocID != kInvalidAllocatorID );
	validate( pActualObject->GetID().IsValid() );
#line 787

	pActualObject->SetLockID( 0 );
	AddObjectToDBIndex( pActualObject, allocID );
}

// FUNCTION: STARFLEETOP 0x00705900
void tDatabase::AddObjectToDBIndex( tDatabaseObject* pActualObject, iAllocatorID allocID )
{
	fMasterIndex[ pActualObject->GetID() ] = pActualObject;
	field_18[ allocID ].push_back( pActualObject );
}

// MATCH-ONLY: the update's lock ID (+0x1c) is read through the accessor the original's linker folded,
// by the name the symbol table gives it (0x00618920).
// FUNCTION: STARFLEETOP 0x00705ae0
void tDatabase::UpdateObject( const tDatabaseObjectUpdate& update, bool unlock )
{
	tOptex::tGuard guard( &fAccess );

	tDatabaseObject* pActualObject = fMasterIndex[ update.GetUpdateID() ];

	std::deque< tLockInfo >::iterator it = std::lower_bound( fLocks.begin(), fLocks.end(), (int32u)( (tString&)update ).fn_00618920() );
	if( it != fLocks.end() && *it == pActualObject->GetLockID() && it->field_00 )
	{
		update.CommitUpdate( pActualObject );
		Store( pActualObject );
		if( unlock )
			UnLock( pActualObject );
	}
	else
	{
		const type_info& type = typeid( *pActualObject );
// MATCH-ONLY: the throw carries line 531 in the exe.
#line 531
		throw tAccessViolationOnNonLockedObject( type.name(), __FILE__, __LINE__ );
#line 823
	}
}

}

// MATCH-ONLY: the ID's copy constructor again, after the functions that call the game's copy: the library's
// templates, which VC6 compiles last, expand it, as the claimed copies in unsorted/fn_00705000.cpp do.
inline nDatabase::tID::tID( const tID& copy ) : nDataStore::tStreamable( copy ), fObjectID( copy.fObjectID ) {}
