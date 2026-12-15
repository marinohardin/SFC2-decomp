// tCampaignState: functions of this class (original file unknown).

#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tApplication.h"
#include "unsorted/tGameState.h"
#include "unsorted/c_0046aa10_msg.h"

// HYPOTHESIS: a cdecl function of one pointer argument at 0x004d32cf (the call's
// displacement lands there; the analysis export places it inside FUN_004d32c4).
void fn_004d32cf(void *p);

// The object at tCampaignState+0xc is a tShipUI (tShipUI.h). The id at +0x1110 follows it.
#include "unsorted/tShipUI.h"




























#include "unsorted/tCampaignState.h"
// The classes are in unsorted/tCampaignState.h; empty lines keep the line numbers.























































// FUNCTION: STARFLEETOP 0x0045da31
bool tCampaignState::vfunction4()
{
	// HYPOTHESIS: the value at +0x1110, a pointer here.
	fn_004d32cf((void *)m_1110);
	return true;
}

// HYPOTHESIS: a 0x20-byte message the queue at 0x0046aa10 fills; only the id at +0x0 is
// read here, and the constructor sets the fields below.
struct c_0046aa10_msg
{
	c_0046aa10_msg();

	int id;
	int m_04;
	int m_08;
	int m_0C;
	int m_10;
	int m_14;
	int m_18;
	int m_1C;
};

inline c_0046aa10_msg::c_0046aa10_msg()
{
	id = 0;
	m_04 = -1;
	m_14 = 0;
	m_18 = -1;
	m_1C = -1;
}

// HYPOTHESIS: cdecl functions; their names are not known.
bool fn_0046aa10(c_0046aa10_msg *msg);
void fn_0046aa58();
bool fn_0046a62d(char *name);
void fn_0046a713();

// HYPOTHESIS: an 8-byte iterator over c_0045dece: a position and its owner. fn_005f7efa
// is taken to return the entry before the position (the top of the stack).
class c_0045dece_iterator
{
public:
	c_0045dece_iterator(c_0045dece *owner);
	const char **fn_005f7efa();

	int m_pos;
	c_0045dece *m_owner;
};

inline c_0045dece_iterator::c_0045dece_iterator(c_0045dece *owner)
{
	m_pos = owner->m_0c;
	m_owner = owner;
}

#include "unsorted/tState_Campaign.h"
// The class is in unsorted/tState_Campaign.h; empty lines keep the line numbers.













// HYPOTHESIS: a cdecl function of two arguments at 0x0047559f (the analysis export places
// it inside FUN_004752b3).
void fn_0047559f(const char *name, const char *value);

// FUNCTION: STARFLEETOP 0x0045da40
void tState_Campaign::vfunction3()
{
	c_0046aa10_msg msg;

	while (fn_0046aa10(&msg))
	{
		switch (msg.id)
		{
		case 0x102:
			fn_0046aa58();
			return;
		case 0x103:
			fn_0046a62d("SpaceStation");
			return;
		case 0x104:
			if (!fn_0045dd02())
			{
				fn_0046a713();
				return;
			}
			break;
		case 0x105:
			fn_0045dc99(0x105);
			gObject_0092deb4->vfunction2(&m_0c.m_0c[m_0c.m_100c], -1);
			break;
		case 0x10006:
			m_0c.fn_004cd2c9();
			m_0c.fn_004cd739();
			break;
		case 0x10007:
			m_0c.fn_004cd2f6();
			m_0c.fn_004cd739();
			break;
		case 0x10008:
		case 0x10009:
		case 0x1000a:
		case 0x1000b:
			fn_0045dc99(msg.id);
			switch (msg.id)
			{
			case 0x10008:
				gObject_0092deb4->vfunction80(4, 0);
				break;
			case 0x10009:
				gObject_0092deb4->vfunction80(3, 0);
				break;
			case 0x1000a:
				gObject_0092deb4->vfunction80(2, 0);
				break;
			case 0x1000b:
				gObject_0092deb4->vfunction80(0, 0);
				break;
			default:
				return;
			}
			{
				tShipUI *p = &m_0c;
				p->fn_004cd1db(gObject_0092deb4->vfunction39(), gObject_0092deb4->vfunction81(0, "HULL_TEMPLATE"), m_1110);
				p->fn_004cd739();
			}
			break;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0045dbda
void tState_Campaign::vfunction6(int arg)
{
	// HYPOTHESIS: the value at +0x1110 holds a state name here; vfunction3 passes it as an id.
	const char *name = (const char *)m_1110;

	if ((name == vfunction13() && !m_1130) || (name == "playerOptions" && !m_1130))
	{
		fn_0047559f("PlayerName1", gObject_0092deb4->vfunction5());
		m_1130 = true;
	}
}

// FUNCTION: STARFLEETOP 0x0045dc2b
void tCampaignState::vfunction15(c_0046aa10_message *msg)
{
	switch (msg->m_04)
	{
	case 0x102:
		msg->id = 0x103;
		break;
	case 0x103:
		msg->id = 0x102;
		break;
	case 0x115:
		if (g_p008cc580->vfunction5("Debug", "DebugKeys", 0))
		{
			if (msg->m_04 == 0x115)
				msg->id = 0x206;
			if (msg->m_04 == 0x116)
				msg->id = 0x205;
			if (msg->m_04 == 0x117)
				msg->id = 0x204;
		}
		break;
	}
}

// HYPOTHESIS: cdecl functions; their names are not known.
void fn_004d32c4(const char *name);
void fn_004d31ed(const char *name, int arg, void *p, int width, int height);

// HYPOTHESIS: a global whose address is passed to fn_004d31ed; its type is not known.
extern char g_00843ed0[];

// FUNCTION: STARFLEETOP 0x0045dc99
void tState_Campaign::fn_0045dc99(int id)
{
	// HYPOTHESIS: the value at +0x1110 holds a state name, as in vfunction6.
	const char **name = (const char **)&m_1110;

	fn_004d32c4(*name);
	m_1114.fn_0045dece(name);
	switch (id)
	{
	case 0x105:
		*name = "playerOptions";
		break;
	case 0x10008:
	case 0x10009:
	case 0x1000a:
	case 0x1000b:
		*name = "VesselLibrary";
		break;
	}
	fn_004d31ed(*name, 1, g_00843ed0, 640, 480);
}

// FUNCTION: STARFLEETOP 0x0045dd02
bool tState_Campaign::fn_0045dd02()
{
	// HYPOTHESIS: the value at +0x1110 holds a state name, as in fn_0045dc99; the name
	// pushed there is popped here.
	const char **name = (const char **)&m_1110;

	fn_004d32c4(*name);
	*name = *c_0045dece_iterator(&m_1114).fn_005f7efa();
	m_1114.fn_0045df4b();
	if (*name == m_1114.m_18)
		return false;

	fn_004d31ed(*name, 1, g_00843ed0, 640, 480);
	const char *current = *name;
	if (current == "VesselLibrary")
	{
		tShipUI *p = &m_0c;
		p->fn_004cd1db(gObject_0092deb4->vfunction39(), gObject_0092deb4->vfunction81(0, "HULL_TEMPLATE"), (int)current);
		p->fn_004cd739();
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x0045dde5
tState_Campaign::tState_Campaign()
{
}

// FUNCTION: STARFLEETOP 0x0045ddf7
tCampaignState::~tCampaignState()
{
}

// FUNCTION: STARFLEETOP 0x0045deac
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line,
// so it is written out as a member: destroy, then delete when bit 0 of the flag is set.
tCampaignState *tCampaignState::scalar_deleting_destructor(unsigned char flags)
{
	tCampaignState::~tCampaignState();
	if (flags & 1)
		::operator delete(this);
	return this;
}

// HYPOTHESIS: tCampaignState's constructor, which tState_Campaign's constructor calls.
// FUNCTION: STARFLEETOP 0x0045de5a
tCampaignState::tCampaignState()
{
}

// HYPOTHESIS: a global tState_Campaign at 0x0090bfd8; its name is not known. The compiler
// generates its dynamic initializer (0x0045ddc0, a tail call to the constructor) from this
// definition, and its atexit registration of the destructor (0x0045ddca) too.
// FUNCTION: STARFLEETOP 0x0045ddca
// FUNCTION: STARFLEETOP 0x0045ddc0
tState_Campaign g_0090bfd8;
