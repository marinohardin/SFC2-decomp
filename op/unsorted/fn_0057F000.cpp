// Unit:      unsorted/fn_0057F000.cpp
// Functions: 0x0057f4de to 0x0057fa11, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include <map>

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets no unwind state before calling it.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store
// (as in unsorted/fn_005C8700.cpp).
// HYPOTHESIS: it belongs in Common/Thread/Optex.h, shared by the units, once they can move.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// HYPOTHESIS: swaps the three pointers of two vectors (std::vector's swap); the element type and
// the class are not known.
class fn_0057f820_vector
{
public:
	void fn_0057f820( fn_0057f820_vector& other );

	char	m00[0x4];
	char*	m04_first;
	char*	m08_last;
	char*	m0c_end;
};

// FUNCTION: STARFLEETOP 0x0057f820
void fn_0057f820_vector::fn_0057f820( fn_0057f820_vector& other )
{
	std::swap( m04_first, other.m04_first );
	std::swap( m08_last, other.m08_last );
	std::swap( m0c_end, other.m0c_end );
}

// HYPOTHESIS: the operator[] of a map with a float value, whose tree insert is folded with the
// one of the map of int to long (0x0057f946); the key type is not known.
class fn_0057f84d_map
{
public:
	float& fn_0057f84d( const int& key );
};

// MATCH-ONLY: declares the specialization of the tree insert (0x0057f946, below) before its use.
template<> std::_Tree<int, std::pair<const int, long>, std::map<int, long>::_Kfn, std::less<int>, std::allocator<long> >::_Pairib std::_Tree<int, std::pair<const int, long>, std::map<int, long>::_Kfn, std::less<int>, std::allocator<long> >::insert( const value_type& _V );

// FUNCTION: STARFLEETOP 0x0057f84d
float& fn_0057f84d_map::fn_0057f84d( const int& key )
{
	typedef std::_Tree<int, std::pair<const int, long>, std::map<int, long>::_Kfn, std::less<int>, std::allocator<long> > tree_type;
	std::pair<const int, float> value( key, float() );
	tree_type::_Pairib result = ((tree_type*)this)->insert( *(const tree_type::value_type*)&value );
	return *(float*)&(*result.first).second;
}

// HYPOTHESIS: a balanced tree laid out like fn_005bc161_tree (unsorted/fn_005BC000.cpp): a head
// node at +0x04, the nil node at +0x08 and the size at +0x10; this is its erase(first, last).
struct fn_0057f8d2_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
	};
	class iterator
	{
	public:
		iterator() {}
		iterator(node *_P) : _Ptr(_P) {}
		// HYPOTHESIS: the iterator's increment.
		iterator &fn_0052e144();
		iterator operator++(int) { iterator _Tmp = *this; fn_0052e144(); return (_Tmp); }
		bool operator==(const iterator &_X) const { return (_Ptr == _X._Ptr); }
		bool operator!=(const iterator &_X) const { return (!(*this == _X)); }
		node *_Ptr;
	};

	char m00[0x4];
	node *_Head;
	node *_Nil;
	char m0c[0x4];
	unsigned int _Size;

	iterator begin() { return (iterator(_Head->_Left)); }
	iterator end() { return (iterator(_Head)); }
	unsigned int size() const { return (_Size); }
	// HYPOTHESIS: erase(iterator).
	iterator fn_0060ac82(iterator _P);
	// HYPOTHESIS: _Erase(node).
	void fn_0057f9e1(node *_X);
	iterator fn_0057f8d2(iterator _F, iterator _L);
	// HYPOTHESIS: the destructor, as std::_Tree's.
	~fn_0057f8d2_tree();
};

// FUNCTION: STARFLEETOP 0x0057f877
fn_0057f8d2_tree::~fn_0057f8d2_tree()
{
	fn_0057f8d2(begin(), end());
	::operator delete(_Head);
	_Head = 0, _Size = 0;
	::operator delete(_Nil);
	_Nil = 0;
}

// MATCH-ONLY: the node insert is specialised in unsorted/tPanelMgr__tClearOnNextClickScene.cpp.
#include "unsorted/fn_0060b19d_insert.h"

// The library's map insert (<map>).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0057f8af
template<> std::map<int, long>::_Pairib std::map<int, long>::insert( const value_type& _X )
{
	_Imp::_Pairib _Ans = _Tr.insert( _X );
	return (_Pairib( _Ans.first, _Ans.second ));
}

// FUNCTION: STARFLEETOP 0x0057f8d2
fn_0057f8d2_tree::iterator fn_0057f8d2_tree::fn_0057f8d2(iterator _F, iterator _L)
{
	if (size() == 0 || _F != begin() || _L != end())
		{while (_F != _L)
			fn_0060ac82(_F++);
		return (_F); }
	else
		{fn_0057f9e1(_Head->_Parent);
		_Head->_Parent = _Nil, _Size = 0;
		_Head->_Left = _Head, _Head->_Right = _Head;
		return (begin()); }
}

// The game's out-of-line copy of the library's tree insert (<xtree>).
// HYPOTHESIS: a map of int to long, as its callers 0x005bbf50 and 0x005e9402 are written; the
// original compares the keys signed.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0057f946
template<> std::_Tree<int, std::pair<const int, long>, std::map<int, long>::_Kfn, std::less<int>, std::allocator<long> >::_Pairib std::_Tree<int, std::pair<const int, long>, std::map<int, long>::_Kfn, std::less<int>, std::allocator<long> >::insert( const value_type& _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
		{_Y = _X;
		_Ans = key_compare(_Kfn()(_V), _Key(_X));
		_X = _Ans ? _Left(_X) : _Right(_X); }
	if (_Multi)
		return (_Pairib(_Insert(_X, _Y, _V), true));
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(_Insert(_X, _Y, _V), true));
	else
		--_P;
	if (key_compare(_Key(_P._Mynode()), _Kfn()(_V)))
		return (_Pairib(_Insert(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_0057f946_use( std::map<int, long>* tree, const std::map<int, long>::value_type& value )
{
	tree->insert( value );
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit map's insert (0x0057f8af).
#pragma inline_depth(0)
void fn_0057f8af_use( std::map<int, long>* tree, const std::map<int, long>::value_type& value )
{
	tree->insert( value );
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x0057f9e1
void fn_0057f8d2_tree::fn_0057f9e1(node *_X)
{
	for (node *_Y = _X; _Y != _Nil; _X = _Y)
		{fn_0057f9e1(_Y->_Right);
		_Y = _Y->_Left;
		::operator delete(_X); }
}

// MATCH-ONLY: the cast below names the folded Done (0x005f4352) by its one symbol, declared in
// unsorted/tAccessPointer_0060422e.h; empty lines keep the line numbers.
#include "unsorted/tAccessPointer_0060422e.h"





// HYPOTHESIS: an out-of-line copy of the SDK's tAccessPointer destructor, by its body (Done at
// 0x005f4352, then the tOptex at +0); the instantiation is not identified.
class tAccessPointer_0057fa11
{
public:
	tOptex	field_00;
	~tAccessPointer_0057fa11();
};

// FUNCTION: STARFLEETOP 0x0057fa11
tAccessPointer_0057fa11::~tAccessPointer_0057fa11()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}
