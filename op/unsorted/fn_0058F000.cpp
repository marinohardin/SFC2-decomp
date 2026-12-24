// Unit:      unsorted/fn_0058F000.cpp
// Functions: 0x0058f068 to 0x0058f8ce, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include <map>
#include "Common/Thread/SingleAccessWrapper.h"

// HYPOTHESIS: tObject_005391b0 is declared only inside unsorted/tClientCharacter.cpp; it is
// forward-declared here rather than declared a second time.
class tObject_005391b0;

// The tree's node insert (0x0058f576) and its construct helper (0x0058f7f1) are defined below.
template<> std::_Tree< int, std::pair<const int, tSingleAccessWrapper<tObject_005391b0> >, std::map< int, tSingleAccessWrapper<tObject_005391b0>, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::_Kfn, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::iterator std::_Tree< int, std::pair<const int, tSingleAccessWrapper<tObject_005391b0> >, std::map< int, tSingleAccessWrapper<tObject_005391b0>, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::_Kfn, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::_Insert( _Nodeptr _X, _Nodeptr _Y, const _Ty& _V );
void fn_0058f7f1( std::pair<const int, tSingleAccessWrapper<tObject_005391b0> > *p, const std::pair<const int, tSingleAccessWrapper<tObject_005391b0> > &v );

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

typedef std::_Tree<fn_0058ef73_elem, fn_0058ef73_elem, std::set<fn_0058ef73_elem>::_Kfn, std::less<fn_0058ef73_elem>, std::allocator<fn_0058ef73_elem> > fn_0058ef73_tree;

// HYPOTHESIS: the node's value is destroyed by 0x0058efc2; the class it belongs to is unknown.
class fn_0058efc2_value
{
public:
	~fn_0058efc2_value();
};

// The subtree erase of the tree of unsorted/fn_0058E2B1.cpp.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0058f36e
template<> void fn_0058ef73_tree::_Erase( _Nodeptr _X )
{
	for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
	{
		_Erase( _Right( _Y ) );
		_Y = _Left( _Y );
		( (fn_0058efc2_value*)&_Value( _X ) )->~fn_0058efc2_value();
		_Freenode( _X );
	}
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

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0058f576
template<> std::_Tree< int, std::pair<const int, tSingleAccessWrapper<tObject_005391b0> >, std::map< int, tSingleAccessWrapper<tObject_005391b0>, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::_Kfn, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::iterator std::_Tree< int, std::pair<const int, tSingleAccessWrapper<tObject_005391b0> >, std::map< int, tSingleAccessWrapper<tObject_005391b0>, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::_Kfn, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::_Insert( _Nodeptr _X, _Nodeptr _Y, const _Ty& _V )
{
	// MATCH-ONLY: the original's library built the node itself: colour byte at +0x28, nil flag at
	// +0x29, a per-instance nil node at +0x8 and the size at +0x10.
	_Nodeptr _Z = (_Nodeptr)allocator._Charalloc( 1 * sizeof ( _Node ) );
	*( (char*)_Z + 0x28 ) = 0;
	*( (char*)_Z + 0x29 ) = 0;
	_Parent( _Z ) = _Y;
	_Left( _Z ) = *(_Nodeptr*)( (char*)this + 8 );
	_Right( _Z ) = *(_Nodeptr*)( (char*)this + 8 );
	fn_0058f7f1( &_Value( _Z ), _V );
	++*(size_type*)( (char*)this + 0x10 );
	if ( _Y == _Head || _X != *(_Nodeptr*)( (char*)this + 8 ) || key_compare( _Kfn()( _V ), _Key( _Y ) ) )
	{
		_Left( _Y ) = _Z;
		if ( _Y == _Head )
		{
			_Root() = _Z;
			_Rmost() = _Z;
		}
		else if ( _Y == _Lmost() )
			_Lmost() = _Z;
	}
	else
	{
		_Right( _Y ) = _Z;
		if ( _Y == _Rmost() )
			_Rmost() = _Z;
	}
	for ( _X = _Z; _X != _Root() && *( (char*)_Parent( _X ) + 0x28 ) == 0; )
		if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
		{
			_Y = _Right( _Parent( _Parent( _X ) ) );
			if ( *( (char*)_Y + 0x28 ) == 0 )
			{
				*( (char*)_Parent( _X ) + 0x28 ) = 1;
				*( (char*)_Y + 0x28 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x28 ) = 0;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Right( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Lrotate( _X );
				}
				*( (char*)_Parent( _X ) + 0x28 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x28 ) = 0;
				_Rrotate( _Parent( _Parent( _X ) ) );
			}
		}
		else
		{
			_Y = _Left( _Parent( _Parent( _X ) ) );
			if ( *( (char*)_Y + 0x28 ) == 0 )
			{
				*( (char*)_Parent( _X ) + 0x28 ) = 1;
				*( (char*)_Y + 0x28 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x28 ) = 0;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Left( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Rrotate( _X );
				}
				*( (char*)_Parent( _X ) + 0x28 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x28 ) = 0;
				_Lrotate( _Parent( _Parent( _X ) ) );
			}
		}
	*( (char*)_Root() + 0x28 ) = 1;
	return ( iterator( _Z ) );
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
