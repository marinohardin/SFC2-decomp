// Unit:      unsorted/fn_0071C000.cpp
// Functions: 0x0071c040 to 0x0071c7b0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/Thread.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Callback.h"

#include <new>
#include <vector>

// HYPOTHESIS: the SDK defines tOptex's destructor and Leave inline; the unit expands both.
// MATCH-ONLY: optimized for size, so that the copies VC6 emits here are the exe's own
// (0x004296c8, 0x00429785, 0x004297fa). The functions that expand them keep the unit's flags.
#pragma optimize( "s", on )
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
#pragma optimize( "", on )

// MATCH-ONLY: the wrapper destructor below expands the SDK's inline tOptex::Enter, while the owners'
// destructors after it (0x0071c2f0 and on) call its out-of-line copy. With the body on tOptex itself
// the compiler expands it in both, so it stands here on a class that adds nothing to tOptex.
class fn_0071c040_optex : public tOptex
{
public:
	void Enter();
};

inline void fn_0071c040_optex::Enter()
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

template< typename tPtrType >
inline void tSingleAccessWrapper<tPtrType>::Delete()
{
	static_cast< fn_0071c040_optex& >( fPointerOptex ).Enter();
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

// MATCH-ONLY: the destructor is written as a specialization so that its claim has a line of its own.
// FUNCTION: STARFLEETOP 0x0071c040
template<> tSingleAccessWrapper< std::vector< tCallback< unsigned long >* > >::~tSingleAccessWrapper()
{
	Delete();
}

// MATCH-ONLY: a user so that the specialization above is emitted out of line.
void fn_emit_0071c040( fn_0071c040_wrapper* wrapper )
{
	wrapper->~fn_0071c040_wrapper();
}

// HYPOTHESIS: the owner and the node are unknown; the shape (an optex, a flag and a node that holds
// another optex at +4) is the only evidence.
class fn_0071c2f0_node
{
public:
	int f00;
	tOptex fOptex;
};

class fn_0071c2f0_owner
{
public:
	~fn_0071c2f0_owner();

	tOptex fOptex;
	int f14;
	fn_0071c2f0_node* f18;
};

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
tInterlockedScalar<short>::~tInterlockedScalar()
{
}

// MATCH-ONLY: the constructor this instantiates references the vftable, so the unit emits the
// deleting destructor claimed above.
template class tInterlockedScalar< short >;
