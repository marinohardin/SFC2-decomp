// Unit:      unsorted/fn_00485000.cpp
// Functions: 0x0048565e to 0x00485df3, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

#include <map>
#include <string>

#include "unsorted/tState_SupplyDock.h"

// HYPOTHESIS: declared free, as the symbol table has it; 0x0048575c reads this from ecx.
void fn_0048575c();

// Defined below.
template<> void std::_Tree<std::string, std::pair<const std::string, double>, std::map<std::string, double>::_Kfn, std::less<std::string>, std::allocator<double> >::_Init();
template<> void std::_Tree<std::string, std::pair<const std::string, float>, std::map<std::string, float>::_Kfn, std::less<std::string>, std::allocator<float> >::_Init();

namespace tState_Namespace_SupplyDock
{

// FUNCTION: STARFLEETOP 0x0048565e
void tState_SupplyDock::fn_0048565e()
{
	if (!m_0c)
	{
		m_7c = 0;
		((tSingleAccessWrapper<std::map<std::string, double> > *)&m_80)->SetPointer(new std::map<std::string, double>);
		((tSingleAccessWrapper<std::map<std::string, float> > *)&m_98)->SetPointer(new std::map<std::string, float>);
		m_78 = 0;
		m_0c = true;
	}
	m_10 = new tSupplyDockShipInfo *[3];
	for (int i = 0; i < 3; i++)
		m_10[i] = 0;
	fn_0048573d();
}

// FUNCTION: STARFLEETOP 0x0048573d
void tState_SupplyDock::fn_0048573d()
{
	fn_0048575c();
	for (int i = 0; i < 3; i++)
		m_10[i] = 0;
	m_7c = 0;
}

}

// HYPOTHESIS: the type of this global is unknown.
extern char g_00915668;

// HYPOTHESIS: the owner is unknown; the function answers the address of the global g_00915668.
// FUNCTION: STARFLEETOP 0x004857c2
char *fn_004857c2()
{
	return &g_00915668;
}

#include <map>
#include <string>

#include "Common/Thread/SingleAccessWrapper.h"

template<> void tSingleAccessWrapper<std::map<std::string, double> >::Delete();
template<> void tSingleAccessWrapper<std::map<std::string, float> >::Delete();

// MATCH-ONLY: the SDK's inline tOptex destructor restated with throw(), as in
// unsorted/fn_004D2000.cpp: the original sets no unwind state after calling it.
inline tOptex::~tOptex() throw() { if (fUse != tThreadState::kIgnoreThreadObject) { if (fUseCriticalSections && fpSharedInfo != NULL) ::DeleteCriticalSection(&fpSharedInfo->fCriticalSection); if (fEvent != NULL) ::CloseHandle(fEvent); if (fFileMapping == NULL) { delete fpSharedInfo; } else { ::UnmapViewOfFile(fpSharedInfo); ::CloseHandle(fFileMapping); } } }

// The library's tree _Init (<xtree>) for std::map<std::string, double>.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x004857c8
template<> void std::_Tree<std::string, std::pair<const std::string, double>, std::map<std::string, double>::_Kfn, std::less<std::string>, std::allocator<double> >::_Init()
{
	_Nil = _Buynode( 0, _Black );
	_Isnil( _Nil ) = true;
	_Left( _Nil ) = 0, _Right( _Nil ) = 0;
	_Head = _Buynode( _Nil, _Red );
	_Lmost() = _Head, _Rmost() = _Head;
	_Size = 0;
}

// MATCH-ONLY: never called; the map's constructor makes VC6 emit the specialization above.
void fn_004857c8_user()
{
	std::map<std::string, double> values;
}

#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_00486000_value.h"

// MATCH-ONLY: opens the protected node members of the tree of std::map<nDatabase::tID,
// fn_00486000_value> to the _Init below.
typedef std::map<nDatabase::tID, fn_00486000_value>::_Imp fn_00485818_tree;
struct fn_00485818_open : public fn_00485818_tree
{
	using fn_00485818_tree::_Buynode;
	using fn_00485818_tree::_Isnil;
	using fn_00485818_tree::_Left;
	using fn_00485818_tree::_Right;
	using fn_00485818_tree::_Lmost;
	using fn_00485818_tree::_Rmost;
	using fn_00485818_tree::_Nil;
	using fn_00485818_tree::_Head;
	using fn_00485818_tree::_Size;
};

// The library's tree _Init (<xtree>), under the name the symbol table gives it.
// HYPOTHESIS: the tree is that of std::map<nDatabase::tID, fn_00486000_value>: the original's nodes
// are 0x80 bytes with the colour at +0x78, as the ones 0x00485df3 erases; a float's are smaller.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00485818
template<> void std::_Tree<std::string, std::pair<const std::string, float>, std::map<std::string, float>::_Kfn, std::less<std::string>, std::allocator<float> >::_Init()
{
	fn_00485818_open* tree = (fn_00485818_open*)this;
	tree->_Nil = tree->_Buynode( 0, _Black );
	tree->_Isnil( tree->_Nil ) = true;
	tree->_Left( tree->_Nil ) = 0, tree->_Right( tree->_Nil ) = 0;
	tree->_Head = tree->_Buynode( tree->_Nil, _Red );
	tree->_Lmost() = tree->_Head, tree->_Rmost() = tree->_Head;
	tree->_Size = 0;
}

// MATCH-ONLY: never called; the map's constructor makes VC6 emit the specialization above.
void fn_00485818_user()
{
	std::map<std::string, float> values;
}

// The game's out-of-line copies of the SDK's tSingleAccessWrapper destructor for those two maps.
// MATCH-ONLY: written as specializations so the bodies sit in this unit.
// FUNCTION: STARFLEETOP 0x0048586d
template<> tSingleAccessWrapper<std::map<std::string, double> >::~tSingleAccessWrapper()
{
	Delete();
}

#include "unsorted/fn_0048589c_Lock.h"











// FUNCTION: STARFLEETOP 0x0048589c
fn_0048589c_Lock::fn_0048589c_Lock()
	: m00( 0 ), m04( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() )
{
}

// FUNCTION: STARFLEETOP 0x004858c4
template<> tSingleAccessWrapper<std::map<std::string, float> >::~tSingleAccessWrapper()
{
	Delete();
}

#include <map>
#include <string>
#include <utility>

#include "unsorted/fn_004859f4_tree.h"
#include "unsorted/fn_00486000_value.h"
#include "unsorted/tHexPoint.h"

#include "Common/Thread/SingleAccessWrapper.h"

// The game's out-of-line copies of the SDK's Delete, for a wrapped std::map<std::string, double> and
// std::map<std::string, float> (their _Tree destructors are 0x004859bc and 0x00485d47).
// MATCH-ONLY: written as specializations so the bodies sit in this unit; with inline expansion off,
// the map's destructor is called, as the original calls it. Depth 1 expands delete itself but not
// the destructor under it.
#pragma inline_depth(1)
// FUNCTION: STARFLEETOP 0x004858f3
template<> void tSingleAccessWrapper<std::map<std::string, double> >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer )
	{
		delete fpPointer;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

// FUNCTION: STARFLEETOP 0x00485924
template<> void tSingleAccessWrapper<std::map<std::string, float> >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer )
	{
		delete fpPointer;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}
#pragma inline_depth()

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00485993
void fn_00485993()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0048599f
void fn_0048599f()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x004859ab
void fn_004859ab()
{
	atexit(fn_004bd431);
}

#include "unsorted/fn_004859f4_tree.h"

// MATCH-ONLY: never called; makes VC6 emit the tree's destructor
// (unsorted/fn_004859f4_tree.h) out of line.
typedef std::map<std::string, double>::_Imp fn_004859bc_type;
#pragma inline_depth(0)
void fn_004859bc_use( fn_004859bc_type* tree )
{
	tree->fn_004859bc_type::~fn_004859bc_type();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x004859f4
fn_004859f4_tree::iterator fn_004859f4_tree::fn_004859f4(iterator first, iterator last)
{
	if (m_size == 0 || first.m_node != m_head->left || last.m_node != m_head)
	{
		while (first != last)
			fn_00485a68(first++);
		return first;
	}
	else
	{
		fn_00485cd3(m_head->parent);
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return begin();
	}
}

#include "unsorted/fn_00485d3d_value.h"

#include "unsorted/fn_0055dd78_erase.h"

// HYPOTHESIS: that tree's single-element erase, as 0x0055dd78.
// FUNCTION: STARFLEETOP 0x00485a68
fn_004859f4_tree::iterator fn_004859f4_tree::fn_00485a68(iterator where)
{
	FN_0055DD78_ERASE_BODY( fn_004859f4_node, where, m_node, m_head, m_nil, m_size, 0x28,
		( (fn_00485d3d_value*)( (char*)y + 0x10 ) )->~fn_00485d3d_value() )
}

// HYPOTHESIS: the subtree erase of the tree of 0x004859f4; the value sits after the links.
// FUNCTION: STARFLEETOP 0x00485cd3
void fn_004859f4_tree::fn_00485cd3(fn_004859f4_node* n)
{
	for (fn_004859f4_node* y = n; y != m_nil; n = y)
	{
		fn_00485cd3(y->right);
		y = y->left;
		// HYPOTHESIS: four bytes of the node's value precede the member destroyed here.
		((fn_00485d3d_value*)((char*)n + 0x10))->~fn_00485d3d_value();
		operator delete(n);
	}
}

#include "unsorted/fn_00485d7f_tree.h"

// The library's iterator increment (<xtree>) of std::map<std::pair<int, int>, tHexPoint>.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00485d0b
template<> void fn_00485d0b_tree::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}



































// MATCH-ONLY: never called; makes VC6 emit the tree's destructor
// (unsorted/fn_00485d7f_tree.h) out of line.
typedef std::map<std::string, float>::_Imp fn_00485d47_type;
#pragma inline_depth(0)
void fn_00485d47_use( fn_00485d47_type* tree )
{
	tree->fn_00485d47_type::~fn_00485d47_type();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00485d7f
fn_00485d7f_tree::iterator fn_00485d7f_tree::fn_00485d7f(iterator first, iterator last)
{
	if (m_size == 0 || first.m_node != m_head->left || last.m_node != m_head)
	{
		while (first != last)
			fn_00485df3(first++);
		return first;
	}
	else
	{
		((fn_00485d7f_open*)this)->fn_Erase(m_head->parent);
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return begin();
	}
}

// The node's value, destroyed by 0x004860c8 (unsorted/fn_00486000.cpp).
typedef std::pair<const nDatabase::tID, fn_00486000_value> fn_00485df3_value;

// HYPOTHESIS: that tree's single-element erase, as 0x0055dd78.
// FUNCTION: STARFLEETOP 0x00485df3
fn_00485d7f_tree::iterator fn_00485d7f_tree::fn_00485df3(iterator where)
{
	FN_0055DD78_ERASE_BODY( fn_004859f4_node, where, m_node, m_head, m_nil, m_size, 0x78,
		( (fn_00485df3_value*)( (char*)y + 0x10 ) )->~fn_00485df3_value() )
}
