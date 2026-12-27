// Unit:      unsorted/fn_00727370.cpp
// Functions: 0x00727370 to 0x00727a70, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/fn_00727a40_owner.h"
#include "unsorted/fn_0072a3d0_tree.h"

#include <new>

// The SDK's inline members, which their headers only declare.
inline tOptex::~tOptex()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( tnPtr* pObject ) :
	tConstSmartPtr<tnPtr>( pObject )
{
}

template< typename tPtrType >
inline tSingleAccessWrapper<tPtrType>::tSingleAccessWrapper( tPtrType* pointer ) :
	fpPointer( pointer ),
	fPointerOptex( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() )
{
}

// MATCH-ONLY: the original expands tOptex::Enter in the first Delete of 0x00727500 and calls it in
// the second, so the body stands on a class that adds nothing to tOptex.
class fn_00727500_optex : public tOptex
{
public:
	void Enter();
};

inline void fn_00727500_optex::Enter()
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

// MATCH-ONLY: the map's delete, with its destructor by the name the symbol table gives it (0x0072a3d0).
inline void fn_00727500_delete( fn_00727a40_owner::iAddresses* addresses )
{
	( (fn_0072a3d0_tree*)addresses )->fn_0072a3d0();
	operator delete( addresses );
}

// MATCH-ONLY: the wrapper's Delete with the expanded Enter, for the call the owner's destructor makes.
class fn_00727500_wrapper : public tSingleAccessWrapper< fn_00727a40_owner::iAddresses >
{
public:
	void Delete()
	{
		static_cast< fn_00727500_optex& >( fPointerOptex ).Enter();
		if( fpPointer != NULL )
		{
			fn_00727500_delete( fpPointer );
			fpPointer = NULL;
		}
		fPointerOptex.Leave();
	}
};

template<> inline void tSingleAccessWrapper< fn_00727a40_owner::iAddresses >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer != NULL )
	{
		fn_00727500_delete( fpPointer );
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

// FUNCTION: STARFLEETOP 0x007273e0
fn_00727a40_owner::fn_00727a40_owner() :
	m_30( new nSwitch::tAddress ),
	pad34( new iAddresses )
{
}

// FUNCTION: STARFLEETOP 0x00727500
fn_00727a40_owner::~fn_00727a40_owner()
{
	( (fn_00727500_wrapper&)pad34 ).Delete();
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
#include "unsorted/fn_00727680_owner.h"






// FUNCTION: STARFLEETOP 0x00727680
int fn_00727680_owner::fn_00727680(int a1)
{
	return fn_00715500(a1);
}

#include "unsorted/fn_00727690_objm30.h"






#include "unsorted/fn_00727690_owner.h"








// FUNCTION: STARFLEETOP 0x00727690
int fn_00727690_owner::fn_00727690(int a1)
{
	return m_30->fn_00716ff0(a1);
}

#include "unsorted/fn_00727a30_owner.h"






// FUNCTION: STARFLEETOP 0x00727a30
fn_00727a30_owner * fn_00727a30_owner::fn_00727a30()
{
	return this;
}

#include "unsorted/nSwitch__tAddress.h"

// MATCH-ONLY: the SDK's smart pointer copy constructor, defined here because SmartPtr.h only
// declares it; the original inlines it.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

#include "unsorted/fn_00727a40_owner.h"










// FUNCTION: STARFLEETOP 0x00727a40
tSmartPtr<nSwitch::tAddress> fn_00727a40_owner::fn_00727a40()
{
	return m_30;
}

// HYPOTHESIS: every byte agrees; the difference is the name of Lock at 0x0071bcf0, which the
// original shares, folded, between wrappers, and the evidence has no name for this map's.
// FUNCTION: STARFLEETOP 0x00727a70
tSingleAccessWrapper< fn_00727a40_owner::iAddresses >::iPtr fn_00727a40_owner::fn_00727a70()
{
	return ( (tSingleAccessWrapper<iAddresses>*)pad34 )->Lock();
}
