// Unit:      unsorted/fn_005A32A1.cpp
// Functions: 0x005a32a1 to 0x005a3804, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "Common/Thread/Optex.h"
#include "unsorted/fn_005a32a1_Object.h"
#include "unsorted/fn_005c799e_Object.h"

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

// The copy unsorted/fn_00402000.cpp defines (0x00402d42).
template<> std::vector<std::string>::~vector();

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is 0x004296c8,
// claimed in tClientCharacter.cpp). 0x005a359f sets no unwind state before the call, so the compiler
// knew it cannot throw; here that takes the throw().
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}

		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}

		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18).
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005a32a1
fn_005a32a1_Object::fn_005a32a1_Object()
	: field_00( fn_005d4c97()->DefaultThreadObjectUse() ),
	field_54( 0 ),
	field_58( 0 ),
	field_5c( 0 ),
	field_60( 1.0f ),
	field_64( 0.5f ),
	field_208( 0 ),
	field_20c( 1 ),
	field_210( 0.0f ),
	field_214( 0.0f ),
	field_238( 0 )
{
}

// FUNCTION: STARFLEETOP 0x005a359f
fn_005a32a1_Object::~fn_005a32a1_Object()
{
	field_00.Enter();
	field_00.Leave();
}

// FUNCTION: STARFLEETOP 0x005a37c3
void fn_005a32a1_Object::fn_005a37c3()
{
	tOptex::tGuard guard( &field_00 );
	((fn_005c799e_Object*)this)->fn_005c7baf();
	fn_005a3804();
	guard.Leave();
}
