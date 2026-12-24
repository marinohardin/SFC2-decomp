// Unit:      unsorted/fn_00672000.cpp
// Functions: 0x00672130 to 0x006729c0, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <mmsystem.h>

#include "unsorted/tScrollBar.h"	// fn_00672870

extern "C" int atexit(void (*func)(void));

extern unsigned long g_00c68b9c;
extern unsigned long g_00c68ba0;
extern unsigned long g_00c68ba4;

#include "unsorted/fn_004832b3_elem.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/tListIterator_004cf9b3.h"

// HYPOTHESIS: a library set's destructor, as 0x0060fe80; the element type is not recovered. Its
// _Erase (0x00450cb5) is the one of the tree of fn_004832b3_elem, so the set is written on that tree.
class fn_00672130_set : public std::set<fn_004832b3_elem>::_Imp
{
public:
	void	fn_00672130();
	iterator	fn_004d1d6f( iterator it );
	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			_Erase( _Right( next ) );
			next = _Left( next );
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the iterator's two operator++, nested as in the library.
	static iterator &	preInc( iterator & it )
	{
		( (tListIterator_004cf9b3 *)&it )->fn_00450ce5();
		return it;
	}
	static iterator	postInc( iterator & it )
	{
		iterator tmp = it;
		preInc( it );
		return tmp;
	}
	// MATCH-ONLY: the library's range erase, which ends in the begin() the original shares
	// between its trees (0x006dc5c0); 0x00450ce5 is the iterator's increment.
	fn_006dc5c0_tree::iterator	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				fn_004d1d6f( postInc( first ) );
			return *(fn_006dc5c0_tree::iterator *)&first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return ( (fn_006dc5c0_tree *)this )->begin();
		}
	}
	// MATCH-ONLY: the library's ~_Tree, inline as in the original's destructor.
	void	destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};

// FUNCTION: STARFLEETOP 0x00672130
void fn_00672130_set::fn_00672130()
{
	destroy();
}

// HYPOTHESIS: the _Min of a tree: a node starts with its left pointer and has its nil flag at
// +0x11; the node's value type is not known.
// FUNCTION: STARFLEETOP 0x00672510
char **fn_00672510(char **node)
{
	while (!(*node)[0x11])
		node = (char **)*node;
	return node;
}

// HYPOTHESIS: a tree's lower bound by an unsigned long key; the class is not known.
struct fn_00672780_node
{
	fn_00672780_node* m00;
	fn_00672780_node* m04;
	fn_00672780_node* m08;
	unsigned long m0c;
};

struct fn_00672780_tree
{
	char m00[4];
	fn_00672780_node* m04;
	fn_00672780_node* m08;
	fn_00672780_node* fn_00672780(const unsigned long& key);
};

// FUNCTION: STARFLEETOP 0x00672780
fn_00672780_node* fn_00672780_tree::fn_00672780(const unsigned long& key)
{
	fn_00672780_node* x = m04->m04;
	fn_00672780_node* y = m04;
	while (x != m08)
	{
		if (x->m0c < key)
			x = x->m08;
		else
		{
			y = x;
			x = x->m00;
		}
	}
	return y;
}

// HYPOTHESIS: notes the time and the value given; the type of the value is not known.
// FUNCTION: STARFLEETOP 0x006728a0
void fn_006728a0(unsigned long value)
{
	g_00c68ba0 = timeGetTime();
	g_00c68b9c = value;
}

// FUNCTION: STARFLEETOP 0x006728c0
void fn_006728c0()
{
	g_00c68ba4 = fn_00672870();
}

// FUNCTION: STARFLEETOP 0x006728d0
void fn_006728d0()
{
	if (g_00c68ba4)
	{
		fn_006728a0(g_00c68ba4);
		g_00c68ba4 = 0;
	}
}

#include "unsorted/tTigerQ3BltPart.h"
// The class is in unsorted/tTigerQ3BltPart.h; empty lines keep the line numbers.







// HYPOTHESIS: only the default constructor and the destructor the global's startup code uses
// are declared; the layout is not known.
class tQBoxRectListEx
{
public:
	tQBoxRectListEx();
	~tQBoxRectListEx();
};

#include "unsorted/tSysMemSurf.h"
// The class is in unsorted/tSysMemSurf.h; these lines keep the line numbers.
//
//
//
//
//
//

// FUNCTION: STARFLEETOP 0x00672930
tTigerQ3BltPart g_00c68c68;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00672950 is not defined in a unit yet.
void fn_00672950();

// FUNCTION: STARFLEETOP 0x00672940
void fn_00672940()
{
	atexit(fn_00672950);
}

// FUNCTION: STARFLEETOP 0x00672970
tQBoxRectListEx g_00c68c10;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00672990 is not defined in a unit yet.
void fn_00672990();

// FUNCTION: STARFLEETOP 0x00672980
void fn_00672980()
{
	atexit(fn_00672990);
}

// FUNCTION: STARFLEETOP 0x006729b0
tSysMemSurf g_00c68ba8;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006729d0 is not defined in a unit yet.
void fn_006729d0();

// FUNCTION: STARFLEETOP 0x006729c0
void fn_006729c0()
{
	atexit(fn_006729d0);
}
