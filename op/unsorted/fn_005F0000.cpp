// Unit:      unsorted/fn_005F0000.cpp
// Functions: 0x005f06f5 to 0x005f07c9, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"

class tObject_005391b0;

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

// HYPOTHESIS: the owner is unknown; a vector of int behind a single-access wrapper at +0x16c,
// guarded by the optex at +0xb8.
class fn_005f0775_owner
{
public:
	tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > > fn_005f0775();

	char	pad00[0xb8];
	tOptex	m_b8;
	char	pad_after_optex[0x16c - 0xb8 - sizeof( tOptex )];
	tSingleAccessWrapper< std::vector< int > >	m_16c;
};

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
