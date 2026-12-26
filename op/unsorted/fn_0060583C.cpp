// Unit:      unsorted/fn_0060583C.cpp
// Functions: 0x0060583c to 0x00605c6b, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Thread/AccessPointer.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tRelay.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}
// MATCH-ONLY: inline in the SDK; its out-of-line copy (0x004297fa) is claimed in
// unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's release,
// so the compiler knew Leave cannot throw; as in unsorted/tMetaClientMapPanel.cpp.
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

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as in MetaViewPortHandler.cpp.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer() { reinterpret_cast<tAccessPointer_0060422e*>( this )->Done(); }

// The SDK's inline functions of the writer; DataStoreOutput.h declares them only.
inline const nDataStore::tBuffer* nDataStore::tOutput::GetBuffer() const
{
	return fBuffer;
}

inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

// HYPOTHESIS: the class of 0x0060583c is not recovered; its lock (+0xb8), address (+0xac) and
// switch (+0xcc) are where a tRelay keeps them.
class fn_0060583c_class : public tRelay
{
public:
	void fn_0060583c( long value );
};

// HYPOTHESIS: sends a server a number when it is not the one the player's character has, as
// 0x005e8376 does.
// MATCH-ONLY: 0x00714000 is declared with a tStreamable, but gets the writer's buffer here.
// FUNCTION: STARFLEETOP 0x0060583c
void fn_0060583c_class::fn_0060583c( long value )
{
	tOptex::tGuard guard( &field_b8 );
	bool changed = value != ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042aa4b();
	if( changed )
	{
		nDataStore::tOutput output( 0UL );
		output << value;
		( (nSwitch::tSwitch*) field_cc )->fn_00714000( fMyAddress.Get(), 2, (const nDataStore::tStreamable*) output.GetBuffer() );
	}
}
