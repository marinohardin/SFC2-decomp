#include "Common/AutoPtr.h"
#include "unsorted/tSFCFileDatabaseMgr.h"
#include "unsorted/tPanelMgr.h"

// The factory at 0x00576475 passes its tSFCFileDatabaseMgr owner to this shared assignment.
#include "unsorted/tDropListData.h"

// MATCH-ONLY: the member's constructor (out of line at 0x004bcd69) is expanded here.
inline fn_004bcd69_class::fn_004bcd69_class()
	: field_0( 1 ), field_4( 0x19 ), field_10( 0 )
{
}

#include "unsorted/tPanelMgr__tClearOnNextClickScene.h"

void fn_004d3306( long arg1 );

// FUNCTION: STARFLEETOP 0x0060a7ce
tPanelMgr::tClearOnNextClickScene::tClearOnNextClickScene( const std::string& name )
	: field_04( name )
{
}

// FUNCTION: STARFLEETOP 0x0060a80b
int tPanelMgr::tClearOnNextClickScene::vfunction1()
{
	// MATCH-ONLY: the original uses the byte 0x004d3306 leaves in al, so it returns a value there;
	// its claimed definition returns void, and the cast keeps that symbol.
	return ( (bool (*)( long ))fn_004d3306 )( (long)fn_0060a827().c_str() );
}

// FUNCTION: STARFLEETOP 0x0060a827
const std::string& tPanelMgr::tClearOnNextClickScene::fn_0060a827() const
{
	return field_04;
}

// FUNCTION: STARFLEETOP 0x0060a82b
tValue<tListData>::tValue()
	: m18()
{
}

// MATCH-ONLY: 0x0060a84f is the folded SDK assignment. VC6 omits it when no code takes its address.
namespace std
{
// FUNCTION: STARFLEETOP 0x0060a84f
template<> auto_ptr<tSFCFileDatabaseMgr>& auto_ptr<tSFCFileDatabaseMgr>::operator=( const auto_ptr<tSFCFileDatabaseMgr>& other )
{
    if( _Ptr != other.get() )
    {
        if( _Owns )
            delete _Ptr;
        _Owns = other._Owns;
        _Ptr = other.release();
    }
    else if( other._Owns )
    {
        _Owns = true;
        other.release();
    }
    return *this;
}
}

// MATCH-ONLY: taking the address forces out-of-line emission of 0x0060a84f.
typedef std::auto_ptr<tSFCFileDatabaseMgr> tSFCFileDatabaseOwner;
tSFCFileDatabaseOwner& (tSFCFileDatabaseOwner::*fn_autoPtrAssignment())( const tSFCFileDatabaseOwner& )
{
    return &tSFCFileDatabaseOwner::operator=;
}

// HYPOTHESIS: the member at tPanelMgr +0x1b4 is the tree of 0x0060aa8d: its destructor calls that
// tree's range erase at 0x0060aa19.
// FUNCTION: STARFLEETOP 0x0060a8b8
c_tPanelMgr_1b4::~c_tPanelMgr_1b4()
{
	typedef std::map<unsigned long, int> tTreeMap;
	tTreeMap* tree = reinterpret_cast<tTreeMap*>(this);
	// MATCH-ONLY: the tree's destructor written out; ~map is called, not inlined, here. The head is
	// at +4, the nil node at +8 and the size at +0x10.
	tree->erase( tree->begin(), tree->end() );
	::operator delete( *(void**)&m_00[4] );
	*(void**)&m_00[4] = 0, *(int*)&m_00[0x10] = 0;
	::operator delete( *(void**)&m_00[8] );
	*(void**)&m_00[8] = 0;
}

#include "unsorted/tObject_00479331.h"

// HYPOTHESIS: the index operator of the container, the same shape as 0x0060a88f.
// FUNCTION: STARFLEETOP 0x0060a8f0
void *&fn_0060a8f0_container::fn_0060a8f0(const int &key)
{
	// MATCH-ONLY: the cast names the tree insert 0x0057f946 by its one declaration.
	fn_00479331_result r = reinterpret_cast<tObject_00479331*>(this)->fn_0057f946(fn_00479331_value(*(const long*)&key, long()));
	return *(void**)&(*r.first).second;
}

// The game's out-of-line copy of the library's tree destructor for the second tree; 0x0060aaa1 is its range erase.
// HYPOTHESIS: the tree's type is not known; a map of int to unsigned long stands in, as for 0x0060aaa1.
// FUNCTION: STARFLEETOP 0x0060a919
template<> std::_Tree<int, std::pair<const int, unsigned long>, std::map<int, unsigned long>::_Kfn, std::less<int>, std::allocator<unsigned long> >::~_Tree()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

// HYPOTHESIS: the index operator of the container, the same shape as 0x0060a88f.
// FUNCTION: STARFLEETOP 0x0060a951
void *&fn_0060a951_container::fn_0060a951(const int &key)
{
	// MATCH-ONLY: the cast names the tree insert 0x0057f946 by its one declaration.
	fn_00479331_result r = reinterpret_cast<tObject_00479331*>(this)->fn_0057f946(fn_00479331_value(*(const long*)&key, long()));
	return *(void**)&(*r.first).second;
}

// The game's out-of-line copy of the library's tree destructor for the third tree; 0x0060ab29 is its range erase.
// HYPOTHESIS: the tree's type is not known; a map of unsigned long to long stands in, as for 0x0060ab29.
// FUNCTION: STARFLEETOP 0x0060a97a
template<> std::_Tree<unsigned long, std::pair<const unsigned long, long>, std::map<unsigned long, long>::_Kfn, std::less<unsigned long>, std::allocator<long> >::~_Tree()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

#include "unsorted/nChat__tChannelSeed.h"

// HYPOTHESIS: the 20-byte elements are destroyed as nChat::tChannelSeed.
// MATCH-ONLY: the library's vector destructor written out; with automatic inlining off, the
// elements' destructor is called, as the original calls it.
#pragma auto_inline(off)
#pragma inline_depth(1)
// FUNCTION: STARFLEETOP 0x0060a9b2
fn_0060abb1_vector::~fn_0060abb1_vector()
{
	// MATCH-ONLY: VC6 takes the qualified destructor call only through an unqualified name.
	typedef nChat::tChannelSeed tChannelSeed;
	tChannelSeed* last = (tChannelSeed*)m_last;
	for (tChannelSeed* p = (tChannelSeed*)m_first; p != last; ++p)
		p->tChannelSeed::~tChannelSeed();
	::operator delete(m_first);
	m_first = 0, m_last = 0, m_end = 0;
}
#pragma inline_depth()
#pragma auto_inline()

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
#include "unsorted/fn_0060a9e5_owner.h"







// FUNCTION: STARFLEETOP 0x0060a9e5
int fn_0060a9e5_owner::fn_0060a9e5(int a1)
{
	return fn_0060af12(m_8, 1, a1);
}

#include <map>

// HYPOTHESIS: the four-byte pair types of the tree cleared at 0x0060aa8d.
// The index and destructor at 0x0060a88f and 0x0060a8b8 are adjacent, as for
// the next two maps, and the destructor calls that tree's range erase.
// MATCH-ONLY: the existing map instantiation emits the specialization here.
// FUNCTION: STARFLEETOP 0x0060a88f
template<> int& std::map<unsigned long, int>::operator[]( const unsigned long& _Kv )
{
	iterator _P = insert( value_type( _Kv, int() ) ).first;
	return ( ( *_P ).second );
}

// MATCH-ONLY: the tree insert (0x0057f946, unsorted/fn_0057F000.cpp) as a member of a class of its
// own: named as this tree's, VC6 would emit a copy of it here that compares the keys unsigned.
struct fn_0057f946_owner
{
	std::map<unsigned long, unsigned long>::_Imp::_Pairib fn_0057f946( const std::map<unsigned long, unsigned long>::value_type& _V );
};

// The game's out-of-line copy of the library's std::map insert, for a map of two 4-byte types.
// HYPOTHESIS: key and value are unsigned long; 0x0057f946, the tree insert, does not tell 4-byte types apart.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x005fb1c2.
// FUNCTION: STARFLEETOP 0x0060a9f6
template<> std::map<unsigned long, unsigned long>::_Pairib std::map<unsigned long, unsigned long>::insert( const value_type& _X )
{
	_Imp::_Pairib _Ans = ( (fn_0057f946_owner*)&_Tr )->fn_0057f946( _X );
	return ( _Pairib( _Ans.first, _Ans.second ) );
}

// HYPOTHESIS: the tree of 0x0060aa8d, which calls this on its full range.
// MATCH-ONLY: specialization for the out-of-line copy, as for 0x005fb1e5.
// FUNCTION: STARFLEETOP 0x0060aa19
template<> std::_Tree<unsigned long, std::pair<const unsigned long, int>, std::map<unsigned long, int>::_Kfn, std::less<unsigned long>, std::allocator<int> >::iterator std::_Tree<unsigned long, std::pair<const unsigned long, int>, std::map<unsigned long, int>::_Kfn, std::less<unsigned long>, std::allocator<int> >::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	_Erase( _Root() );
	_Root() = _Nil, _Size = 0;
	_Lmost() = _Head, _Rmost() = _Head;
	return ( begin() );
}

// The game's out-of-line copy of the library's tree clear; 0x0060aa19 is its range erase.
// HYPOTHESIS: the tree's type is not known; a map of unsigned long to int stands in.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x0060a9f6.
// FUNCTION: STARFLEETOP 0x0060aa8d
template<> void std::_Tree<unsigned long, std::pair<const unsigned long, int>, std::map<unsigned long, int>::_Kfn, std::less<unsigned long>, std::allocator<int> >::clear()
{
	erase( begin(), end() );
}

// HYPOTHESIS: the tree of 0x0060ab15, which calls this on its full range.
// MATCH-ONLY: specialization for the out-of-line copy, as for 0x005fb1e5.
// FUNCTION: STARFLEETOP 0x0060aaa1
template<> std::_Tree<int, std::pair<const int, unsigned long>, std::map<int, unsigned long>::_Kfn, std::less<int>, std::allocator<unsigned long> >::iterator std::_Tree<int, std::pair<const int, unsigned long>, std::map<int, unsigned long>::_Kfn, std::less<int>, std::allocator<unsigned long> >::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	_Erase( _Root() );
	_Root() = _Nil, _Size = 0;
	_Lmost() = _Head, _Rmost() = _Head;
	return ( begin() );
}

// The game's out-of-line copy of the library's tree clear for a second tree; 0x0060aaa1 is its range erase.
// HYPOTHESIS: the tree's type is not known; a map of int to unsigned long stands in.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x0060a9f6.
// FUNCTION: STARFLEETOP 0x0060ab15
template<> void std::_Tree<int, std::pair<const int, unsigned long>, std::map<int, unsigned long>::_Kfn, std::less<int>, std::allocator<unsigned long> >::clear()
{
	erase( begin(), end() );
}

// HYPOTHESIS: the tree of 0x0060ab9d, which calls this on its full range.
// MATCH-ONLY: specialization for the out-of-line copy, as for 0x005fb1e5.
// FUNCTION: STARFLEETOP 0x0060ab29
template<> std::_Tree<unsigned long, std::pair<const unsigned long, long>, std::map<unsigned long, long>::_Kfn, std::less<unsigned long>, std::allocator<long> >::iterator std::_Tree<unsigned long, std::pair<const unsigned long, long>, std::map<unsigned long, long>::_Kfn, std::less<unsigned long>, std::allocator<long> >::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	_Erase( _Root() );
	_Root() = _Nil, _Size = 0;
	_Lmost() = _Head, _Rmost() = _Head;
	return ( begin() );
}

// The game's out-of-line copy of the library's tree clear for a third tree; 0x0060ab29 is its range erase.
// HYPOTHESIS: the tree's type is not known; a map of unsigned long to long stands in.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x0060a9f6.
// FUNCTION: STARFLEETOP 0x0060ab9d
template<> void std::_Tree<unsigned long, std::pair<const unsigned long, long>, std::map<unsigned long, long>::_Kfn, std::less<unsigned long>, std::allocator<long> >::clear()
{
	erase( begin(), end() );
}

// HYPOTHESIS: the library's vector erase of a range, of the 20-byte elements, copied and destroyed as
// nChat::tChannelSeed.
// MATCH-ONLY: automatic inlining off, so the elements' destructor is called, as at 0x0060a9b2.
#pragma auto_inline(off)
// FUNCTION: STARFLEETOP 0x0060abb1
fn_0060b3b0_element *fn_0060abb1_vector::fn_0060abb1(fn_0060b3b0_element *first, fn_0060b3b0_element *last)
{
	typedef nChat::tChannelSeed tChannelSeed;
	tChannelSeed* dest = (tChannelSeed*)first;
	tChannelSeed* end = (tChannelSeed*)m_last;
	for (tChannelSeed* s = (tChannelSeed*)last; s != end; ++dest, ++s)
		*dest = *s;
	end = (tChannelSeed*)m_last;
	for (tChannelSeed* p = dest; p != end; ++p)
		p->tChannelSeed::~tChannelSeed();
	m_last = (fn_0060b3b0_element*)dest;
	return first;
}
#pragma auto_inline()

// HYPOTHESIS: the tree of 0x0060aa8d, by its range erase at 0x0060aa19.
// MATCH-ONLY: the original library kept the nil pointer per tree at +8, as in 0x005fb3af.
// FUNCTION: STARFLEETOP 0x0060ac22
template<> void std::_Tree<unsigned long, std::pair<const unsigned long, int>, std::map<unsigned long, int>::_Kfn, std::less<unsigned long>, std::allocator<int> >::_Erase( _Nodeptr _X )
{
	for ( _Nodeptr _Y = _X; _Y != *(_Nodeptr*)( (char*)this + 8 ); _X = _Y )
	{
		_Erase( _Right( _Y ) );
		_Y = _Left( _Y );
		_Destval( &_Value( _X ) );
		_Freenode( _X );
	}
}

// HYPOTHESIS: the tree of 0x0060ab15, by its range erase at 0x0060aaa1.
// MATCH-ONLY: the original library kept the nil pointer per tree at +8, as in 0x005fb3af.
// FUNCTION: STARFLEETOP 0x0060ac52
template<> void std::_Tree<int, std::pair<const int, unsigned long>, std::map<int, unsigned long>::_Kfn, std::less<int>, std::allocator<unsigned long> >::_Erase( _Nodeptr _X )
{
	for ( _Nodeptr _Y = _X; _Y != *(_Nodeptr*)( (char*)this + 8 ); _X = _Y )
	{
		_Erase( _Right( _Y ) );
		_Y = _Left( _Y );
		_Destval( &_Value( _X ) );
		_Freenode( _X );
	}
}

#include "unsorted/fn_00424ea9_map.h"
#include "unsorted/fn_0055dd78_erase.h"

// HYPOTHESIS: the library's single-element tree erase, as 0x0055dd78; every tree with an 8-byte
// value that needs no destroying shares it, and fn_00424ea9_map stands in for them.
// FUNCTION: STARFLEETOP 0x0060ac82
fn_00424ea9_map::iterator fn_00424ea9_map::fn_0060ac82( iterator it )
{
	FN_0055DD78_ERASE_BODY( node, it, fNode, fHead, fNil, fSize, 0x14, (void) 0 )
}

// HYPOTHESIS: the tree of 0x0060ab9d, by its range erase at 0x0060ab29.
// MATCH-ONLY: the original library kept the nil pointer per tree at +8, as in 0x005fb3af.
// FUNCTION: STARFLEETOP 0x0060aee2
template<> void std::_Tree<unsigned long, std::pair<const unsigned long, long>, std::map<unsigned long, long>::_Kfn, std::less<unsigned long>, std::allocator<long> >::_Erase( _Nodeptr _X )
{
	for ( _Nodeptr _Y = _X; _Y != *(_Nodeptr*)( (char*)this + 8 ); _X = _Y )
	{
		_Erase( _Right( _Y ) );
		_Y = _Left( _Y );
		_Destval( &_Value( _X ) );
		_Freenode( _X );
	}
}

void fn_0060b2e1( tPanelMgr::tClearOnNextClickScene* _P, const tPanelMgr::tClearOnNextClickScene& _V );

// HYPOTHESIS: the library's vector of tPanelMgr::tClearOnNextClickScene, the element 0x0060b2e1 copies.
// MATCH-ONLY: its helpers written out, because the library's own would name other symbols than
// 0x0060b2e1 and 0x005c8c2f, which the original calls.
struct fn_0060af12_vector
{
	typedef tPanelMgr::tClearOnNextClickScene tScene;
	typedef nChat::tChannelSeed tChannelSeed;

	static inline tScene* allocate( int _N )
	{
		if ( _N < 0 )
			_N = 0;
		return (tScene*)::operator new( (size_t)_N * sizeof( tScene ) );
	}
	static inline void assign( tScene& _P, const tScene& _V )
	{
		*(std::string*)( (char*)&_P + 4 ) = *(const std::string*)( (const char*)&_V + 4 );
	}
	static inline void destroy( tChannelSeed* _P ) { _P->tChannelSeed::~tChannelSeed(); }
	static inline void fill( tScene* _F, tScene* _L, const tScene& _X )
	{
		for ( ; _F != _L; ++_F )
			assign( *_F, _X );
	}
	static inline tScene* copy_backward( tScene* _F, tScene* _L, tScene* _X )
	{
		while ( _F != _L )
			assign( *--_X, *--_L );
		return _X;
	}
	inline size_t size() const { return _First == 0 ? 0 : _Last - _First; }
	inline void _Destroy( tScene* _F, tScene* _L )
	{
		for ( ; _F != _L; ++_F )
			destroy( (tChannelSeed*)_F );
	}
	inline tScene* _Ucopy( const tScene* _F, const tScene* _L, tScene* _P )
	{
		for ( ; _F != _L; ++_P, ++_F )
			fn_0060b2e1( _P, *_F );
		return _P;
	}
	inline void _Ufill( tScene* _F, size_t _N, const tScene& _X )
	{
		for ( ; 0 < _N; --_N, ++_F )
			fn_0060b2e1( _F, _X );
	}

	char m_00[4];
	tScene* _First;
	tScene* _Last;
	tScene* _End;
};

// HYPOTHESIS: the library's vector::insert( iterator, size_type, const T& ), which 0x0060a9e5 calls
// to push one element; it sets no result, though its caller's declaration has one.
// MATCH-ONLY: automatic inlining off, so the elements' destructor is called, as at 0x0060abb1.
#pragma warning( disable : 4716 )
#pragma auto_inline(off)
// FUNCTION: STARFLEETOP 0x0060af12
int fn_0060a9e5_owner::fn_0060af12( int where, int count, int value )
{
	typedef fn_0060af12_vector::tScene tScene;
	fn_0060af12_vector* v = (fn_0060af12_vector*)this;
	tScene* _P = (tScene*)where;
	size_t _M = (size_t)count;
	const tScene& _X = *(const tScene*)value;
	if ( v->_End - v->_Last < _M )
	{
		size_t _N = v->size() + ( _M < v->size() ? v->size() : _M );
		tScene* _S = fn_0060af12_vector::allocate( _N );
		tScene* _Q = v->_Ucopy( v->_First, _P, _S );
		v->_Ufill( _Q, _M, _X );
		v->_Ucopy( _P, v->_Last, _Q + _M );
		v->_Destroy( v->_First, v->_Last );
		::operator delete( v->_First );
		v->_End = _S + _N;
		v->_Last = _S + v->size() + _M;
		v->_First = _S;
	}
	else if ( v->_Last - _P < _M )
	{
		v->_Ucopy( _P, v->_Last, _P + _M );
		v->_Ufill( v->_Last, _M - ( v->_Last - _P ), _X );
		fn_0060af12_vector::fill( _P, v->_Last, _X );
		v->_Last += _M;
	}
	else if ( 0 < _M )
	{
		v->_Ucopy( v->_Last - _M, v->_Last, v->_Last );
		fn_0060af12_vector::copy_backward( _P, v->_Last - _M, v->_Last );
		fn_0060af12_vector::fill( _P, _P + _M, _X );
		v->_Last += _M;
	}
}
#pragma auto_inline()
#pragma warning( default : 4716 )

#include "unsorted/fn_0060b19d_insert.h"
// The node insert (0x0060b19d) is there; empty lines keep the line numbers.



















































































// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
struct fn_0060b19d_open : public std::_Tree<int, std::pair<const int, long>, std::map<int, long>::_Kfn, std::less<int>, std::allocator<long> >
{
	void fn_0060b19d_use( const value_type& value );
};

#pragma inline_depth(0)
void fn_0060b19d_open::fn_0060b19d_use( const value_type& value )
{
	_Insert( _Root(), _Root(), value );
}
#pragma inline_depth()

// The class is in unsorted/tPanelMgr__tClearOnNextClickScene.h; empty lines keep the line numbers.
#include "unsorted/tPanelMgr__tClearOnNextClickScene.h"





// HYPOTHESIS: the library's _Construct for that class.
// FUNCTION: STARFLEETOP 0x0060b2e1
void fn_0060b2e1( tPanelMgr::tClearOnNextClickScene* _P, const tPanelMgr::tClearOnNextClickScene& _V )
{
	new ((void*)_P) tPanelMgr::tClearOnNextClickScene( _V );
}

// FUNCTION: STARFLEETOP 0x0060b30e
tPanelMgr::tClearOnNextClickScene::tClearOnNextClickScene( const tClearOnNextClickScene& other )
	: field_04( other.field_04 )
{
}

// MATCH-ONLY: the callers of 0x0060a9f6, 0x0060aa8d, 0x0060ab15 and 0x0060ab9d are not written yet; VC6
// emits the specializations only once the class is instantiated. Drop these lines when the callers land.
// The first is a use of its own, not the class's instantiation, which would also emit the tree
// members that other units define (0x0055dca2, 0x0055e064).
#pragma inline_depth(0)
void fn_0060a9f6_use( std::map<unsigned long, unsigned long>* map, const std::map<unsigned long, unsigned long>::value_type& value )
{
	map->insert( value );
}
#pragma inline_depth()
template class std::map<unsigned long, int>;
template class std::map<int, unsigned long>;
template class std::map<unsigned long, long>;
