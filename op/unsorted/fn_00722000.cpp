// Unit:      unsorted/fn_00722000.cpp
// Functions: 0x00722040 to 0x00722840, 26 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "Common/Thread/Thread.h"
#include "Switch/SwitchDirectory.h"
#include "Common/SmartPtr.h"
#include "unsorted/tLanguageTag.h"
#include <string>
#include <utility>

// MATCH-ONLY: declares operator delete as not throwing, which the destructors below rely on.
#include <new>

extern "C" int atexit(void (*func)(void));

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

// HYPOTHESIS: the owner and the node are unknown; the shape (an optex, a flag and a node that holds
// another optex at +4) is the only evidence.
class fn_00722070_node
{
public:
	int f00;
	tOptex fOptex;
};

class fn_00722070_owner
{
public:
	~fn_00722070_owner();

	tOptex fOptex;
	int f14;
	fn_00722070_node* f18;
};

// FUNCTION: STARFLEETOP 0x00722070
fn_00722070_owner::~fn_00722070_owner()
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
class fn_007221c0_node
{
public:
	int f00;
	tOptex fOptex;
};

class fn_007221c0_owner
{
public:
	~fn_007221c0_owner();

	tOptex fOptex;
	int f14;
	fn_007221c0_node* f18;
};

// FUNCTION: STARFLEETOP 0x007221c0
fn_007221c0_owner::~fn_007221c0_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

// HYPOTHESIS: only what the deleting destructor needs; the destructor (0x007224e0) is declared
// without virtual so that the call here is direct.
template< class tType >
class tDelayedResult
{
public:
	~tDelayedResult();
	tDelayedResult* scalar_deleting_destructor( unsigned char flags );
};

// MATCH-ONLY: the scalar deleting destructor is written out as a member.
// FUNCTION: STARFLEETOP 0x007224c0
template<>
tDelayedResult<std::string>* tDelayedResult<std::string>::scalar_deleting_destructor( unsigned char flags )
{
	this->~tDelayedResult();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// MATCH-ONLY: serves the two tInterlockedScalar deleting destructors; each explicit
// specialization gives the claim a destructor definition in this unit, as for 0x005d8ec8.
// FUNCTION: STARFLEETOP 0x00722560
template<>
tInterlockedScalar< unsigned long >::~tInterlockedScalar()
{
}

// MATCH-ONLY: the explicit instantiation makes this unit emit the deleting destructor.
template class tInterlockedScalar< unsigned long >;

// MATCH-ONLY: as above, for the eShutdownMode instance.
// FUNCTION: STARFLEETOP 0x00722580
template<>
tInterlockedScalar< nSwitch::tSwitchDirectory::eShutdownMode >::~tInterlockedScalar()
{
}

// MATCH-ONLY: the explicit instantiation makes this unit emit the deleting destructor.
template class tInterlockedScalar< nSwitch::tSwitchDirectory::eShutdownMode >;

// HYPOTHESIS: a class whose destructor is the language tag pair's; it is not known.
class fn_007225a0_object
{
public:
	fn_007225a0_object* fn_007225a0( unsigned char flags );
};

// MATCH-ONLY: the scalar deleting destructor is written out as a member.
// FUNCTION: STARFLEETOP 0x007225a0
fn_007225a0_object* fn_007225a0_object::fn_007225a0( unsigned char flags )
{
	typedef std::pair<const tLanguageTag::eType, tSmartPtr<tLanguageTag> > tPair;
	((tPair*)this)->~pair();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00722820
void fn_00722820()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00722830
void fn_00722830()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00722840
void fn_00722840()
{
	atexit(fn_004bd431);
}
