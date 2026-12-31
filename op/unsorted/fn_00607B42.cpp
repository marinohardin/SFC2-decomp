#include <string>

#include "unsorted/tValueBase.h"
#include "unsorted/c_auto_ptr.h"
#include "unsorted/tPanelMgr.h"
#include "unsorted/g_00c3a5b0_Owner.h"
#include "Tiger/tvectormath.h"

class fn_0060a54d_class;

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of the matrix below; its destructor is the empty one at
// 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060795c
void fn_0060795c()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x0060796d
tMatrix g_00c3a5d0;

unsigned int __fastcall fn_006078f5( const unsigned char* p );

// HYPOTHESIS: 29 three-byte entries at 0x007b6250 and the values read from them, at 0x00c3a614;
// their names are not known.
extern const unsigned char g_007b6250[29][3];

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00c3a614_VALUE { \
	fn_006078f5( g_007b6250[0] ), \
	fn_006078f5( g_007b6250[1] ), \
	fn_006078f5( g_007b6250[2] ), \
	fn_006078f5( g_007b6250[3] ), \
	fn_006078f5( g_007b6250[4] ), \
	fn_006078f5( g_007b6250[5] ), \
	fn_006078f5( g_007b6250[6] ), \
	fn_006078f5( g_007b6250[7] ), \
	fn_006078f5( g_007b6250[8] ), \
	fn_006078f5( g_007b6250[9] ), \
	fn_006078f5( g_007b6250[10] ), \
	fn_006078f5( g_007b6250[11] ), \
	fn_006078f5( g_007b6250[12] ), \
	fn_006078f5( g_007b6250[13] ), \
	fn_006078f5( g_007b6250[14] ), \
	fn_006078f5( g_007b6250[15] ), \
	fn_006078f5( g_007b6250[16] ), \
	fn_006078f5( g_007b6250[17] ), \
	fn_006078f5( g_007b6250[18] ), \
	fn_006078f5( g_007b6250[19] ), \
	fn_006078f5( g_007b6250[20] ), \
	fn_006078f5( g_007b6250[21] ), \
	fn_006078f5( g_007b6250[22] ), \
	fn_006078f5( g_007b6250[23] ), \
	fn_006078f5( g_007b6250[24] ), \
	fn_006078f5( g_007b6250[25] ), \
	fn_006078f5( g_007b6250[26] ), \
	fn_006078f5( g_007b6250[27] ), \
	fn_006078f5( g_007b6250[28] ) }

typedef unsigned int UINT;	// as <windows.h> has it; the manifest reads a one-word type only

// FUNCTION: STARFLEETOP 0x00607984
UINT g_00c3a614[29] = g_00c3a614_VALUE;

// FUNCTION: STARFLEETOP 0x00607b81
// FUNCTION: STARFLEETOP 0x00607b75
// FUNCTION: STARFLEETOP 0x00607b42
std::string g_00c3a5c0 = "MessengerRelayNameC";
// FUNCTION: STARFLEETOP 0x00607bd7
// FUNCTION: STARFLEETOP 0x00607bcb
// FUNCTION: STARFLEETOP 0x00607b98
std::string g_00c3a5b0_Owner::g_00c3a5b0 = "cRaceIcons";

#include "unsorted/g_00c38dc0_Owner.h"
#include "unsorted/g_00c38db0_Owner.h"
#include "unsorted/g_00c38da0_Owner.h"
#include "unsorted/g_00c38d90_Owner.h"
#include "unsorted/g_00c38d80_Owner.h"
#include "unsorted/g_00c38d70_Owner.h"
#include "unsorted/g_00c38d60_Owner.h"
#include "unsorted/g_00c39e88_Owner.h"
#include "unsorted/g_00c39a70_Owner.h"

// HYPOTHESIS: a table of ten control messages, each with the name of its button, at 0x0087b780;
// the names of the table and its class are not known. The initializer does not store the first
// message, so 0x11800 is taken from the same row of the table at 0x00876088.
struct g_0087b780_Entry
{
	long message;
	const char* name;
};

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_0087b780_VALUE { \
	{ 0x11800, g_00c38dc0_Owner::g_00c38dc0.c_str() }, \
	{ 0x11801, g_00c38db0_Owner::g_00c38db0.c_str() }, \
	{ 0x11802, g_00c38da0_Owner::g_00c38da0.c_str() }, \
	{ 0x11803, g_00c38d90_Owner::g_00c38d90.c_str() }, \
	{ 0x11804, g_00c38d80_Owner::g_00c38d80.c_str() }, \
	{ 0x11805, g_00c38d70_Owner::g_00c38d70.c_str() }, \
	{ 0x11806, g_00c38d60_Owner::g_00c38d60.c_str() }, \
	{ 0x10032, g_00c39e88_Owner::g_00c39e88.c_str() }, \
	{ 0x10c01, g_00c39a70_Owner::g_s00c39a38.c_str() }, \
	{ 0x10c02, g_00c39a70_Owner::g_s00c39a28.c_str() } }

// FUNCTION: STARFLEETOP 0x00607bf9
g_0087b780_Entry g_0087b780[10] = g_0087b780_VALUE;

// HYPOTHESIS: the global at 0x00c3a5a0 is the owner of the panel manager; its initializer zeroes
// the flag and the pointer and registers a destructor, as c_auto_ptr's do.
// HYPOTHESIS: a static member, as its guarded destructor shows; its class is not known.
class g_00c3a5a0_Owner
{
public:
	static c_auto_ptr<tPanelMgr> g_00c3a5a0;
};

// FUNCTION: STARFLEETOP 0x00607d46
// FUNCTION: STARFLEETOP 0x00607d3a
// FUNCTION: STARFLEETOP 0x00607d2b
c_auto_ptr<tPanelMgr> g_00c3a5a0_Owner::g_00c3a5a0;

// HYPOTHESIS: the table fn_0060810e builds; its entry type is declared in unsorted/tPanelMgr.cpp.
struct fn_0060810e_entry;

extern fn_0060810e_entry *g_00c3a68c;

// MATCH-ONLY: the exe calls the assignment at 0x0060a84f and the destructor at 0x00607364 for this
// global; other types' instances are folded there.
// FUNCTION: STARFLEETOP 0x00607d61
fn_0060a54d_class *fn_00607d61()
{
	c_auto_ptr<tPanelMgr> &owner = g_00c3a5a0_Owner::g_00c3a5a0;
	if ( owner.get() == 0 )
		owner = c_auto_ptr<tPanelMgr>( new tPanelMgr );
	return reinterpret_cast<fn_0060a54d_class *>( owner.get() );
}

// FUNCTION: STARFLEETOP 0x00607dce
fn_0060810e_entry *fn_00607dce()
{
    return g_00c3a68c;
}

#include "unsorted/fn_004d2636_object.h"
#include "unsorted/tDropListData.h"

void fn_0060810e();

// MATCH-ONLY: both are inline in the original; unsorted/tValueBase.h declares them out of line for
// other units.
inline tNotifier::tNotifier()
{
}

inline tValueBase::tValueBase()
{
}

// MATCH-ONLY: names the constructor (0x0045e574) by the class it is claimed on.
inline fn_004d290d_object::fn_004d290d_object()
{
	((fn_004d2636_object *)this)->fn_004d2636_object::fn_004d2636_object();
}

// HYPOTHESIS: every byte agrees; what differs is one name: the closure passed for m_0x00c is the
// folded body 0x0052132e, known under other vectors' names and not under std::vector<tString>'s.
// FUNCTION: STARFLEETOP 0x00607dd4
tPanelMgr::tPanelMgr()
	: m_0x0fc(false),
	  m_0x164(false),
	  m_0x16c(0),
	  m_0x170(false),
	  // MATCH-ONLY: the word at +0x1c8 is a member of its own, set here to -1; the header declares
	  // it inside the member before this one.
	  m_0x1cc((m_0x1b4.m_14 = -1, 0)),
	  m_0x218(-1),
	  m_0x220(-1),
	  m_0x228(0),
	  m_0x22c(new tMetaClientBriefing),
	  m_0x290(false)
{
	// MATCH-ONLY: the original calls it as a member (this is in ecx); it is claimed as a free function.
	((void (__fastcall *)(tPanelMgr *))fn_0060810e)(this);
}

// FUNCTION: STARFLEETOP 0x00607f98
tDropListData::tDropListData() : tValue<tListData>()
{
}
