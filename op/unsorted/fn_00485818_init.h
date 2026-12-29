//	fn_00485818_init.h: the out-of-line tree _Init at 0x00485818, one definition for every unit.

#ifndef fn_00485818_init_h
#define fn_00485818_init_h 1

#include <map>
#include <string>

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
// MATCH-ONLY: written as an inline specialization, so that every unit that needs one emits this copy.
// unsorted/fn_00485000.cpp holds the claim.
// FUNCTION: STARFLEETOP 0x00485818
template<> inline void std::_Tree<std::string, std::pair<const std::string, float>, std::map<std::string, float>::_Kfn, std::less<std::string>, std::allocator<float> >::_Init()
{
	fn_00485818_open* tree = (fn_00485818_open*)this;
	tree->_Nil = tree->_Buynode( 0, _Black );
	tree->_Isnil( tree->_Nil ) = true;
	tree->_Left( tree->_Nil ) = 0, tree->_Right( tree->_Nil ) = 0;
	tree->_Head = tree->_Buynode( tree->_Nil, _Red );
	tree->_Lmost() = tree->_Head, tree->_Rmost() = tree->_Head;
	tree->_Size = 0;
}

#endif	// fn_00485818_init_h
