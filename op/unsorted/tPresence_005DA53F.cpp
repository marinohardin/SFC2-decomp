// Unit:      unsorted/tPresence_005DA53F.cpp
// Functions: 0x005da53f to 0x005da53f, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include "Common/MemberCallback.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "unsorted/fn_005da821_owner.h"
#include "unsorted/tPresence.h"

// HYPOTHESIS: free functions on the object at +0x04 of tPresence; their names, its type and the
// callback's arguments are not recovered.
int fn_006b9c40( void* object );
int fn_006b9cb0( void* object, int, void (*callback)(), void* context );
void fn_005daee6( void* handle, const fn_005dac76_argument* value, void* context );

// The SDK's template bodies, which Common/Callback.h and Common/MemberCallback.h leave to the
// units that instantiate them.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// The SDK's inline tOptex destructor, as in unsorted/tPresence.cpp.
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

#include <stdlib.h>

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005da533
void fn_005da533()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005da53f
tPresence::tPresence() :
	m08( 0 ),
	m50( false ),
	m51( false ),
	m52( false ),
	m53( false ),
	m64( new tHeartbeatTimer )
{
	if (fn_006b9c40( m04 ))
		((fn_005da821_owner*)this)->fn_005dabfa( "Unable to initialize authorization system.  Try rebooting machine.\n" );

	if (fn_006b9cb0( m04, 0, (void (*)())fn_005daee6, this ))
		((fn_005da821_owner*)this)->fn_005dabfa( "Unable to initialize authorization system.  Try rebooting machine.\n" );

	m68 = new tMemberCallback<tPresence,unsigned long>( this, fn_005daed9 );
	m64->StartTimer( 50, 50, m68, 0 );
}
