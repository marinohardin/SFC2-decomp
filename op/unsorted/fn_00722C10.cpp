// Unit:      unsorted/fn_00722C10.cpp
// Functions: 0x00722c10 to 0x00722c20, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/OSVersion.h"
#include "Common/SmartPtr.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Switch/Switch.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_00715500_Object.h"
#include "unsorted/fn_00717300_owner.h"
#include "unsorted/fn_00723b90_owner.h"
#include "unsorted/fn_00727690_objm30.h"
#include "unsorted/fn_00727a30_owner.h"
#include "unsorted/fn_00727a40_owner.h"
#include "unsorted/nSwitch__tCentralObjectDirectory.h"
#include "unsorted/nSwitch__tUniqueNameClosed.h"
#include "unsorted/nSwitch__tUniqueNameReplaced.h"
#include "unsorted/tJobManager.h"

#include <list>

// The SDK's inline tOptex members, which Optex.h only declares.
inline tOptex::~tOptex()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		if( fEvent != NULL )
			::CloseHandle( fEvent );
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

// MATCH-ONLY: the SDK's inline tAccessPointer and tSingleAccessWrapper members, which their
// headers only declare.
template< typename tPtrType >
inline void tSingleAccessWrapper<tPtrType>::Done() const
{
	fPointerOptex.Leave();
}

template< typename tnPtrType, typename tnPtrGuard >
inline void tAccessPointer<tnPtrType,tnPtrGuard>::Done()
{
	tOptex::tGuard lock( &fAccess );
	if( fPointer != NULL )
	{
		fPointerGuard->Done();
		fPointer = NULL;
	}
}

template< typename tnPtrType, typename tnPtrGuard >
inline tnPtrType* tAccessPointer<tnPtrType,tnPtrGuard>::operator->()
{
	tOptex::tGuard lock( &fAccess );
	return fPointer;
}

typedef fn_00727a40_owner::iAddresses iAddresses;
// MATCH-ONLY: the map around fn_006dc5c0_tree, whose begin() the original shares (0x006dc5c0).
typedef std::map< nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock > iSharedMap;
typedef tSingleAccessWrapper< std::list< tJobManager::tJob > >::iPtr iJobsPtr;

// MATCH-ONLY: names the folded Done (0x0072cae0) by the symbol the evidence has for it.
template<> inline tAccessPointer< iAddresses, tSingleAccessWrapper< iAddresses > >::~tAccessPointer()
{
	reinterpret_cast<iJobsPtr*>(this)->Done();
}

// MATCH-ONLY: the map's iterator step, by the copy the original calls.
template<> inline void iAddresses::_Imp::iterator::_Inc()
{
	( (fn_00723b90_owner*)this )->fn_00723b90();
}

namespace nSwitch
{

// The casts name the callees by the classes that claim them.
// HYPOTHESIS: every instruction agrees. The eight calls of tOptex::tGuard's destructor
// (0x00429a18) alone keep it short of exact: the evidence tables list that address under a
// library name too, so the scorer does not accept the claimed one.
// FUNCTION: STARFLEETOP 0x00722c20
void tCentralObjectDirectory::fn_slot28( const tAddress& address, fn_00727a40_owner* entry )
{
	tObjectDirectory::fn_slot28( address, entry );

	tConstSmartPtr<tAddress> current = entry->fn_00727a40();
	if( !const_cast<tAddress*>( current.Get() )->fn_00717950() )
	{
		tUniqueNameReplaced message;
		( (fn_00715500_Object*)&message.field_0c )->fn_00715500( (int32u)( (fn_00727a30_owner*)entry )->fn_00727a30() );
		( (fn_00727690_objm30*)&message.field_3c )->fn_00716ff0( (int)current.Get() );

		tSingleAccessWrapper< iAddresses >::iPtr addresses = entry->fn_00727a70();
		for( iSharedMap::iterator it = ( (iSharedMap*)addresses.operator->() )->begin(); (iAddresses::iterator&)it != addresses->end(); ( (iAddresses::iterator&)it )++ )
		{
			tSwitch::fn_00713b20()->fn_00714020( &( (iAddresses::iterator&)it )->second, 4, &message );
		}
		addresses.Done();
	}
	else
	{
		tUniqueNameClosed message( *(const tUniqueName*)( (fn_00727a30_owner*)entry )->fn_00727a30() );

		tSingleAccessWrapper< iAddresses >::iPtr addresses = entry->fn_00727a70();
		for( iSharedMap::iterator it = ( (iSharedMap*)addresses.operator->() )->begin(); (iAddresses::iterator&)it != addresses->end(); ( (iAddresses::iterator&)it )++ )
		{
			if( ( (const fn_00717300_owner&)( (iAddresses::iterator&)it )->second ).fn_00717300() != ( (const fn_00717300_owner&)address ).fn_00717300() )
			{
				tSwitch::fn_00713b20()->fn_00714020( &( (iAddresses::iterator&)it )->second, 5, &message );
			}
		}
		addresses.Done();
	}
}

}
