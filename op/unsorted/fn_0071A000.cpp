// Unit:      unsorted/fn_0071A000.cpp
// Functions: 0x0071a060 to 0x0071a490, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define ASYNC_DATA_HANDLER_IMPL_FOLDED	// MATCH-ONLY: names the destructor of field_38 as it is claimed
#define INTERLOCKED_OUT_OF_LINE_CONVERSION	// MATCH-ONLY: the <short> conversion is a call (0x0071c750), never emitted here
#define SINGLE_ACCESS_WRAPPER_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: the constructor's unwind code calls the members' destructors

#include "Common/MemberCallback.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/ThreadState.h"
#include "Switch/AsyncDataHandlerImpl.h"
#include "Switch/AsyncProcedure.h"

// MATCH-ONLY: the SDK's inline tOptex::Enter, whose out-of-line copy is 0x00429717, on a class that
// adds nothing to tOptex, so that the unit emits no second copy of it.
class fn_0071a060_optex : public tOptex
{
public:
	void Enter();
};

#define GUARD_ENTER_OPTEX fn_0071a060_optex
#include "unsorted/fn_00429a18_guard.h"
#include "unsorted/tObject_007197c0.h"

inline void fn_0071a060_optex::Enter()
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

// HYPOTHESIS: the SDK defines it inline in its header; the original inlines it here.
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

// HYPOTHESIS: the object at +0x74 is a tAsyncProcedure, and the parameters are those of its slot 1.
// FUNCTION: STARFLEETOP 0x0071a060
void nSwitch::tObject_007197c0::fn_0071a060( int16 param_1, int32 param_2 )
{
	fn_00429a18_guard guard( &field_00 );

	tAsyncProcedure* procedure = (tAsyncProcedure*)field_74.Get();
	if( procedure != NULL )
	{
		procedure->vfunction2( param_1, param_2 );
	}
}

// MATCH-ONLY: the SDK's conversion of a scalar, which 0x0071a1a0 expands; the header's is left out, so
// that 0x0071a460 calls the <short> one.
class fn_0071a1a0_flag : public tInterlockedType<bool>
{
public:
	bool Get() const { tResourceGuard::tGuard guard( fResourceGuard ); return fValue; }
};

// FUNCTION: STARFLEETOP 0x0071a1a0
bool nSwitch::tObject_007197c0::fn_0071a1a0()
{
	fn_00429a18_guard guard( &field_00 );

	return ( (const fn_0071a1a0_flag&)field_14 ).Get();
}

// MATCH-ONLY: the scoped lock for the function below, which calls the out-of-line copy of
// tOptex::Enter (0x00429717) where the two above expand it.
class fn_0071a2f0_guard
{
public:
	fn_0071a2f0_guard( tOptex* optex )
		: fOptex( optex )
	{
		fNeedToLeave = true;
		fOptex->Enter();
	}

	~fn_0071a2f0_guard()
	{
		if( fNeedToLeave )
		{
			fOptex->Leave();
		}
	}

protected:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

// HYPOTHESIS: slot 5 of the procedure and this function return bool; the slot is declared with an
// int32 result in a widely shared header, so the low byte the original keeps is cast out here.
// FUNCTION: STARFLEETOP 0x0071a2f0
int8u nSwitch::tObject_007197c0::fn_0071a2f0()
{
	fn_0071a2f0_guard guard( &field_00 );

	tAsyncProcedure* procedure = (tAsyncProcedure*)field_74.Get();
	if( procedure != NULL )
	{
		return (int8u)procedure->vfunction6();
	}
	return 0;
}

// MATCH-ONLY: declared only, so that the <short> conversion is a call (0x0071c750).
template<> tInterlockedType<short>::operator short() const;

// FUNCTION: STARFLEETOP 0x0071a460
int16 nSwitch::tObject_007197c0::fn_0071a460()
{
	return field_54;
}

#include "unsorted/fn_007186e0_holder.h"

// HYPOTHESIS: the two members, a 16-bit number at +0 and the callback at +4.
// FUNCTION: STARFLEETOP 0x0071a470
fn_007186e0_holder* fn_007186e0_holder::fn_0071a470( int32u arg, void* callback )
{
	*(int16*)pad00 = (int16)arg;
	m_04 = (fn_007186e0_target*)callback;
	return this;
}

// The SDK's inline constructors, which the headers only declare.
template< typename tPtrType >
inline tSingleAccessWrapper<tPtrType>::tSingleAccessWrapper( tPtrType* pointer ) :
	fpPointer( pointer ),
	fPointerOptex( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() )
{
}

template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x0071a490
nSwitch::tAsyncDataHandler::tImpl::tImpl( tAsyncDataHandler* handler ) :
	field_04( handler ),
	field_08( new std::vector<int16> ),
	field_20( new std::vector<tObject_007197c0*> ),
	field_38( new std::vector< tCallback<unsigned long>* > )
{
	field_50 = new tMemberCallback<tImpl,int32>( this, &tImpl::fn_0071b4d0 );
}
