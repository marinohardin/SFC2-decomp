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

// FUNCTION: STARFLEETOP 0x00607b81
// FUNCTION: STARFLEETOP 0x00607b75
// FUNCTION: STARFLEETOP 0x00607b42
std::string g_00c3a5c0 = "MessengerRelayNameC";
// FUNCTION: STARFLEETOP 0x00607bd7
// FUNCTION: STARFLEETOP 0x00607bcb
// FUNCTION: STARFLEETOP 0x00607b98
std::string g_00c3a5b0_Owner::g_00c3a5b0 = "cRaceIcons";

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
