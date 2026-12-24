// Unit:      unsorted/fn_0058F000.cpp
// Functions: 0x0058f068 to 0x0058f8ce, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include <map>
#include "Common/Thread/SingleAccessWrapper.h"

#include "unsorted/fn_0058f576_insert.h"







// The game's out-of-line copy of the library's tree insert (<xtree>), for wrapped objects by a number.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0058f068
template<> std::pair< std::_Tree< int, std::pair<const int, tSingleAccessWrapper<tObject_005391b0> >, std::map< int, tSingleAccessWrapper<tObject_005391b0>, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::_Kfn, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::iterator, bool > std::_Tree< int, std::pair<const int, tSingleAccessWrapper<tObject_005391b0> >, std::map< int, tSingleAccessWrapper<tObject_005391b0>, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::_Kfn, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::insert( const value_type & _V )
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
void fn_0058f068_use( std::map< int, tSingleAccessWrapper<tObject_005391b0>, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > > * tree, const std::map< int, tSingleAccessWrapper<tObject_005391b0>, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::value_type & value )
{
	tree->insert( value );
}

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

#include <set>
#include "unsorted/fn_0058ef73_elem.h"
























#include "unsorted/fn_004859f4_tree.h"
#include "unsorted/fn_0055dd78_erase.h"

// MATCH-ONLY: the erase below increments its iterator through the folded _Inc at 0x00485d0b.
struct fn_0058f103_iterator : public fn_0058ef73_tree::iterator
{
	fn_0058f103_iterator operator++(int)
		{fn_0058f103_iterator tmp = *this; ((fn_00485d0b_tree::iterator*)this)->_Inc(); return tmp; }
};

// MATCH-ONLY: the rotations are named on the stand-in tree of unsorted/fn_004859f4_tree.h.
#define fn_00556fd0 ((fn_004859f4_tree*)this)->fn_00556fd0
#define fn_00558526 ((fn_004859f4_tree*)this)->fn_00558526

// The library's single-element erase of the same tree, written as 0x0055dd78.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0058f103
template<> fn_0058ef73_tree::iterator fn_0058ef73_tree::erase( iterator _P )
{
	FN_0055DD78_ERASE_BODY( fn_004859f4_node, ((fn_0058f103_iterator&)_P), _Mynode(),
		((fn_004859f4_node*)_Head), ((fn_004859f4_node*)_Nil), _Size, 0x28,
		( (fn_0058efc2_value*)( (char*)y + 0xc ) )->~fn_0058efc2_value() )
}

#undef fn_00556fd0
#undef fn_00558526

#include <vector>

// HYPOTHESIS: the element of the vector whose push_back is 0x0058efb1; one word, by the stride.
struct fn_0058f3a6_element
{
	int field_00;
};

// The library's vector::insert( iterator, size_type, const T& ), as 0x005af7d1.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x0058f3a6
template<> void std::vector<fn_0058f3a6_element>::insert( iterator _P, size_type _M, const fn_0058f3a6_element& _X )
{
	if (_End - _Last < _M)
	{
		size_type _N = size() + (_M < size() ? size() : _M);
		iterator _S = allocator.allocate(_N, (void *)0);
		iterator _Q = _Ucopy(_First, _P, _S);
		_Ufill(_Q, _M, _X);
		_Ucopy(_P, _Last, _Q + _M);
		_Destroy(_First, _Last);
		allocator.deallocate(_First, _End - _First);
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if (_Last - _P < _M)
	{
		_Ucopy(_P, _Last, _P + _M);
		_Ufill(_Last, _M - (_Last - _P), _X);
		fill(_P, _Last, _X);
		_Last += _M;
	}
	else if (0 < _M)
	{
		_Ucopy(_Last - _M, _Last, _Last);
		copy_backward(_P, _Last - _M, _Last);
		fill(_P, _P + _M, _X);
		_Last += _M;
	}
}

// MATCH-ONLY: never called; makes VC6 emit the insert above out of line.
void fn_0058f3a6_use( std::vector<fn_0058f3a6_element> * elements, const fn_0058f3a6_element& value )
{
	elements->insert( elements->end(), 1, value );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
struct fn_0058ef73_open : public fn_0058ef73_tree
{
	void fn_0058f36e_use();
};

void fn_0058ef73_open::fn_0058f36e_use()
{
	_Erase( _Root() );
}

// The node insert (0x0058f576) is in unsorted/fn_0058f576_insert.h; empty lines keep the line numbers.

#include "unsorted/tShipYard.h"
#include "unsorted/tAccessPointer_0060422e.h"

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0042C000.cpp does.
template<> inline tAccessPointer<std::vector<int>, tSingleAccessWrapper<std::vector<int> > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// The SDK's copy constructor of the wrapper: a new object, assigned under both locks.
// HYPOTHESIS: the object is a tShipYard, by the constructor called; the wrapper's Delete
// (0x005ff84a) is claimed for tObject_005391b0.
// MATCH-ONLY: the exe folds Lock (0x0042c709) and operator* (0x00604259); the casts name each by
// its one symbol.
// FUNCTION: STARFLEETOP 0x0058f6ba
template<> tSingleAccessWrapper<tObject_005391b0>::tSingleAccessWrapper( const tSingleAccessWrapper<tObject_005391b0>& copy )
	: fpPointer( NULL )
{
	if( copy.IsValid() )
	{
		SetPointer( (tObject_005391b0*)new tShipYard );
		(tShipYard&)*(tAccessPointer< int, int >&)( (tSingleAccessWrapper< std::vector< int > >&)*this ).Lock() =
			(tShipYard&)*(tAccessPointer< int, int >&)( (tSingleAccessWrapper< std::vector< int > >&)copy ).Lock();
	}
}




















































// HYPOTHESIS: the destructor of a wrapped tObject_005391b0, by its body (that instance's Delete,
// then the tOptex at +4); the table does not name the class.
class fn_0058f797_Object
{
public:
	void*	field_00;
	tOptex	field_04;
	~fn_0058f797_Object();
};

// FUNCTION: STARFLEETOP 0x0058f797
fn_0058f797_Object::~fn_0058f797_Object()
{
	reinterpret_cast<tSingleAccessWrapper<tObject_005391b0>*>(this)->Delete();
}

// MATCH-ONLY: the casts below name the folded Done (0x005f4352) by its one symbol, declared in
// unsorted/tAccessPointer_0060422e.h; empty lines keep the line numbers.
#include "unsorted/tAccessPointer_0060422e.h"





// HYPOTHESIS: an out-of-line copy of the SDK's tAccessPointer destructor, by its body (Done at
// 0x005f4352, then the tOptex at +0); the instantiation is not identified.
class tAccessPointer_0058f7c6
{
public:
	tOptex	field_00;
	~tAccessPointer_0058f7c6();
};

// FUNCTION: STARFLEETOP 0x0058f7c6
tAccessPointer_0058f7c6::~tAccessPointer_0058f7c6()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

#include <new>

// HYPOTHESIS: the library's construct helper held out of line for the value of the tree of
// 0x0058f068; the placement new and its null test are the library's.
// FUNCTION: STARFLEETOP 0x0058f7f1
void fn_0058f7f1( std::pair<const int, tSingleAccessWrapper<tObject_005391b0> > *p, const std::pair<const int, tSingleAccessWrapper<tObject_005391b0> > &v )
{
	new ( (void *)p ) std::pair<const int, tSingleAccessWrapper<tObject_005391b0> >( v );
}

// The SDK's tSingleAccessWrapper::IsValid, one folded copy for every instantiation.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x0058f829
template<> bool tSingleAccessWrapper<tObject_005391b0>::IsValid() const
{
	bool valid = false;

	fPointerOptex.Enter();
	if( fpPointer )
		valid = true;
	fPointerOptex.Leave();

	return valid;
}

// HYPOTHESIS: one more such copy, by the same body; the instantiation is not identified.
class tAccessPointer_0058f84d
{
public:
	tOptex	field_00;
	~tAccessPointer_0058f84d();
};

// FUNCTION: STARFLEETOP 0x0058f84d
tAccessPointer_0058f84d::~tAccessPointer_0058f84d()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058f8b6
void fn_0058f8b6()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058f8c2
void fn_0058f8c2()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058f8ce
void fn_0058f8ce()
{
	atexit(fn_004bd431);
}
