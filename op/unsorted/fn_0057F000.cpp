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
};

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
// HYPOTHESIS: the original compares the keys signed, although the tree is named for
// unsigned long keys; the casts give that comparison.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0057f946
template<> std::pair< std::_Tree< unsigned long, std::pair<const unsigned long, unsigned long >, std::map< unsigned long, unsigned long, std::less<unsigned long>, std::allocator< unsigned long > >::_Kfn, std::less<unsigned long>, std::allocator< unsigned long > >::iterator, bool > std::_Tree< unsigned long, std::pair<const unsigned long, unsigned long >, std::map< unsigned long, unsigned long, std::less<unsigned long>, std::allocator< unsigned long > >::_Kfn, std::less<unsigned long>, std::allocator< unsigned long > >::insert( const value_type & _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
		{_Y = _X;
		_Ans = (long)_Kfn()(_V) < (long)_Key(_X);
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
	if ((long)_Key(_P._Mynode()) < (long)_Kfn()(_V))
		return (_Pairib(_Insert(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_0057f946_use( std::map< unsigned long, unsigned long, std::less<unsigned long>, std::allocator< unsigned long > > * tree, const std::map< unsigned long, unsigned long, std::less<unsigned long>, std::allocator< unsigned long > >::value_type & value )
{
	tree->insert( value );
}

// MATCH-ONLY: the cast below names the folded Done (0x005f4352) by its one symbol, declared as in
// unsorted/tMetaClientPlayerListPanel__tRemoveItem.cpp.
class tAccessPointer_0060422e
{
public:
	void Done();
};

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
