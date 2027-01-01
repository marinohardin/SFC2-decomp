#include "Tiger/tvectormath.h"
#include "unsorted/g_00c3a2a0_Owner.h"
#include "unsorted/fn_00602914_color.h"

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

unsigned int __fastcall fn_006078f5( const unsigned char* p );

// HYPOTHESIS: the help list's colours at 0x007b5fe8, of which the initializer reads 29, and the
// values read from them, at 0x00c3a2fc; their names are not known.
extern const fn_00602914_color g_007b5fe8[];

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00c3a2fc_VALUE { \
	fn_006078f5( &g_007b5fe8[0].red ), \
	fn_006078f5( &g_007b5fe8[1].red ), \
	fn_006078f5( &g_007b5fe8[2].red ), \
	fn_006078f5( &g_007b5fe8[3].red ), \
	fn_006078f5( &g_007b5fe8[4].red ), \
	fn_006078f5( &g_007b5fe8[5].red ), \
	fn_006078f5( &g_007b5fe8[6].red ), \
	fn_006078f5( &g_007b5fe8[7].red ), \
	fn_006078f5( &g_007b5fe8[8].red ), \
	fn_006078f5( &g_007b5fe8[9].red ), \
	fn_006078f5( &g_007b5fe8[10].red ), \
	fn_006078f5( &g_007b5fe8[11].red ), \
	fn_006078f5( &g_007b5fe8[12].red ), \
	fn_006078f5( &g_007b5fe8[13].red ), \
	fn_006078f5( &g_007b5fe8[14].red ), \
	fn_006078f5( &g_007b5fe8[15].red ), \
	fn_006078f5( &g_007b5fe8[16].red ), \
	fn_006078f5( &g_007b5fe8[17].red ), \
	fn_006078f5( &g_007b5fe8[18].red ), \
	fn_006078f5( &g_007b5fe8[19].red ), \
	fn_006078f5( &g_007b5fe8[20].red ), \
	fn_006078f5( &g_007b5fe8[21].red ), \
	fn_006078f5( &g_007b5fe8[22].red ), \
	fn_006078f5( &g_007b5fe8[23].red ), \
	fn_006078f5( &g_007b5fe8[24].red ), \
	fn_006078f5( &g_007b5fe8[25].red ), \
	fn_006078f5( &g_007b5fe8[26].red ), \
	fn_006078f5( &g_007b5fe8[27].red ), \
	fn_006078f5( &g_007b5fe8[28].red ) }

typedef unsigned long ULONG;	// as <windows.h> has it; the manifest reads a one-word type only

// FUNCTION: STARFLEETOP 0x006050b0
ULONG g_00c3a2fc[29] = g_00c3a2fc_VALUE;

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
