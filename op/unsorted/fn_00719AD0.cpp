// Unit:      unsorted/fn_00719AD0.cpp
// Functions: 0x00719ad0 to 0x00719f30, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/ThreadState.h"
#include "unsorted/fn_00429a18_guard.h"
#include "unsorted/tObject_007197c0.h"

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

template< class tnPtr >
inline tnPtr* tConstSmartPtr<tnPtr>::operator=( const tnPtr* pPtr )
{
	if( fObject != pPtr )
	{
		if( fObject != NULL )
		{
			fObject->Release();
		}

		if( pPtr != NULL )
		{
			fObject = const_cast< tnPtr* >( pPtr );
			fObject->AddRef();
		}
		else
		{
			fObject = NULL;
		}
	}

	return fObject;
}

// FUNCTION: STARFLEETOP 0x00719ad0
void nSwitch::tObject_007197c0::fn_00719ad0( int32u arg, int16 id, tConstSmartPtr<tRefCount> object )
{
	fn_00429a18_guard guard( &field_00 );

	field_14 = true;
	field_34 = arg;
	field_54 = id;
	field_74 = object.Get();
}

// FUNCTION: STARFLEETOP 0x00719ca0
void nSwitch::tObject_007197c0::fn_00719ca0()
{
	fn_00429a18_guard guard( &field_00 );

	field_14 = false;
	field_54 = 0;
	field_74 = NULL;
}
