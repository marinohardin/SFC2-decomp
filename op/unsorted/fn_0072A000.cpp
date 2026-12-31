// Unit:      unsorted/fn_0072A000.cpp
// Functions: 0x0072a330 to 0x0072ae00, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include "unsorted/nSwitch__tUniqueName.h"

#include <map>
#include <ios>

class fn_00727a40_owner;

extern "C" int atexit(void (*func)(void));

#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/fn_0072aa40_tree.h"
#include "unsorted/fn_0072bba0_Tree.h"

// HYPOTHESIS: the compiler's destructor of the value, whose address is 4 bytes into it.
// FUNCTION: STARFLEETOP 0x0072a330
void fn_0072a330_value::fn_0072a330()
{
	( (nSwitch::tAddress*)( m_pad + 4 ) )->tAddress::~tAddress();
}

// FUNCTION: STARFLEETOP 0x0072a340
void fn_0072a340_Value::fn_0072a340()
{
	( (nSwitch::tUniqueName*)this )->tUniqueName::~tUniqueName();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fde1; its name is not known.
// FUNCTION: STARFLEETOP 0x0072a360
fn_0074d41f_Object g_00c7fde1;

// HYPOTHESIS: the atexit registration of a global.
void fn_0072a380();

// FUNCTION: STARFLEETOP 0x0072a370
void fn_0072a370()
{
	atexit(fn_0072a380);
}

// HYPOTHESIS: compiler-made in the original, the atexit destructor of the object at 0x00c7fde1,
// a std::ios_base::Init by what it calls; written as a function because its registration above is one.
// FUNCTION: STARFLEETOP 0x0072a380
void fn_0072a380()
{
	((std::ios_base::Init*)&g_00c7fde1)->~Init();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fde0; its name is not known.
// FUNCTION: STARFLEETOP 0x0072a3c0
// FUNCTION: STARFLEETOP 0x0072a3b0
// FUNCTION: STARFLEETOP 0x0072a3a0
fn_0074d8ad_Object g_00c7fde0;

#include "unsorted/fn_0072aa40_tree.h"



















































#include "unsorted/fn_0072a3d0_tree.h"


































// The tree's destructor.
// FUNCTION: STARFLEETOP 0x0072a3d0
void fn_0072a3d0_tree::fn_0072a3d0()
{
	eraseRange( iterator( m_head->left ), iterator( m_head ) );
	operator delete( m_head );
	m_head = 0;
	m_size = 0;
	operator delete( m_nil );
	m_nil = 0;
}

#include "unsorted/fn_0072bbe0_tree.h"
#include "unsorted/fn_0072be90_Iterator.h"

// MATCH-ONLY: the library tree's insert( value ) for the directory's map of names, with _Insert
// (0x0072bbe0), _Dec (0x0072be90) and the ordering (0x00715c00) by the names they are claimed under.
class fn_0072a490_tree : public fn_0072bbe0_tree
{
public:
	typedef std::map< nSwitch::tUniqueName, fn_00727a40_owner* >::iterator iShared;
	typedef std::pair< iShared, bool > _Pairib;

	_Pairib insert( const value_type& _V )
	{
		node* _X = _Root();
		node* _Y = _Head;
		bool _Ans = true;
		while( _X != _Nil )
		{
			_Y = _X;
			_Ans = _Key( _V ).fn_00715c00( _Key( _X ) );
			_X = _Ans ? _Left( _X ) : _Right( _X );
		}
		if( _Multi )
			return _Pairib( (const iShared&)fn_0072bbe0( _X, _Y, _V ), true );
		iterator _P = iterator( _Y );
		if( !_Ans )
			;
		else if( _P._Ptr == _Lmost() )
			return _Pairib( (const iShared&)fn_0072bbe0( _X, _Y, _V ), true );
		else
			( (fn_0072be90_Iterator&)_P ).fn_0072be90();
		if( _Key( _P._Ptr ).fn_00715c00( _Key( _V ) ) )
			return _Pairib( (const iShared&)fn_0072bbe0( _X, _Y, _V ), true );
		return _Pairib( (const iShared&)_P, false );
	}
};

// The library's insert( value ) of the directory's map of names.
// MATCH-ONLY: written as a specialization so that the claim has a definition in this unit.
// FUNCTION: STARFLEETOP 0x0072a490
template<> std::pair< std::map< nSwitch::tUniqueName, fn_00727a40_owner* >::iterator, bool > std::map< nSwitch::tUniqueName, fn_00727a40_owner* >::insert( const value_type& _X )
{
	fn_0072a490_tree::_Pairib _Ans = ( (fn_0072a490_tree*)this )->insert( _X );
	return fn_0072a490_tree::_Pairib( _Ans.first, _Ans.second );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
typedef fn_0072a490_tree::_Pairib (std::map< nSwitch::tUniqueName, fn_00727a40_owner* >::*fn_0072a490_member)( const fn_0072a490_tree::value_type& );
void fn_emit_0072a490( fn_0072a490_member* member )
{
	*member = &std::map< nSwitch::tUniqueName, fn_00727a40_owner* >::insert;
}

#include "unsorted/fn_0072b7c0_tree.h"

#include "unsorted/fn_0072a580_tree.h"




































// The library's clear().
// FUNCTION: STARFLEETOP 0x0072a580
void fn_0072a580_tree::fn_0072a580()
{
	eraseRange( begin(), end() );
}

#include "unsorted/fn_0072a7e0_vector.h"
#include "unsorted/tLanguageTag.h"

// MATCH-ONLY: declared only, so that it is called (0x00729470), not expanded. The symbol table names
// the smart pointers' shared destructor for tLanguageTag, as in fn_0071E990.cpp.
template<> tSmartPtr<tLanguageTag>::~tSmartPtr();
typedef tSmartPtr<tLanguageTag> fn_00729470_ptr;

// The pair of the directory's map of names (Switch/ObjectDirectory.cpp).
// MATCH-ONLY: the constructor is written as an inline specialization so that the claim has a
// definition in this unit; the explicit instantiation makes the unit emit it.
// FUNCTION: STARFLEETOP 0x0072a620
template<>
inline std::pair< const nSwitch::tUniqueName, fn_00727a40_owner* >::pair( const nSwitch::tUniqueName& _V1, fn_00727a40_owner* const& _V2 ) :
	first( _V1 ), second( _V2 )
{
}

template struct std::pair< const nSwitch::tUniqueName, fn_00727a40_owner* >;

#include <vector>

class tCoopThread;

// MATCH-ONLY: the library's insert( position, count, value ), which the original expands in 0x0072a640,
// under a name of its own: the copy other units call is 0x0071b780. The element type is the one the
// symbol table knows the folded _Construct (0x006727e0), _Ucopy (0x0068eda0), _Destroy (0x006dfe40),
// size (0x00677940) and _Ufill (0x00675000) under.
class fn_0072a640_vector : public std::vector< tCoopThread* >
{
public:
	void insertCount( iterator _P, size_type _M, tCoopThread* const& _X )
	{
		if( _End - _Last < _M )
		{
			size_type _N = size() + ( _M < size() ? size() : _M );
			iterator _S = allocator.allocate( _N, (void*)0 );
			iterator _Q = _Ucopy( _First, _P, _S );
			_Ufill( _Q, _M, _X );
			_Ucopy( _P, _Last, _Q + _M );
			_Destroy( _First, _Last );
			allocator.deallocate( _First, _End - _First );
			_End = _S + _N;
			_Last = _S + size() + _M;
			_First = _S;
		}
		else if( _Last - _P < _M )
		{
			_Ucopy( _P, _Last, _P + _M );
			_Ufill( _Last, _M - ( _Last - _P ), _X );
			std::fill( _P, _Last, _X );
			_Last += _M;
		}
		else if( 0 < _M )
		{
			_Ucopy( _Last - _M, _Last, _Last );
			std::copy_backward( _P, _Last - _M, _Last );
			std::fill( _P, _P + _M, _X );
			_Last += _M;
		}
	}
};

// The library's insert( position, value ).
// MATCH-ONLY: written as an inline specialization so that the claim has a definition in this unit.
// FUNCTION: STARFLEETOP 0x0072a640
template<> inline std::vector< unsigned long >::iterator std::vector< unsigned long >::insert( iterator _P, const unsigned long& _X )
{
	size_type _O = _P - begin();
	( (fn_0072a640_vector*)this )->insertCount( (tCoopThread**)_P, 1, (tCoopThread* const&)_X );
	return begin() + _O;
}

// MATCH-ONLY: its address is taken so that the specialization above is emitted.
std::vector< unsigned long >::iterator ( std::vector< unsigned long >::*g_fn_emit_0072a640 )( std::vector< unsigned long >::iterator, const unsigned long& ) = &std::vector< unsigned long >::insert;

// The library's name for this address, _Destroy of the vector of tSmartPtr<tLanguageTag>, is that of
// 0x007212e0, whose elements have another destructor (0x005d8703 against 0x00729470).
// FUNCTION: STARFLEETOP 0x0072a7e0
void fn_0072a7e0_vector::_Destroy( tSmartPtr<nSwitch::tPacket>* _F, tSmartPtr<nSwitch::tPacket>* _L )
{
	for( ; _F != _L; ++_F )
		( (fn_00729470_ptr*)_F )->~fn_00729470_ptr();
}

#include "unsorted/fn_0072a810_tree.h"

// MATCH-ONLY: the shared pair constructor (0x006724f0), which the original expands here.
inline std::pair<fn_006dc5c0_tree::iterator, bool>::pair( const fn_006dc5c0_tree::iterator& _V1, const bool& _V2 ) :
	first( _V1 ), second( _V2 )
{
}

// The two rotations the original shares between its trees, by the names the symbol table has.
typedef std::map<char, long>::_Imp fn_0072a810_shared;
template<> void fn_0072a810_shared::_Lrotate( _Nodeptr _X );
template<> void fn_0072a810_shared::_Rrotate( _Nodeptr _X );

// MATCH-ONLY: reaches the library tree's protected rotations.
struct fn_0072a810_access : public fn_0072a810_shared
{
	void fn_00613b70( void* _X ) { _Lrotate( (_Nodeptr)_X ); }
	void fn_006d3d60( void* _X ) { _Rrotate( (_Nodeptr)_X ); }
};

// The library's insert( value ), with its first _Insert expanded; the later two are calls of
// 0x0072b550.
// FUNCTION: STARFLEETOP 0x0072a810
fn_006724f0_pair fn_0072a810_tree::fn_0072a810( const iAddresses::value_type& _V )
{
	typedef fn_0072be30_Node* _Nodeptr;
	typedef const fn_006dc5c0_tree::iterator& iShared;

	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while( _X != _Nil )
	{
		_Y = _X;
		_Ans = key_compare( _Key( _V ), _Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	if( _Multi )
	{
		// MATCH-ONLY: _Insert( _X, _Y, _V ) written out; the original expanded this call alone.
		_Nodeptr _Z = fn_0072b7a0( _Y, _Red );
		_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
		fn_0072d010( _Z->value, _V );
		++_Size;
		if( _Y == _Head || _X != _Nil || key_compare( _Key( _V ), _Key( _Y ) ) )
		{
			_Left( _Y ) = _Z;
			if( _Y == _Head )
			{
				_Root() = _Z;
				_Rmost() = _Z;
			}
			else if( _Y == _Lmost() )
				_Lmost() = _Z;
		}
		else
		{
			_Right( _Y ) = _Z;
			if( _Y == _Rmost() )
				_Rmost() = _Z;
		}
		for( _X = _Z; _X != _Root() && _Color( _Parent( _X ) ) == _Red; )
			if( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
			{
				_Y = _Right( _Parent( _Parent( _X ) ) );
				if( _Color( _Y ) == _Red )
				{
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Y ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					_X = _Parent( _Parent( _X ) );
				}
				else
				{
					if( _X == _Right( _Parent( _X ) ) )
					{
						_X = _Parent( _X );
						( (fn_0072a810_access*)this )->fn_00613b70( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					( (fn_0072a810_access*)this )->fn_006d3d60( _Parent( _Parent( _X ) ) );
				}
			}
			else
			{
				_Y = _Left( _Parent( _Parent( _X ) ) );
				if( _Color( _Y ) == _Red )
				{
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Y ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					_X = _Parent( _Parent( _X ) );
				}
				else
				{
					if( _X == _Left( _Parent( _X ) ) )
					{
						_X = _Parent( _X );
						( (fn_0072a810_access*)this )->fn_006d3d60( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					( (fn_0072a810_access*)this )->fn_00613b70( _Parent( _Parent( _X ) ) );
				}
			}
		_Color( _Root() ) = _Black;
		return fn_006724f0_pair( (iShared)_Z, true );
	}
	fn_0072be30_Iterator _P;
	_P.node = _Y;
	if( !_Ans )
		;
	else if( _P.node == _Lmost() )
		return fn_006724f0_pair( (iShared)fn_0072b550( _X, _Y, _V ), true );
	else
		_P.fn_0072be30();
	if( key_compare( _Key( _P.node ), _Key( _V ) ) )
		return fn_006724f0_pair( (iShared)fn_0072b550( _X, _Y, _V ), true );
	return fn_006724f0_pair( (iShared)_P, false );
}

// FUNCTION: STARFLEETOP 0x0072aa40
fn_0072aa40_tree::iterator fn_0072aa40_tree::fn_0072aa40( iterator first, iterator last )
{
	if( m_size == 0 || first.m_node != m_head->left || last.m_node != m_head )
	{
		while( first != last )
			fn_0072b0b0( first++ );
		return first;
	}
	else
	{
		fn_0072b510( m_head->parent );
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return iterator( m_head->left );
	}
}

typedef std::map< nSwitch::tUniqueName, fn_00727a40_owner* > fn_0072aaf0_map;

// The library's _Init of the directory's map of names.
// MATCH-ONLY: written as an inline specialization so that the claim has a definition in this unit,
// and taking its address makes the unit emit it.
// FUNCTION: STARFLEETOP 0x0072aaf0
template<> inline void fn_0072aaf0_map::_Imp::_Init()
{
	_Nil = _Buynode( 0, _Black );
	_Isnil( _Nil ) = true;
	_Left( _Nil ) = 0, _Right( _Nil ) = 0;
	_Head = _Buynode( _Nil, _Red );
	_Lmost() = _Head, _Rmost() = _Head;
	_Size = 0;
}

struct fn_0072aaf0_emit : public fn_0072aaf0_map::_Imp
{
	static void* fn_0072aaf0_address()
	{
		static void (fn_0072aaf0_map::_Imp::*address)() = &fn_0072aaf0_emit::_Init;
		return &address;
	}
};

void* fn_0072aaf0_use()
{
	return fn_0072aaf0_emit::fn_0072aaf0_address();
}

#include <vector>
#include "unsorted/fn_0072d210_type.h"
#include "unsorted/nSwitch__tAddress.h"

// MATCH-ONLY: declared only, so that it is called (0x0072d0b0), not expanded.
namespace std { template<> void _Construct( tSmartPtr<nSwitch::tAddress>* _P, const tSmartPtr<nSwitch::tAddress>& _V ); }

// The SDK's inline smart pointer assignment; SmartPtr.h only declares it.
template<>
inline tSmartPtr<nSwitch::tAddress>& tSmartPtr<nSwitch::tAddress>::operator=( const tSmartPtr<nSwitch::tAddress>& copy )
{
	operator=( copy.fObject );
	return *this;
}

// MATCH-ONLY: the assignment from a pointer (0x005513ca) under a name of its own, for the one loop
// of the insert in which the original expands it.
struct fn_0072ab50_ptr : public tSmartPtr<nSwitch::tAddress>
{
	void assign( nSwitch::tAddress* pPtr )
	{
		if( fObject != pPtr )
		{
			if( fObject )
			{
				fObject->Release();
			}
			if( pPtr )
			{
				fObject = pPtr;
				fObject->AddRef();
			}
			else
			{
				fObject = 0;
			}
		}
	}
};

// MATCH-ONLY: the library's _Destroy, with the element's destructor (0x00722c10) called by the name it is
// claimed under.
inline void fn_0072ab50_destroy( tSmartPtr<nSwitch::tAddress>* _F, tSmartPtr<nSwitch::tAddress>* _L )
{
	for( ; _F != _L; ++_F )
		( (fn_0072d210_type*)_F )->fn_00722c10();
}

// The library's insert( position, count, value ).
// HYPOTHESIS: the element is a smart pointer to an address: its assignment is 0x005513ca.
// FUNCTION: STARFLEETOP 0x0072ab50
template<> inline void std::vector< tSmartPtr<nSwitch::tAddress> >::insert( iterator _P, size_type _M, const tSmartPtr<nSwitch::tAddress>& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void*)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		fn_0072ab50_destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		// MATCH-ONLY: fill( _P, _P + _M, _X ) written out.
		for( iterator _F = _P, _L = _P + _M; _F != _L; ++_F )
			( (fn_0072ab50_ptr*)_F )->assign( _X.Get() );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
typedef void (std::vector< tSmartPtr<nSwitch::tAddress> >::*fn_0072ab50_member)( tSmartPtr<nSwitch::tAddress>*, unsigned int, const tSmartPtr<nSwitch::tAddress>& );
void fn_0072ab50_use( fn_0072ab50_member* member )
{
	*member = &std::vector< tSmartPtr<nSwitch::tAddress> >::insert;
}

// The packets' smart pointer shares its functions with tLanguageTag's; the calls go to those by the
// names the symbol table has.
// MATCH-ONLY: declared only, so that they are called (0x0072d100, 0x0072d490), not expanded.
namespace std { template<> void _Construct( tSmartPtr<tLanguageTag>* _P, const tSmartPtr<tLanguageTag>& _V ); }
template<> tLanguageTag* tConstSmartPtr<tLanguageTag>::operator=( const tLanguageTag* pPtr );

// MATCH-ONLY: the library's _Construct and _Destroy of one element, as calls of the shared copies.
namespace std
{
template<> inline void _Construct( tSmartPtr<nSwitch::tPacket>* _P, const tSmartPtr<nSwitch::tPacket>& _V )
{
	_Construct( (tSmartPtr<tLanguageTag>*)_P, (const tSmartPtr<tLanguageTag>&)_V );
}
template<> inline void _Destroy( tSmartPtr<nSwitch::tPacket>* _P )
{
	( (fn_00729470_ptr*)_P )->~fn_00729470_ptr();
}
}

// The SDK's inline smart pointer assignment; SmartPtr.h only declares it.
template<>
inline tSmartPtr<nSwitch::tPacket>& tSmartPtr<nSwitch::tPacket>::operator=( const tSmartPtr<nSwitch::tPacket>& copy )
{
	( (tConstSmartPtr<tLanguageTag>*)this )->operator=( (const tLanguageTag*)copy.fObject );
	return *this;
}

// MATCH-ONLY: the assignment from a pointer (0x0072d490) under a name of its own, for the one loop
// of the insert in which the original expands it.
struct fn_0072ae00_ptr : public tSmartPtr<nSwitch::tPacket>
{
	void assign( nSwitch::tPacket* pPtr )
	{
		if( fObject != pPtr )
		{
			if( fObject )
			{
				( (tRefCount*)fObject )->Release();
			}
			if( pPtr )
			{
				fObject = pPtr;
				( (tRefCount*)fObject )->AddRef();
			}
			else
			{
				fObject = 0;
			}
		}
	}
};

// The library's insert( position, count, value ), for the object directory's vector of packets.
// FUNCTION: STARFLEETOP 0x0072ae00
template<> inline void std::vector< tSmartPtr<nSwitch::tPacket> >::insert( iterator _P, size_type _M, const tSmartPtr<nSwitch::tPacket>& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void*)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		// MATCH-ONLY: fill( _P, _P + _M, _X ) written out.
		for( iterator _F = _P, _L = _P + _M; _F != _L; ++_F )
			( (fn_0072ae00_ptr*)_F )->assign( *(nSwitch::tPacket* const*)&_X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
typedef void (std::vector< tSmartPtr<nSwitch::tPacket> >::*fn_0072ae00_member)( tSmartPtr<nSwitch::tPacket>*, unsigned int, const tSmartPtr<nSwitch::tPacket>& );
void fn_0072ae00_use( fn_0072ae00_member* member )
{
	*member = &std::vector< tSmartPtr<nSwitch::tPacket> >::insert;
}
