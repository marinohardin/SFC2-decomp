#include "Tiger/tvectormath.h"
#include "unsorted/g_00c3a2a0_Owner.h"

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

// MATCH-ONLY: the manifest reads a global's definition only without a parameter list.
#define DEFAULT_THREAD_USE fn_005d4c97()->DefaultThreadObjectUse()
extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of std::ctype<unsigned short>::id (its guard, 0x00c8193c, is
// tested just before), written out: the compiler gives its own copy a stray library line, so it
// cannot be claimed by symbol. The destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00605088
void fn_00605088()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global tMatrix at 0x00c3a2b8; its name is not known.
// FUNCTION: STARFLEETOP 0x00605099
tMatrix g_00c3a2b8;

// HYPOTHESIS: a static optex member at 0x00c3a2a0; its class and name are not known.
// FUNCTION: STARFLEETOP 0x0060529b
// FUNCTION: STARFLEETOP 0x0060528f
// FUNCTION: STARFLEETOP 0x0060526e
tOptex g_00c3a2a0_Owner::g_00c3a2a0 = DEFAULT_THREAD_USE;

#define TMETACLIENTHELPLISTPANEL_LOCKED_POINTER
#include "unsorted/tMetaClientHelpListPanelCreator.h"
#include "Common/MemberCallback.h"
#include "unsorted/fn_00424ea9_map.h"
#include "unsorted/fn_0060583c_class.h"
#include "unsorted/tHelpSettings.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// MATCH-ONLY: the map of topics is built as fn_00424ea9_map, whose inline constructor calls the
// folded set-up (0x0042511e) by its one symbol. The cast is there because 0x0060583c is claimed on
// a class of its own; this callback shows it is a member of the panel.
// FUNCTION: STARFLEETOP 0x006052b6
tMetaClientHelpListPanel::tMetaClientHelpListPanel()
	: field_13c( 0 ),
	field_140( new tHelpSettings ),
	field_144( new fn_00424ea9_map )
{
	field_15c = new tMemberCallback<tMetaClientHelpListPanel,long>( this, (void (tMetaClientHelpListPanel::*)( long ))&fn_0060583c_class::fn_0060583c );
}
