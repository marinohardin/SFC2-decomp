// Unit:      unsorted/tMetaClientPlayerListPanel__tAddItem.cpp
// Functions: 0x00603a5f to 0x00603a5f, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_00603e24_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tClientCharacter.h"
#define TMETACLIENTPLAYERLISTPANEL_WITH_BASES
#define TMETACLIENTPLAYERLISTPANEL_WITH_ADD_ITEM
#include "unsorted/tMetaClientPlayerListPanel.h"

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is
// 0x004296c8); with throw() no unwind state is set before the call. The SDK declares no throw().
inline tOptex::~tOptex() throw()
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

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. No unwind state is set before the call at 0x00603b7c,
// so the original's compiler knew that it cannot throw. The SDK declares no throw().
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

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The folded Lock (0x0042c709) and operator* (0x00604259), claimed in fn_0042C000.cpp and
// tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> tSingleAccessWrapper< std::vector< int > >::iPtr tSingleAccessWrapper< std::vector< int > >::Lock();
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0042C000.cpp does.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// The element of the panel's list at +0x160 (vftable 0x007b5f38): a character and a flag.
// HYPOTHESIS: the flag says that 0x00602bc7 adds the character rather than removes it.
class tMetaClientPlayerListPanel::tAddItem : public tClientCharacter
{
public:
	tAddItem( bool add = true ) : field_f8( add ) {}

	bool	field_f8;
};

typedef char tMetaClientPlayerListPanel_tAddItem_size_is_0xfc[ sizeof( tMetaClientPlayerListPanel::tAddItem ) == 0xfc ? 1 : -1 ];

// MATCH-ONLY: the casts name the callees by the symbols they are claimed with.
// FUNCTION: STARFLEETOP 0x00603a5f
void tMetaClientPlayerListPanel::fn_00603a5f( ::tAddItem* characters )
{
	tOptex::tGuard guard( &field_b8 );

	if( ( characters->field_04 == 0 ? 0 : characters->field_08 - characters->field_04 ) != 0 )
	{
		tSingleAccessWrapper< std::vector< int > >::iPtr list = reinterpret_cast<tSingleAccessWrapper< std::vector< int > >&>( field_160 ).Lock();
		// MATCH-ONLY: the library vector that ::tAddItem stands for; over its plain members the compiler
		// keeps the test's result in ebx.
		for( std::vector< tClientCharacter >::const_iterator it = ( (const std::vector< tClientCharacter >&)*characters ).begin();
			it != ( (const std::vector< tClientCharacter >&)*characters ).end(); it++ )
		{
			if( ( (fn_0042a480_object*)it )->FUN_0042a9ba().GetObjectID() > 0 )
			{
				( (fn_00603e24_object&)*(tAccessPointer< int, int >&)list ).fn_00603e24( (int)&tAddItem() );
				( (std::vector< tAddItem >&)*(tAccessPointer< int, int >&)list ).back().fn_0042984d( *it );
			}
		}
		( (tAccessPointer_0060422e&)list ).Done();
	}
}
