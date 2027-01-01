// Unit:      unsorted/fn_00717000.cpp
// Functions: 0x00717170 to 0x00717a90, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// MATCH-ONLY: VC6 writes out the epilogue at each return in the first function of the file and shares
// one in the later ones, as the original's 0x00717170 does. The stream initializer that this header
// defines is compiled before it.
#include <iostream>
#include "Common/Exceptions/Validate.h"
#include "Common/OSVersion.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/Optex.inl"

// MATCH-ONLY: 0x00717580 calls the out-of-line copy of tOptex::TryEnter (0x00429785) and 0x007176f0 that
// of Enter (0x00429717), which the other functions expand. With the bodies on tOptex itself the unit
// would emit second copies of them, so they stand on a class that adds nothing to tOptex.
class fn_00717170_optex : public tOptex
{
public:
	bool TryEnter();
	void Enter();
};

inline bool fn_00717170_optex::TryEnter()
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

inline void fn_00717170_optex::Enter()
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

// MATCH-ONLY: tOptex::tGuard under a name of its own, with the SDK's inline members; under the
// guard's name the unit would emit a copy of ~tGuard (0x00429a18) unlike the original's. tnOptex is the
// class whose Enter it expands, or tOptex where the original calls the copy at 0x00429717.
template< class tnOptex > class fn_00717170_guard
{
public:
	fn_00717170_guard( tOptex* optex )
		: fOptex( optex )
	{
		Enter();
	}
	~fn_00717170_guard()
	{
		if( fNeedToLeave )
		{
			fOptex->Leave();
		}
	}
	void Enter()
	{
		fNeedToLeave = true;
		static_cast< tnOptex* >( fOptex )->Enter();
	}

protected:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

#include "unsorted/fn_00717300_owner.h"
#define SWITCH_ADDRESS_MEMBERS	// MATCH-ONLY: the members of tAddress instead of padding
#define SWITCH_ADDRESS_COPY	// MATCH-ONLY: declares 0x00717170
#include "unsorted/nSwitch__tAddress.h"

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00717170
void tAddress::fn_00717170( const tAddress& copy )
{
	fn_00717170_guard< fn_00717170_optex > guard( &field_14 );

	field_28 = copy.field_28;
	field_2c = copy.field_2c;
	fn_00717580( copy.fTempAddress );
}

}

// FUNCTION: STARFLEETOP 0x00717300
int32u fn_00717300_owner::fn_00717300() const
{
	fn_00717170_guard< fn_00717170_optex > guard( &field_14 );

	return field_28;
}

// FUNCTION: STARFLEETOP 0x00717440
int32u fn_00717300_owner::fn_00717440() const
{
	fn_00717170_guard< fn_00717170_optex > guard( &field_14 );

	return field_2c;
}

#include "Common/Callback.h"
#include "Common/Thread/ThreadPool.h"
#include "unsorted/nSwitch__tAddress__tStatusChangeInfo.h"

// The SDK defines this copy constructor inline; the copy made for the callback expands it.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy )
	: tConstSmartPtr<tnPtr>( copy )
{}

// MATCH-ONLY: the smart pointer assignment from a plain pointer, which the original inlines;
// SmartPtr.h only declares it.
template<>
inline nSwitch::tAddress* tSmartPtr<nSwitch::tAddress>::operator=( nSwitch::tAddress* pPtr )
{
	if( fObject != pPtr )
	{
		if( fObject )
			fObject->Release();
		if( pPtr )
		{
			fObject = pPtr;
			fObject->AddRef();
		}
		else
			fObject = NULL;
	}
	return fObject;
}

// MATCH-ONLY: the expanded tOptex::Enter that calls TryEnter, for the guard of 0x00717580.
class fn_00717580_optex : public tOptex
{
public:
	void Enter();
};

inline void fn_00717580_optex::Enter()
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

#define GUARD_ENTER_OPTEX fn_00717580_optex
#include "unsorted/fn_00429a18_guard.h"

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00717580
void tAddress::fn_00717580( bool param_1 )
{
	fn_00429a18_guard guard( &field_14 );

	if( fTempAddress == param_1 )
	{
		return;
	}

	fTempAddress = param_1;
	fn_007176f0( NULL );
}

// HYPOTHESIS: queues a status change for one callback, or for every registered one when the
// argument is 0; the thread pool hands each to the callback at +0x34.
// FUNCTION: STARFLEETOP 0x007176f0
void tAddress::fn_007176f0( tCallback< tStatusChangeInfo >* callback )
{
	fn_00717170_guard< tOptex > guard( &field_14 );

	int32 status = fTempAddress ? 1 : 0;

	if( callback != NULL )
	{
		tStatusChangeInfo* info = new tStatusChangeInfo;
		info->field_0 = this;
		info->field_4 = status;
		info->field_8 = (int32)callback;
		tThreadPool::Instance()->QueueWorkItem( field_34, (int32)info );
	}
	else
	{
		for( int32u i = 0; i < fNotifyCallbacks.size(); ++i )
		{
			tStatusChangeInfo* info = new tStatusChangeInfo;
			info->field_0 = this;
			info->field_4 = status;
			info->field_8 = (int32)fNotifyCallbacks[i];
			if( info->field_8 != 0 )
			{
				tThreadPool::Instance()->QueueWorkItem( field_34, (int32)info );
			}
		}
	}
}

// HYPOTHESIS: the result is the address of a tStatusChangeInfo whose third word is the callback
// to tell; it is destroyed here.
// FUNCTION: STARFLEETOP 0x007178f0
void tAddress::fn_007178f0( long result )
{
	tStatusChangeInfo* info = (tStatusChangeInfo*)result;

	if( info->field_8 != 0 )
	{
		( (tCallback<tStatusChangeInfo>*)info->field_8 )->Callback( *info );
	}

	delete info;
}

// FUNCTION: STARFLEETOP 0x00717950
bool tAddress::fn_00717950()
{
	fn_00717170_guard< fn_00717170_optex > guard( &field_14 );

	return fTempAddress;
}

// FUNCTION: STARFLEETOP 0x00717a90
bool tAddress::fn_00717a90()
{
	fn_00429a18_guard guard( &field_14 );

	if( field_28 == -2 || field_2c == -1 )
	{
		return false;
	}

	return true;
}

}
