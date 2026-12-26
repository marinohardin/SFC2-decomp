// Unit:      unsorted/fn_005FA000.cpp
// Functions: 0x005fa004 to 0x005fafd2, 31 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <string>
#include <vector>
#include "Common/Thread/Optex.h"
#include "unsorted/tBattles.h"
#include "unsorted/tEntityControlShip.h"
#include "unsorted/fn_005fa6cb_owner.h"
#include "unsorted/tMetaClientChatCtlrC.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The assignment of this vector (0x0055d344) is in unsorted/fn_0055D344.cpp.
#include "unsorted/fn_0055d86e_elem.h"

template<> std::vector< fn_0055d86e_elem >& std::vector< fn_0055d86e_elem >::operator=( const std::vector< fn_0055d86e_elem >& _X );

#include "unsorted/fn_005fa55e_owner.h"











// HYPOTHESIS: the C library calls that send a chat message; 0x006c2950 is declared as
// unsorted/fn_005CA000.cpp declares it, 0x006c2a20 follows its pushes.
extern "C" void fn_006c2950( int32 chat, const char* channel, const char* message, int a4 );
extern "C" void fn_006c2a20( int32 chat, const char* name, const char* message, int a4 );

// FUNCTION: STARFLEETOP 0x005fa004
void tMetaClientChatCtlrC::fn_005fa004( const std::string& message, int channel )
{
	field_16c.Enter();

	if( !field_88 )
	{
		field_16c.Leave();
		return;
	}

	int type;
	switch( channel )
	{
	case 0x3e9:
		type = 1;
		break;
	case 0x3eb:
		type = 0;
		break;
	default:
		goto leave;
	}

	fn_006c2950( (int32)field_88, field_cc.c_str(), message.c_str(), type );

leave:
	field_16c.Leave();
}

// Carries out the command 0x005f9d8c found in the text typed.
// MATCH-ONLY: the casts name 0x005f9933 and 0x005f9a21 by the class they are claimed on.
// FUNCTION: STARFLEETOP 0x005fa076
void tMetaClientChatCtlrC::fn_005fa076( const std::string& message, int channel )
{
	tOptex::tGuard guard( &field_16c );

	switch( channel )
	{
	case 0x3ea:
		fn_005fa2d7( message );
		break;
	case 0x3ec:
		( (fn_005fa6cb_owner*)this )->fn_005f9933( message );
		break;
	case 0x3ed:
		( (fn_005fa6cb_owner*)this )->fn_005f9a21( message );
		break;
	case 0x3ee:
		fn_005fa649( !field_fc );
		break;
	case 0x3ef:
		fn_005f9a6d();
		break;
	case 0x3f0:
		fn_005f9b09();
		break;
	}

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005fa530
void tMetaClientChatCtlrC::fn_005fa530( const std::string& name )
{
	if( field_88 )
	{
		fn_006c2a20( (int32)field_88, name.c_str(), "I'm sorry, but I'm AFK (Away From Keyboard) right now.", 0 );
	}
}

// FUNCTION: STARFLEETOP 0x005fa55e
void fn_005fa55e_owner::fn_005fa55e( const std::vector< fn_0055d86e_elem >& value )
{
	tOptex::tGuard guard( &m_16c );

	m_58 = value;

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005fa649
void tMetaClientChatCtlrC::fn_005fa649( bool value )
{
	field_fc = value;

	std::string text;
	if( field_fc )
	{
		text = field_13c;
	}
	else
	{
		text = field_14c;
	}

	fn_005fa117( text );
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005fa6c4_owner
{
public:
	char fn_005fa6c4();

	char	pad00[0xfc];
	char	m_fc;
};

// FUNCTION: STARFLEETOP 0x005fa6c4
char fn_005fa6c4_owner::fn_005fa6c4()
{
	return m_fc;
}

#include "unsorted/fn_005fa6cb_owner.h"










// FUNCTION: STARFLEETOP 0x005fa6cb
std::string fn_005fa6cb_owner::fn_005fa6cb()
{
	return fn_005f93c4(m_dc);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005fa6e9_owner
{
public:
	int * fn_005fa6e9();

	char	pad00[0x13c];
	int	m_13c;
};

// FUNCTION: STARFLEETOP 0x005fa6e9
int * fn_005fa6e9_owner::fn_005fa6e9()
{
	return &m_13c;
}

int fn_006c2840(int a1);

#include "unsorted/fn_005fa6f0_owner.h"












// FUNCTION: STARFLEETOP 0x005fa6f0
void fn_005fa6f0_owner::fn_005fa6f0(int a1)
{
	m_16c.Enter();
	fn_006c2840(m_88);
	m_16c.Leave();
}

// FUNCTION: STARFLEETOP 0x005fa719
void tMetaClientChatCtlrC::fn_005fa719( int32u context )
{
	tOptex::tGuard guard( &field_16c );

	fn_005fa117( field_15c );

	guard.Leave();
}

// HYPOTHESIS: three stack arguments popped by the callee; a member that ignores its object would compile the same.
// FUNCTION: STARFLEETOP 0x005fad0d
void __stdcall fn_005fad0d(int, int, int)
{
}

// HYPOTHESIS: six stack arguments popped by the callee; types unknown.
// FUNCTION: STARFLEETOP 0x005fad10
void __stdcall fn_005fad10(int, int, int, int, int, int)
{
}

// HYPOTHESIS: the class of the callee and all argument types are unknown.
class fn_005fa766_owner
{
public:
	void fn_005fa766(int a1, int a2, int a3, int a4);
};

// FUNCTION: STARFLEETOP 0x005fae90
void fn_005fae90(int a1, int a2, int a3, int a4, fn_005fa766_owner * a5)
{
	a5->fn_005fa766(a1, a2, a3, a4);
}

// HYPOTHESIS: the class of the callee and all argument types are unknown.
class fn_005fa8b1_owner
{
public:
	void fn_005fa8b1(int a1, int a2);
};

// FUNCTION: STARFLEETOP 0x005faea9
void fn_005faea9(int a1, int a2, fn_005fa8b1_owner * a3)
{
	a3->fn_005fa8b1(a1, a2);
}

// HYPOTHESIS: the class of the callee and all argument types are unknown.
class fn_005faabe_owner
{
public:
	void fn_005faabe(int a1, int a2, int a3, int a4, int a5);
};

// FUNCTION: STARFLEETOP 0x005faed1
void fn_005faed1(int a1, int a2, int a3, int a4, int a5, fn_005faabe_owner * a6)
{
	a6->fn_005faabe(a1, a2, a3, a4, a5);
}

// HYPOTHESIS: the original passes a4 as the object of 0x005fad0d (thiscall); that callee's class is unknown, so it is called as claimed.
// FUNCTION: STARFLEETOP 0x005faeed
void fn_005faeed(int a1, int a2, int a3, int a4)
{
	fn_005fad0d(a1, a2, a3);
}

// HYPOTHESIS: the original passes a7 as the object of 0x005fad10 (thiscall); that callee's class is unknown, so it is called as claimed.
// FUNCTION: STARFLEETOP 0x005faf03
void fn_005faf03(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
	fn_005fad10(a1, a2, a3, a4, a5, a6);
}

// HYPOTHESIS: 0x0054814e is a three-byte body the linker shares; only its symbol and two arguments are known.
// FUNCTION: STARFLEETOP 0x005faf22
void fn_005faf22(std::stringstream * a1, bool a2, tBattles * a3)
{
	a3->tBattles::SQLFillUpdateStream(a1, a2);
}

// FUNCTION: STARFLEETOP 0x005faf34
void fn_005faf34(int a1, int a2, int a3, int a4, tEntityControlShip * a5)
{
	a5->tEntityControlShip::fn_004177c8(a1, a2, a3, a4);
}

// HYPOTHESIS: the class of the callee and all argument types are unknown.
class fn_005fad13_owner
{
public:
	void fn_005fad13(int a1, int a2, int a3);
};

// FUNCTION: STARFLEETOP 0x005faf4d
void fn_005faf4d(int a1, int a2, int a3, fn_005fad13_owner * a4)
{
	a4->fn_005fad13(a1, a2, a3);
}

#include <map>

#include "unsorted/fn_005fb14e_tree.h"
#include "unsorted/fn_005fb71d_insert.h"

#include "unsorted/fn_005faf63_map.h"











// FUNCTION: STARFLEETOP 0x005faf63
int& fn_005faf63_map::fn_005faf63(const std::string& key)
{
	tTree::_Pairib r = m_0x00.insert(tTree::value_type(key, 0));
	return (*r.first).second;
}

// The game's out-of-line copy of the library's tree destructor for the tree of 0x005fb14e.
// FUNCTION: STARFLEETOP 0x005fafd2
template<> std::_Tree<std::string, std::pair<const std::string, int>, std::map<std::string, int>::_Kfn, std::less<std::string>, std::allocator<int> >::~_Tree()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

// MATCH-ONLY: never called; makes VC6 emit the destructor above out of line.
typedef std::map<std::string, int>::_Imp fn_005fafd2_type;
#pragma inline_depth(0)
void fn_005fafd2_use( fn_005fafd2_type* tree )
{
	tree->fn_005fafd2_type::~fn_005fafd2_type();
}
#pragma inline_depth()
