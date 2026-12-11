//	tState_Namespace_FilmRoom__tState_FilmRoom.cpp: tState_Namespace_FilmRoom::tState_FilmRoom.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tValueI.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/c_00468677_source.h"
#include "Tiger/tstring.h"

// HYPOTHESIS: the state's name, a pointer variable at 0x0084498c to "FilmRoom".
extern char *g_0084498c;

// HYPOTHESIS: a table of 15 pairs of words at 0x008449ac, the first of each pair a control name
// ("GoBack" first); this function does not read the second.
extern char *g_008449ac[15][2];

// Defined in fn_004D3143.cpp; its header does not declare it yet.
bool fn_004d37c1( long arg1 );

// HYPOTHESIS: a pointer variable at 0x0090d5fc to a control name.
extern char *g_0090d5fc;

// HYPOTHESIS: fifteen pairs of control names. The second column starts at g_008449ac.
extern const char *g_008449a8[];

namespace tState_Namespace_FilmRoom
{

class tState_FilmRoom : public tGameState
{
public:
	void fn_00463618();
	tState_FilmRoom();
	virtual char *vfunction13();
	virtual bool vfunction4();
	virtual void vfunction15( c_0046aa10_message *msg );
	// HYPOTHESIS: a member, as the call passes this in ecx.
	void fn_004636e2();
	// HYPOTHESIS: a member, as the call passes this in ecx.
	void fn_00464032(const char *name);
	// HYPOTHESIS: returns the selected recording's file name.
	tString fn_0046409d();

	// HYPOTHESIS: the types and meanings of the members at 0x0c and 0x50; 0x0c is a list.
	c_00468677_source *m_0c;
	// The destructor destroys this value at 0x10.
	tValueI<tString> m_10;	char *m_50;
	char pad_54[0x58 - 0x54];
	// HYPOTHESIS: a mode with the values 0, 1 and others.
	int m_58;
};

// FUNCTION: STARFLEETOP 0x00463612
char *tState_FilmRoom::vfunction13()
{
	return g_0084498c;
}

// HYPOTHESIS: a state member by the call from 0x00463726 and the fields at +0x10 and +0x58.
// FUNCTION: STARFLEETOP 0x00463618
void tState_FilmRoom::fn_00463618()
{
	for (const char **p = g_008449a8; (int)p < (int)(g_008449a8 + 30); p += 2)
		fn_004d35e3( p[0], p[1], 0 );
	fn_004d35ac( new tValueI<tString>, g_0090d5fc );
	m_10 = tString( "" );
	fn_004d35ac( &m_10, "FileName" );
	m_58 = 0;
}

// FUNCTION: STARFLEETOP 0x004636e2
void tState_FilmRoom::fn_004636e2()
{
	for (int i = 0; i < 15; i++)
		fn_004d35fa(g_008449ac[i][0]);
	delete fn_004d35bf(g_0090d5fc, false);
	fn_004d35bf("FileName", false);
}

// FUNCTION: STARFLEETOP 0x0046395c
bool tState_FilmRoom::vfunction4()
{
	fn_004636e2();
	fn_004d32c4(m_50);
	m_0c = 0;
	return true;
}

// FUNCTION: STARFLEETOP 0x00463c4e
void tState_FilmRoom::vfunction15( c_0046aa10_message *msg )
{
	switch (msg->m_04)
	{
	case 0x103:
		if (m_58 != 0)
			msg->id = m_58 == 1 ? 0x1000a : 0x10008;
		else
			msg->id = 0x10000;
		break;
	case 0x102:
		if (m_58 != 0)
			msg->id = m_58 == 1 ? 0x10009 : 0x10007;
		else if (!fn_004d37c1(0x1000b))
			msg->id = 0x10002;
		break;
	}
}

// FUNCTION: STARFLEETOP 0x00464032
void tState_FilmRoom::fn_00464032(const char *name)
{
	tString text(name);
	long pos = text.find(".rec", 0);
	if (pos > 0)
		text.mEndStrAt(pos);
	m_0c->vfunction54(text, -1, 0, -1);
}

// FUNCTION: STARFLEETOP 0x0046409d
tString tState_FilmRoom::fn_0046409d()
{
	tString text(*m_0c->vfunction68());
	text += ".rec";
	return text;
}

// The destructor is the compiler's own: the class declares none. The deleting destructor
// (0x004645a4) is unclaimed, as there is no destructor definition to stack it on.
// FUNCTION: STARFLEETOP 0x00464500 ??1tState_FilmRoom@tState_Namespace_FilmRoom@@UAE@XZ

// HYPOTHESIS: the one object of the state; the code after the class's constructor and deleting
// destructor has the shape of its initializer and atexit pieces. Its name is ours.
tState_FilmRoom g_tState_FilmRoom;

// HYPOTHESIS: a declared constructor with an empty body; the compiler's own would give the
// same code.
// FUNCTION: STARFLEETOP 0x00464553
tState_FilmRoom::tState_FilmRoom()
{
}

}
