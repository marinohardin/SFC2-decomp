// Unit:      unsorted/fn_005F0000.cpp
// Functions: 0x005f06f5 to 0x005f07c9, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"

class tObject_005391b0; template<> void tSingleAccessWrapper<tObject_005391b0>::Delete();	// defined in unsorted/fn_005FF000.cpp

// MATCH-ONLY: the SDK's inline tOptex destructor restated with throw(), as in
// unsorted/fn_005EA000.cpp; the original sets no unwind state before calling it.
inline tOptex::~tOptex() throw() { if (fUse != tThreadState::kIgnoreThreadObject) { if (fUseCriticalSections && fpSharedInfo != NULL) ::DeleteCriticalSection(&fpSharedInfo->fCriticalSection); if (fEvent != NULL) ::CloseHandle(fEvent); if (fFileMapping == NULL) { delete fpSharedInfo; } else { ::UnmapViewOfFile(fpSharedInfo); ::CloseHandle(fFileMapping); } } }

// MATCH-ONLY: the SDK's inline guard destructor, as the units that lock an optex restate it.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave)
		fOptex->Leave();
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Restated as in
// unsorted/fn_005C9000.cpp: the original sets no unwind state before the guard's release, so the
// compiler knew Leave cannot throw.
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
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

#include "unsorted/fn_005f0775_owner.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tMissionCompleteResults.h"

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_005EE000.cpp does.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// MATCH-ONLY: the guarded object is a tMissionCompleteResults (0x005edfc5 uses it as one); the cast
// names the folded operator* by its one symbol.
// FUNCTION: STARFLEETOP 0x005f06f5
void fn_005f0775_owner::fn_005f06f5( const tMatchedMission& mission )
{
	tOptex::tGuard guard( &m_b8 );
	tSingleAccessWrapper< std::vector< int > >::iPtr results = m_16c.Lock();
	( (tMissionCompleteResults&)*(tAccessPointer< int, int >&)results ).m_0c = mission.field_60;
}

// FUNCTION: STARFLEETOP 0x005f0775
tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > > fn_005f0775_owner::fn_005f0775()
{
	tOptex::tGuard guard( &m_b8 );
	return m_16c.Lock();
}

// HYPOTHESIS: the owner is unknown. It is laid out like a tSingleAccessWrapper (an optex at +4),
// and its destructor calls the Delete instantiation at 0x005ff84a.
class tObject_005f07c9
{
public:
	~tObject_005f07c9();

	char	m_00[4];
	mutable tOptex	m_04;
};

// FUNCTION: STARFLEETOP 0x005f07c9
tObject_005f07c9::~tObject_005f07c9()
{
	((tSingleAccessWrapper< tObject_005391b0 >*) this)->Delete();
}
