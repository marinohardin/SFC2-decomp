// Unit:      unsorted/fn_00479000.cpp
// Functions: 0x00479149 to 0x00479463, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "Tiger/tstring.h"
#include <map>
#include "unsorted/tObject_00479331.h"
#include "unsorted/fn_0047935a_tree.h"
#include "unsorted/tState_PersonalCampaignSetup.h"
#include "unsorted/fn_004D3143.h"

#include "unsorted/fn_00478db4_owner.h"
#include "unsorted/fn_004d27fa_owner.h"

extern "C" int atexit(void (*func)(void));

extern const char *g_00849744;	// "General_Error"

// HYPOTHESIS: pointers to panel names.
extern char *g_00849740;
extern const char *g_0084973c;
void fn_004d3306( long arg1 );

// FUNCTION: STARFLEETOP 0x00479149
void fn_00479149()
{
	fn_004d32c4( g_00849740 );
}

// Shows an error text on the named panel, or on the general one when no name is given.
// HYPOTHESIS: one operand differs: the original reads the length through `this` (+0x14). Testing m_0c swaps esi and
// edi (95.88%), also with any mix of m_0c and a reference, length() == 0, early return, switch, goto, loop, m_d4 as a true
// fn_004d27fa_owner, a base or a base's member. Only a call left out of line (__forceinline too) to reach m_d4 does not.
// Nor do these help with m_0c tested: a local const char * for the name, m_138 set as a member of the object at
// +0xd4 (both 95.88%), an inline function that shows the panel, a reference to m_d4 taken first (both far lower).
// FUNCTION: STARFLEETOP 0x00479156
void fn_00478db4_owner::fn_00479156(const std::string &text, const std::string &name)
{
	m_138 = true;
	std::string &panel = m_0c;
	panel = name;
	if (panel.empty())
	{
		panel = g_00849744;
		fn_004d31ed( panel.c_str(), 0, 0, 640, 480 );
		( (fn_004d27fa_owner *)&m_d4 )->fn_004d288f( "ErrorMessage" )->fn_004d2573( text );
	}
	else
		fn_004d31ed( panel.c_str(), 0, 0, 640, 480 );
}

// HYPOTHESIS: pointers to a panel name and to the text shown on it.
extern const char *g_0084973c;
extern const char *g_00849750;

namespace tState_Namespace_Race
{

// FUNCTION: STARFLEETOP 0x00479234
void tState_PersonalCampaignSetup::fn_00479234()
{
	field_138 = false;
	fn_004d32c4( field_0c.c_str() );
	field_0c = "";
}

// FUNCTION: STARFLEETOP 0x0047926b
void tState_PersonalCampaignSetup::fn_0047926b()
{
	fn_004d31ed( g_0084973c, 1, 0, 640, 480 );
	field_60 = "";
	( (fn_004d27fa_owner *)&field_d4 )->fn_004d288f( "BigYesNoMessage" )->fn_004d2521( g_00849750 );
}

}

// FUNCTION: STARFLEETOP 0x004792fa
void fn_004792fa()
{
	fn_004d3306( (long)g_0084973c );
}

// HYPOTHESIS: a global of this state at 0x00910b48; its name is not known.
// FUNCTION: STARFLEETOP 0x00479327
// FUNCTION: STARFLEETOP 0x0047931b
// FUNCTION: STARFLEETOP 0x00479311
tState_Namespace_Race::tState_PersonalCampaignSetup g_00910b48;

// HYPOTHESIS: a map<long,long>::operator[]; the key is read as a long.
// FUNCTION: STARFLEETOP 0x00479331
int *tObject_00479331::fn_00479331(char *key)
{
	fn_00479331_result r = fn_0057f946(fn_00479331_value(*(const long*)key, long()));
	return (int*)&(*r.first).second;
}

// The tree and its clear (0x0047935a) are in unsorted/fn_0047935a_tree.h; empty lines keep the line numbers.










// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_0047935a_use( fn_0047935a_tree * tree )
{
	void ( fn_0047935a_tree::*clear )() = &fn_0047935a_tree::clear;
	( tree->*clear )();
}

// The tree of a std::map<long, long>; the symbol table names its _Lbound (0x004793a8).
typedef std::map<long, long>::_Imp fn_004793a8_tree;
template<> fn_004793a8_tree::_Nodeptr fn_004793a8_tree::_Lbound( const long& _Kv ) const;

// HYPOTHESIS: find of the same tree, which calls its _Lbound out of line.
// FUNCTION: STARFLEETOP 0x0047936e
template<> fn_004793a8_tree::iterator fn_004793a8_tree::find( const long& _Kv )
{
	iterator _P = lower_bound( _Kv );
	return ( _P == end() || key_compare( _Kv, _Key( _P._Mynode() ) ) ? end() : _P );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_0047936e_use( fn_004793a8_tree * tree, const long & key )
{
	fn_004793a8_tree::iterator ( fn_004793a8_tree::*find )( const long & ) = &fn_004793a8_tree::find;
	( tree->*find )( key );
}

// FUNCTION: STARFLEETOP 0x004793a8
template<> fn_004793a8_tree::_Nodeptr fn_004793a8_tree::_Lbound( const long& _Kv ) const
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	while ( _X != _Nil )
		if ( key_compare( _Key( _X ), _Kv ) )
			_X = _Right( _X );
		else
			_Y = _X, _X = _Left( _X );
	return ( _Y );
}

#include "unsorted/fn_004793d2_owner.h"



















// FUNCTION: STARFLEETOP 0x004793d2
void fn_004793d2_owner::fn_004793d2()
{
	if (_Ptr->_Color == 0 && _Ptr->_Parent->_Parent == _Ptr)
		_Ptr = _Ptr->_Right;
	else if (!_Ptr->_Left->_Isnil)
	{
		fn_004793d2_node* y = _Ptr->_Left;
		while (!y->_Right->_Isnil)
			y = y->_Right;
		_Ptr = y;
	}
	else
	{
		fn_004793d2_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Left)
			_Ptr = y;
		_Ptr = y;
	}
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0047944b
void fn_0047944b()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00479457
void fn_00479457()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global tMatrix at 0x00910d58; its name is not known.
// FUNCTION: STARFLEETOP 0x00479463
// FUNCTION: STARFLEETOP 0x00479474
tMatrix g_00910d58;
