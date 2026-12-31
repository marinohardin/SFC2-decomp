// Unit:      unsorted/tState_Namespace_Medals__tState_Medals.cpp
// Functions: 0x0046c691 to 0x0046d036, 14 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"
#include "unsorted/tApplication.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tVisObject.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_0046c52a_Object.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tObject_0096ed60.h"

class fn_004d3ef7_object;

// Defined in unsorted/fn_004D3143.cpp; no header declares it.
fn_004d3ef7_object* fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );

// HYPOTHESIS: a global whose address is passed as fn_004d3232's last argument.
extern char g_00846e50[];

// The names the string values are bound to (fn_0046C52A.cpp).
extern const char *g_00846db8[38];

// Defined in tGameState.cpp, fn_004D3143.cpp and fn_0060D529.cpp; no header declares them.
int fn_0046abb9();
int fn_0046abc5();
char fn_0046a713();
void fn_004d3306( long arg1 );
long fn_004d33a8( long arg1, long arg2 );
void fn_0060de73( int index );

namespace tState_Namespace_Medals
{

// HYPOTHESIS: derives from tGameState, as the other states do; only the slots and members
// recovered here are declared.
class tState_Medals : public tGameState
{
public:
	tState_Medals();
	virtual bool vfunction2();	// slot 1
	virtual void vfunction3();	// slot 2
	virtual bool vfunction4();	// slot 3
	virtual char *vfunction13();	// slot 12
	virtual void vfunction15( c_0046aa10_message *msg );	// slot 14
	void fn_0046ca2f(long param_1, long param_2);
	// HYPOTHESIS: members of this class, called on its own this; the argument's type and the
	// unused results are not known.
	void fn_0046cca2(int step);
	void fn_0046ce21();
	void fn_0046cfb5();

	fn_0046c5c5_Object m_0c;
	int m_14;
	int m_18;
	int m_1c[3];	// HYPOTHESIS: -1 where not yet set; compared with a number of the global object.
};

// HYPOTHESIS: returns the state's name.
// FUNCTION: STARFLEETOP 0x0046c691
char *tState_Medals::vfunction13()
{
	return "Medals";
}

// FUNCTION: STARFLEETOP 0x0046c697
bool tState_Medals::vfunction2()
{
	((fn_0046c52a_Object *)this)->fn_0046c52a();
	fn_004d31ed(vfunction13(), 1, g_00846e50, 640, 480);
	m_14 = (fn_0046abb9() - 640) / 2;
	m_18 = (fn_0046abc5() - 480) / 2;
	fn_0046ca2f((long)"MD_Rank", (long)"MD_RANK_TEMPLATE");
	fn_0046ca2f((long)"MD_Tutorials", (long)"MD_TUTORIALS_TEMPLATE");
	fn_0046ca2f((long)"MD_Technicals", (long)"MD_TECHNICALS_TEMPLATE");
	fn_0046ca2f((long)"MD_Missions", (long)"MD_MISSIONS_TEMPLATE");
	fn_0046ca2f((long)"MD_Specials", (long)"MD_SPECIALS_TEMPLATE");
	m_0c.fn_inlineSet(gObject_0092deb4->vfunction103());
	fn_0046cca2(0);
	gObject_0092deb4->vfunction39();

	for (int k = 0; k < 6; k++)
	{
		int value = gObject_0092deb4->vfunction77(0, k);
		fn_004d33a8(0x1000d + k, value != 0);
		value = gObject_0092deb4->vfunction77(1, k);
		fn_004d33a8(0x10013 + k, value != 0);
		if (k < 4)
		{
			value = gObject_0092deb4->vfunction77(2, k);
			fn_004d33a8(0x10019 + k, value != 0);
			value = gObject_0092deb4->vfunction77(3, k);
			fn_004d33a8(0x1001f + k, value != 0);
		}
	}
	fn_0046ce21();
	fn_0046ca2f((long)"MD_CareerTotals", (long)"MD_CAREERTOTALS_TEMPLATE");

	int i = 4;
	while (i--)
	{
		int j = 7;
		while (j--)
		{
			int total;
			int first;

			switch (j)
			{
			case 0:
				total = gObject_0092deb4->vfunction74(i, 11);
				total += gObject_0092deb4->vfunction74(i, 12);
				first = 0;
				break;
			case 1:
				total = gObject_0092deb4->vfunction74(i, 8);
				total += gObject_0092deb4->vfunction74(i, 7);
				total += gObject_0092deb4->vfunction74(i, 9);
				first = 4;
				break;
			case 2:
				total = gObject_0092deb4->vfunction74(i, 6);
				first = 8;
				break;
			case 3:
				total = gObject_0092deb4->vfunction74(i, 4);
				total += gObject_0092deb4->vfunction74(i, 5);
				first = 12;
				break;
			case 4:
				total = gObject_0092deb4->vfunction74(i, 3);
				first = 16;
				break;
			case 5:
				total = gObject_0092deb4->vfunction74(i, 2);
				first = 20;
				break;
			case 6:
				total = gObject_0092deb4->vfunction74(i, 14);
				total += gObject_0092deb4->vfunction74(i, 15);
				total += gObject_0092deb4->vfunction74(i, 16);
				first = 24;
				break;
			default:
				continue;
			}
			if (total != 0)
			{
				tString text;
				text.mAppendInt32s(total);
				fn_004d3179(g_00846db8[first + i], text);
			}
		}
	}
	return true;
}

}

// FUNCTION: STARFLEETOP 0x0046c9e0
void fn_0046c5c5_Object::fn_0046c9e0()
{
	tString text;
	text.mAppendInt32s( m00, 1 );
	fn_004d3179( m04, text );
}

namespace tState_Namespace_Medals
{

// HYPOTHESIS: the object fn_004d3232 returns is a tObjBase, and m_14 and m_18 are the offset
// applied to it. This is a member of tState_Medals: it calls slot 12 on its own this.
// FUNCTION: STARFLEETOP 0x0046ca2f
void tState_Medals::fn_0046ca2f(long param_1, long param_2)
{
	tObjBase *obj = (tObjBase *)fn_004d3232(param_1, param_2, 0, (long)vfunction13(), (long)g_00846e50);
	if (obj != 0)
	{
		obj->fn_0067cd70(m_14, m_18);
	}
}

// The cast names 0x0046c62a by its claim.
// FUNCTION: STARFLEETOP 0x0046ca64
bool tState_Medals::vfunction4()
{
	gObject_0092deb4->vfunction102(m_0c.m00);
	((fn_0046c52a_Object *)this)->fn_0046c62a();
	fn_004d32c4(vfunction13());
	return true;
}

// FUNCTION: STARFLEETOP 0x0046ca91
void tState_Medals::vfunction3()
{
	c_0046aa10_message msg;

	while (fn_0046aa10(&msg))
	{
		switch (msg.id)
		{
		case 0x104:
			fn_0046a713();
			return;
		case 0x10000:
			m_0c.m00 += 100;
			if (m_0c.m00 < 0)
				m_0c.m00 = 0;
			m_0c.fn_0046c9e0();
			break;
		case 0x10001:
			m_0c.m00 -= 100;
			if (m_0c.m00 < 0)
				m_0c.m00 = 0;
			m_0c.fn_0046c9e0();
			break;
		case 0x10002:
			fn_0046cca2(100);
			fn_0046cfb5();
			break;
		case 0x10003:
			fn_0046cca2(-100);
			fn_0046cfb5();
			break;
		case 0x10004:
		case 0x10005:
		case 0x10006:
			gObject_0092deb4->vfunction91(msg.id - 0x10003);
			fn_0060de73(gObject_0092deb4->vfunction39());
			for (int i = 1; i <= 3; i++)
			{
				tString name("JoinSpecialRanks_");
				name.mAppendInt32s(i);
				fn_004d3306((long)name.mCharStr());
			}
			fn_0046ce21();
			break;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0046cbca
void tState_Medals::vfunction15( c_0046aa10_message *msg )
{
	switch ( msg->m_04 )
	{
	case 0x102:
	case 0x103:
		msg->id = 0x104;
		break;
	case 0x105:
		if ( g_p008cc580->vfunction5( "Debug", "DebugKeys", 0 ) )
			msg->id = 0x10000;
		break;
	case 0x106:
		if ( g_p008cc580->vfunction5( "Debug", "DebugKeys", 0 ) )
			msg->id = 0x10001;
		break;
	case 0x10d:
		if ( g_p008cc580->vfunction5( "Debug", "DebugKeys", 0 ) )
			msg->id = 0x10002;
		break;
	case 0x10e:
		if ( g_p008cc580->vfunction5( "Debug", "DebugKeys", 0 ) )
			msg->id = 0x10003;
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0046cca2
void tState_Medals::fn_0046cca2(int step)
{
	int prestige = gObject_0092deb4->vfunction105() + step;
	if (prestige < 0)
		prestige = 0;
	gObject_0092deb4->vfunction104(prestige);

	int kind = gObject_0092deb4->vfunction39();
	int rank = gObject_0092deb4->vfunction90();
	for (int i = 0; i < 6; i++)
		fn_004d33a8(0x10007 + i, rank >= i);

	tString text;
	text = gObject_0096ed60.fn_0052da5a(kind, rank);
	text += " ";
	text += ((tString *)gObject_0092deb4->vfunction5())->mCharStr();
	fn_004d3179("RankAndName", text);

	text = "";
	text.mAppendInt32s(prestige);
	fn_004d3179("CareerPrestige", text);

	rank++;
	int cost = gObject_0096ed60.fn_0052da6d(kind, rank);
	if (cost != -1)
	{
		text = "";
		text.mAppendInt32s(cost);
		fn_004d3179("NextRankCost", text);
		text = gObject_0096ed60.fn_0052da5a(kind, rank);
		fn_004d3179("NextRank", text);
	}
}

// FUNCTION: STARFLEETOP 0x0046ce21
void tState_Medals::fn_0046ce21()
{
	if (gObject_0092deb4->vfunction92() >= 0)
	{
		int kind = gObject_0092deb4->vfunction39();
		for (int i = 0; i < 3; i++)
		{
			int cost = gObject_0096ed60.fn_0052da93(kind, i + 1);
			if (cost == 0x7fffffff)
				break;
			m_1c[i] = 0;
			if (gObject_0092deb4->vfunction92() == 0 || gObject_0092deb4->vfunction92() == i + 1)
			{
				tString name("JoinSpecialRanks_");
				tString text("MD_SPECIALRANK_TEMPLATE_");
				name.mAppendInt32s(i + 1);
				text.mAppendInt32s(i + 1);
				fn_0046ca2f((long)name.mCharStr(), (long)text.mCharStr());
				text = "";
				if (gObject_0092deb4->vfunction92() == 0)
				{
					text.mAppendInt32s(cost);
					m_1c[i] = cost;
				}
				else
					m_1c[i] = -1;
				fn_004d3179(g_00846db8[28 + i], text);
				fn_004d3179(g_00846db8[31 + i], gObject_0096ed60.fn_0052da80(kind, i + 1));
			}
		}
		fn_0046cfb5();
	}
}

// FUNCTION: STARFLEETOP 0x0046cfb5
void tState_Medals::fn_0046cfb5()
{
	for ( int i = 0; i < 3; i++ )
	{
		if ( m_1c[i] == -1 )
			fn_004d33a8( 0x10004 + i, 1 );
		fn_004d34c5( 0x10004 + i, m_1c[i] == -1 || m_1c[i] > gObject_0092deb4->vfunction105() );
	}
}

// FUNCTION: STARFLEETOP 0x0046d027
// FUNCTION: STARFLEETOP 0x0046d01b
// FUNCTION: STARFLEETOP 0x0046d011
tState_Medals g_0090e1d8;

// FUNCTION: STARFLEETOP 0x0046d036
tState_Medals::tState_Medals() : tGameState()
{
}

}
