// Unit:      unsorted/fn_0071C000.cpp
// Functions: 0x0071c040 to 0x0071c7b0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
#define INTERLOCKED_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: 0x005d8ee4, claimed in unsorted/fn_005D8000.cpp
#include "Common/Thread/Thread.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Callback.h"

#include <new>
#include <vector>

// HYPOTHESIS: the SDK defines tOptex's destructor and Leave inline; the unit expands both.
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

namespace OSSPECIFIC
{
	extern LONG (*OS_InterlockedCompareExchange)( LPLONG Destination, LONG Exchange, LONG Comperand );
}

// The SDK's inline TryEnter: Delete (0x0071c190) expands it, the wrapper destructor (0x0071c040) calls it.
// MATCH-ONLY: the expanded one has a class of its own, so that this unit emits no copy of tOptex's (0x00429785).
class fn_0071c190_optex : public tOptex { public: bool TryEnter(); };
inline bool fn_0071c190_optex::TryEnter()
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

// MATCH-ONLY: the wrapper destructor below expands the SDK's inline tOptex::Enter, while the owners'
// destructors after it (0x0071c2f0 and on) call its out-of-line copy. With the body on tOptex itself
// the compiler expands it in both, so it stands here on a class that adds nothing to tOptex.
template< typename tnOptex > class fn_0071c040_optex : public tOptex
{
public:
	void Enter();
};

template< typename tnOptex > inline void fn_0071c040_optex<tnOptex>::Enter()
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

	if( reinterpret_cast< tnOptex* >( this )->TryEnter() )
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

// FUNCTION: STARFLEETOP 0x0071c190
template< typename tPtrType >
inline void tSingleAccessWrapper<tPtrType>::Delete()
{
	static_cast< fn_0071c040_optex< fn_0071c190_optex >& >( fPointerOptex ).Enter();
	if( fpPointer != NULL )
	{
		// MATCH-ONLY: the cast names the vector's folded _Destroy (0x006dfe40) by the element type
		// the symbol table knows it under.
		delete reinterpret_cast< std::vector< int16u >* >( fpPointer );
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

// HYPOTHESIS: the wrapper whose Delete the symbol table names at 0x0071c190. The bytes show a
// wrapped vector of elements with no destructor, not the element type.
typedef tSingleAccessWrapper< std::vector< tCallback< unsigned long >* > > fn_0071c040_wrapper;

// MATCH-ONLY: Delete as the destructor expands it, with TryEnter called.
class fn_0071c040_open : public fn_0071c040_wrapper
{
public:
	void Delete()
	{
		static_cast< fn_0071c040_optex< tOptex >& >( fPointerOptex ).Enter();
		if( fpPointer != NULL )
		{
			delete reinterpret_cast< std::vector< int16u >* >( fpPointer );
			fpPointer = NULL;
		}
		fPointerOptex.Leave();
	}
};

// MATCH-ONLY: the destructor is written as a specialization so that its claim has a line of its own.
// FUNCTION: STARFLEETOP 0x0071c040
template<> tSingleAccessWrapper< std::vector< tCallback< unsigned long >* > >::~tSingleAccessWrapper()
{
	static_cast< fn_0071c040_open* >( this )->Delete();
}

// MATCH-ONLY: a user so that the specialization above is emitted out of line.
void fn_emit_0071c040( fn_0071c040_wrapper* wrapper )
{
	wrapper->~fn_0071c040_wrapper();
}

// MATCH-ONLY: its address is taken so that the unit emits the wrapper's Delete.
void ( fn_0071c040_wrapper::*g_fn_emit_0071c190 )() = &fn_0071c040_wrapper::Delete;

#include "unsorted/fn_0071c2f0_owner.h"


















// FUNCTION: STARFLEETOP 0x0071c2f0
fn_0071c2f0_owner::~fn_0071c2f0_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

// HYPOTHESIS: the owner and the node are unknown; the shape (an optex, a flag and a node that holds
// another optex at +4) is the only evidence.
class fn_0071c440_node
{
public:
	int f00;
	tOptex fOptex;
};

class fn_0071c440_owner
{
public:
	~fn_0071c440_owner();

	tOptex fOptex;
	int f14;
	fn_0071c440_node* f18;
};

// FUNCTION: STARFLEETOP 0x0071c440
fn_0071c440_owner::~fn_0071c440_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

// HYPOTHESIS: the owner and the node are unknown; the shape (an optex, a flag and a node that holds
// another optex at +4) is the only evidence.
class fn_0071c590_node
{
public:
	int f00;
	tOptex fOptex;
};

class fn_0071c590_owner
{
public:
	~fn_0071c590_owner();

	tOptex fOptex;
	int f14;
	fn_0071c590_node* f18;
};

// FUNCTION: STARFLEETOP 0x0071c590
fn_0071c590_owner::~fn_0071c590_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

// MATCH-ONLY: the <short> instance is written as a specialization: Thread.h's template definition
// carries the <long> instance's claims, and only one instance can be claimed there. No other unit
// uses the <short> one.
// FUNCTION: STARFLEETOP 0x0071c6e0
// FUNCTION: STARFLEETOP 0x0071c700
template<> inline tInterlockedScalar<short>::~tInterlockedScalar()
{
}

// MATCH-ONLY: the <short> instance's conversion, a specialization for the reason above; it is not
// inline, so that the unit emits it without a user.
// FUNCTION: STARFLEETOP 0x0071c750
template<> tInterlockedType<short>::operator short() const
{
	tResourceGuard::tGuard guard( fResourceGuard );
	return fValue;
}

// MATCH-ONLY: the constructor this instantiates references the vftable, so the unit emits the
// deleting destructor claimed above.
template class tInterlockedScalar< short >;

#include "Switch/DataHandler.h"

template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

class fn_007134c0_Object;
fn_007134c0_Object* dc_GetSwitchThreadState();

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0071c7a0
void fn_0071c7a0()
{
	atexit( fn_004bd431 );
}

// MATCH-ONLY: the cast undoes the placeholder type 0x007134c0 is declared with; what it returns is
// the switch's tThreadState (unsorted/fn_00713000.cpp).
// HYPOTHESIS: the callback's argument is the packet's address, which the work item receives as a long.
// FUNCTION: STARFLEETOP 0x0071c7b0
nSwitch::tDataHandler::tDataHandler() :
	f_04( ( (tThreadState*)dc_GetSwitchThreadState() )->DefaultThreadObjectUse() ),
	f_18( 0 ),
	f_38( false ),
	f_58( true ),
	f_b0( NULL )
{
	f_78 = new tMemberCallback<tDataHandler,long>( this, (tMemberCallback<tDataHandler,long>::iMemberFunction)&tDataHandler::fn_0071d220 );
}
