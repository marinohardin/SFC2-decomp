// Unit:      unsorted/fn_00479000.cpp
// Functions: 0x00479149 to 0x00479463, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include <map>
#include "unsorted/tObject_00479331.h"
#include "unsorted/fn_00424ea9_map.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00479327 is not defined in a unit yet.
void fn_00479327();

// FUNCTION: STARFLEETOP 0x0047931b
void fn_0047931b()
{
	atexit(fn_00479327);
}

// HYPOTHESIS: a map<long,long>::operator[]; the key is read as a long.
// FUNCTION: STARFLEETOP 0x00479331
int *tObject_00479331::fn_00479331(char *key)
{
	fn_00479331_result r = fn_0057f946(fn_00479331_value(*(const long*)key, long()));
	return (int*)&(*r.first).second;
}

// HYPOTHESIS: the tree of a std::map<int, tString>; its range erase is out of line at 0x00424f9b.
typedef std::map<int, tString>::_Imp fn_0047935a_tree;

// FUNCTION: STARFLEETOP 0x0047935a
template<> void fn_0047935a_tree::clear()
{
	// MATCH-ONLY: called by the name it is claimed under, so that no copy of the erase is made here.
	fn_00424ea9_map* map = (fn_00424ea9_map*)this;
	map->fn_00424f9b( fn_00424ea9_map::iterator( map->fHead->left ), fn_00424ea9_map::iterator( map->fHead ) );
}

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

// HYPOTHESIS: a tree iterator step (_Dec); the owner is unknown, the shape is the only evidence.
struct fn_004793d2_node
{
	fn_004793d2_node* _Left;
	fn_004793d2_node* _Parent;
	fn_004793d2_node* _Right;
	long key;
	long val;
	char _Color;
	char _Isnil;
};

class fn_004793d2_owner
{
public:
	void fn_004793d2();

	fn_004793d2_node* _Ptr;
};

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

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00479463
void fn_00479463()
{
	atexit(fn_004bd431);
}
