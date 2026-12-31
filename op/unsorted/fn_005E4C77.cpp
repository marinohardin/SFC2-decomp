// Unit:      unsorted/fn_005E4C77.cpp
// Functions: 0x005e4c77 to 0x005e4dec, 7 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>

#include "unsorted/fn_005ea9ce_pred.h"
#include "unsorted/tMetaMapControl.h"

#include <string>
#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005e4a91
void fn_005e4a91()
{
	atexit( fn_004bd431 );
}

unsigned int __fastcall fn_006078f5( const unsigned char* p );

// HYPOTHESIS: 29 three-byte entries at 0x007b5198 and the values read from them, at 0x00c3916c;
// their names are not known.
extern unsigned char g_007b5198[][ 3 ];

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00c3916c_VALUE { \
	fn_006078f5( g_007b5198[0] ), \
	fn_006078f5( g_007b5198[1] ), \
	fn_006078f5( g_007b5198[2] ), \
	fn_006078f5( g_007b5198[3] ), \
	fn_006078f5( g_007b5198[4] ), \
	fn_006078f5( g_007b5198[5] ), \
	fn_006078f5( g_007b5198[6] ), \
	fn_006078f5( g_007b5198[7] ), \
	fn_006078f5( g_007b5198[8] ), \
	fn_006078f5( g_007b5198[9] ), \
	fn_006078f5( g_007b5198[10] ), \
	fn_006078f5( g_007b5198[11] ), \
	fn_006078f5( g_007b5198[12] ), \
	fn_006078f5( g_007b5198[13] ), \
	fn_006078f5( g_007b5198[14] ), \
	fn_006078f5( g_007b5198[15] ), \
	fn_006078f5( g_007b5198[16] ), \
	fn_006078f5( g_007b5198[17] ), \
	fn_006078f5( g_007b5198[18] ), \
	fn_006078f5( g_007b5198[19] ), \
	fn_006078f5( g_007b5198[20] ), \
	fn_006078f5( g_007b5198[21] ), \
	fn_006078f5( g_007b5198[22] ), \
	fn_006078f5( g_007b5198[23] ), \
	fn_006078f5( g_007b5198[24] ), \
	fn_006078f5( g_007b5198[25] ), \
	fn_006078f5( g_007b5198[26] ), \
	fn_006078f5( g_007b5198[27] ), \
	fn_006078f5( g_007b5198[28] ) }

typedef unsigned long ULONG;	// as <windows.h> has it; the manifest reads a one-word type only

// FUNCTION: STARFLEETOP 0x005e4aa2
ULONG g_00c3916c[29] = g_00c3916c_VALUE;

// HYPOTHESIS: a global tMatrix at 0x00c39128; its name is not known.
// FUNCTION: STARFLEETOP 0x005e4c5b
tMatrix g_00c39128;

// HYPOTHESIS: a global std::string at 0x00c39118; its name is not known.
// FUNCTION: STARFLEETOP 0x005e4cb6
// FUNCTION: STARFLEETOP 0x005e4caa
// FUNCTION: STARFLEETOP 0x005e4c77
std::string g_00c39118 = "MetaViewPortHandlerNameC";
// FUNCTION: STARFLEETOP 0x005e4cc3
fn_005ea9ce_pred::fn_005ea9ce_pred( const fn_005ea9ce_elem& elem ) : m_00( elem )
{
}

// MATCH-ONLY: never called; it makes VC6 emit tMetaMapSprite's implicit copy constructor
// (0x005e4d1c).
void fn_005e4d1c_use( tMetaMapSprite* p, const tMetaMapSprite& sprite )
{
	new ((void*)p) tMetaMapSprite( sprite );
}

// MATCH-ONLY: never called; it makes VC6 emit tMetaMapNormalIcon's implicit copy constructor
// (0x005e4cd5).
void fn_005e4cd5_use( tMetaMapNormalIcon* p, const tMetaMapNormalIcon& icon )
{
	new ((void*)p) tMetaMapNormalIcon( icon );
}

// The copy constructor is implicit, as is the one of tMetaMapSprite below.
// FUNCTION: STARFLEETOP 0x005e4cd5 ??0tMetaMapNormalIcon@@QAE@ABV0@@Z

// The copy constructor is implicit: it stores the vftable after the members.
// FUNCTION: STARFLEETOP 0x005e4d1c ??0tMetaMapSprite@@QAE@ABV0@@Z

#include <map>
#include "Common/MemberCallback.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tMetaClientMapPanel.h"
#include "unsorted/tMetaClientMapPanel_Delete.h"

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

// MATCH-ONLY: the library member claimed at 0x005e8f2d, by a name of its own: named as the library's, VC6 would emit a second copy here.
struct fn_005e8f2d_owner { tHexPoint& fn_005e8f2d( const int& _Kv ); };

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// HYPOTHESIS: the elements are compared as tMetaMapNormalIcon: position, flag word and type.
// FUNCTION: STARFLEETOP 0x005e4db9
bool fn_005ea9ce_pred::operator()( const fn_005ea9ce_elem& elem )
{
	tMetaMapNormalIcon& mine = reinterpret_cast< tMetaMapNormalIcon& >( m_00 );
	const tMetaMapNormalIcon& other = reinterpret_cast< const tMetaMapNormalIcon& >( elem );
	if( mine.field_18.fn_005b69e9( other.field_18 ) && mine.field_4c == other.field_4c &&
		mine.field_14 == other.field_14 )
		return true;
	return false;
}

// HYPOTHESIS: the third wrapper holds the same kind of vector as the second; 0x005e6469 calls the
// folded push_back on it.
// FUNCTION: STARFLEETOP 0x005e4dec
tMetaClientMapPanel::tMetaClientMapPanel() :
	field_d8( tAddressMgr::Instance()->GetMapRelayAddress() ),
	field_dc( fn_005d4c97()->DefaultThreadObjectUse() ),
	field_144( new std::vector< tMetaMapNormalHex > ),
	field_15c( new std::vector< fn_005ea9ce_elem > ),
	field_174( (fn_005e907e_object*) new std::vector< fn_005ea9ce_elem > ),
	field_18c( true ),
	fField_18d( false ),
	field_190( 0 ),
	field_194( 0 ),
	field_1a0( 1 ),
	field_1cc( false )
{
	typedef tMemberCallback< tMetaClientMapPanel, nSwitch::tAddress::tStatusChangeInfo > tStatusCallback;

	field_fc.field_24.fn_005e8e55( field_1a0 );
	fn_005e8c29( tRect( 0, 0, 522, 342 ) );
	field_f0 = new tStatusCallback( this, reinterpret_cast< tStatusCallback::iMemberFunction >( &tMetaClientMapPanel::fn_005e78c6 ) );
	field_f4 = field_d8->fn_00717bf0( field_f0, true );

	tHexPoint origin( 0, 0 );
	fn_005e8f2d_owner& points = *(fn_005e8f2d_owner*) &field_1a4;
	points.fn_005e8f2d( 0 ) = origin;
	points.fn_005e8f2d( 1 ) = origin;
	points.fn_005e8f2d( 2 ) = origin;
	fn_005e6091();
}
