#include "unsorted/nStoredProcedureArguments__tRequestPostMissionTeamUpdate.h"
// The class is in unsorted/nStoredProcedureArguments__tRequestPostMissionTeamUpdate.h; empty lines keep the line numbers.
#include "unsorted/nAsyncScoreProcedures__tPlaceBase.h"
#include "Common/MemberCallback.h"
#include "Common/DateAndTime.h"
#include "unsorted/fn_00485d3d_value.h"
#include <utility>
#include <vector>

// MATCH-ONLY: the vector's copy constructor is the library's, written out in the unit that holds
// its copy (0x00427bb2); declared here so that it is called, not inlined.
template<>
std::vector< tShip >::vector( const std::vector< tShip >& _X );















// HYPOTHESIS: an 84-byte element with a virtual destructor in vtable slot 0;
// 0x0059f5fc is its assignment operator.
struct fn_0059f5fc_elem
{
	virtual ~fn_0059f5fc_elem();
	fn_0059f5fc_elem &fn_0059f5fc(const fn_0059f5fc_elem &_X);

	char m04[0x50];
};

// HYPOTHESIS: the library's _Construct(_P, _V) for this element.
void fn_0059f59e(fn_0059f5fc_elem *_P, const fn_0059f5fc_elem &_V);

// HYPOTHESIS: an STL vector of 84-byte elements (allocator byte at +0,
// first/last/end at +4/+8/+0xc).
struct fn_0059f0f0_vector
{
	char m00;
	fn_0059f5fc_elem *_First;
	fn_0059f5fc_elem *_Last;
	fn_0059f5fc_elem *_End;

	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	void _Destroy(fn_0059f5fc_elem *_F, fn_0059f5fc_elem *_L)
		{for (; _F != _L; ++_F)
			_F->~fn_0059f5fc_elem(); }
	fn_0059f5fc_elem *_Ucopy(const fn_0059f5fc_elem *_F, const fn_0059f5fc_elem *_L,
		fn_0059f5fc_elem *_P)
		{for (; _F != _L; ++_P, ++_F)
			fn_0059f59e(_P, *_F);
		return (_P); }
	void _Ufill(fn_0059f5fc_elem *_F, unsigned int _N, const fn_0059f5fc_elem &_X)
		{for (; 0 < _N; --_N, ++_F)
			fn_0059f59e(_F, _X); }
	// HYPOTHESIS: the library's allocate, fill and copy_backward, inlined.
	fn_0059f5fc_elem *_Allocate(int _N, fn_0059f5fc_elem *)
		{if (_N < 0)
			_N = 0;
		return ((fn_0059f5fc_elem *)operator new((unsigned int)_N * sizeof (fn_0059f5fc_elem))); }
	void _Fill(fn_0059f5fc_elem *_F, fn_0059f5fc_elem *_L, const fn_0059f5fc_elem &_X)
		{for (; _F != _L; ++_F)
			_F->fn_0059f5fc(_X); }
	fn_0059f5fc_elem *_Copy_backward(fn_0059f5fc_elem *_F, fn_0059f5fc_elem *_L,
		fn_0059f5fc_elem *_X)
		{while (_F != _L)
			(--_X)->fn_0059f5fc(*--_L);
		return (_X); }
	// HYPOTHESIS: insert(_P, _M, _X).
	void fn_0059f0f0(fn_0059f5fc_elem *_P, unsigned int _M, const fn_0059f5fc_elem &_X);
};

#include "unsorted/fn_0059ed42_elem.h"

// MATCH-ONLY: the library's destructor of the vector of those elements, written out so that the
// claim has a line of its own; fn_emit_0059f07c makes this unit emit it.
// FUNCTION: STARFLEETOP 0x0059f07c
template<>
inline std::vector< fn_0059ed42_elem >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// HYPOTHESIS: a 0x14-byte element, a streamable of tDateAndTime's layout and a word. The first
// part may be another class whose assignment the linker folded into tDateAndTime's.
struct fn_0059f326_elem
{
	tDateAndTime	m_00;
	int		m_10;
};
typedef std::vector< fn_0059f326_elem > fn_0059f326_vector;
template<> void fn_0059f326_vector::insert( iterator _P, size_type _M, const fn_0059f326_elem& _X );

// MATCH-ONLY: the library's one-element insert of the same vector, written out likewise; the cast
// calls the insert 0x0059f326 under the name it is claimed with.
// FUNCTION: STARFLEETOP 0x0059f0c0
template<>
inline std::vector< fn_0059ed42_elem >::iterator std::vector< fn_0059ed42_elem >::insert( iterator _P, const fn_0059ed42_elem& _X )
{
	size_type _O = _P - begin();
	( (fn_0059f326_vector*)this )->insert( (fn_0059f326_elem*)_P, 1, (const fn_0059f326_elem&)_X );
	return (begin() + _O);
}

// MATCH-ONLY: these exist only to make this unit emit 0x0059f07c and 0x0059f0c0 out of line; they
// are not functions of the original.
#pragma inline_depth( 0 )
void fn_emit_0059f07c( std::vector< fn_0059ed42_elem >* v )
{
	v->~vector();
}
void fn_emit_0059f0c0( std::vector< fn_0059ed42_elem >* v, const fn_0059ed42_elem& value )
{
	v->insert( v->end(), value );
}
#pragma inline_depth()

// HYPOTHESIS: the STL vector's insert(_P, _M, _X).
// FUNCTION: STARFLEETOP 0x0059f0f0
void fn_0059f0f0_vector::fn_0059f0f0(fn_0059f5fc_elem *_P, unsigned int _M, const fn_0059f5fc_elem &_X)
{
	if ((unsigned int)(_End - _Last) < _M)
		{unsigned int _N = size() + (_M < size() ? size() : _M);
		fn_0059f5fc_elem *_S = _Allocate(_N, (fn_0059f5fc_elem *)0);
		fn_0059f5fc_elem *_Q = _Ucopy(_First, _P, _S);
		_Ufill(_Q, _M, _X);
		_Ucopy(_P, _Last, _Q + _M);
		_Destroy(_First, _Last);
		operator delete(_First);
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S; }
	else if ((unsigned int)(_Last - _P) < _M)
		{_Ucopy(_P, _Last, _P + _M);
		_Ufill(_Last, _M - (_Last - _P), _X);
		_Fill(_P, _Last, _X);
		_Last += _M; }
	else if (0 < _M)
		{_Ucopy(_Last - _M, _Last, _Last);
		_Copy_backward(_P, _Last - _M, _Last);
		_Fill(_P, _P + _M, _X);
		_Last += _M; }
}

// MATCH-ONLY: the library's _Construct and _Destroy for this element, sent to the names the tree
// gives their out-of-line copies (0x0059f5cb and the destructor 0x00485d3d).
namespace nDatabase { class tDatabaseObject; }
typedef std::pair<const nDatabase::tID, nDatabase::tDatabaseObject*> fn_0059f5cb_pair;
namespace std
{
void _Construct( fn_0059f5cb_pair* _P, const fn_0059f5cb_pair& _V );

template<> inline void _Construct( fn_0059f326_elem* _P, const fn_0059f326_elem& _V )
{
	_Construct( (fn_0059f5cb_pair*)_P, (const fn_0059f5cb_pair&)_V );
}

template<> inline void _Destroy( fn_0059f326_elem* _P )
{
	((fn_00485d3d_value*)_P)->~fn_00485d3d_value();
}
};

// The library's vector::insert( iterator, size_type, const T& ) for the 0x14-byte element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0059f326
template<> void std::vector< fn_0059f326_elem >::insert( iterator _P, size_type _M, const fn_0059f326_elem& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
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
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0059f326_use( std::vector< fn_0059f326_elem >* v, const fn_0059f326_elem& value )
{
	void (std::vector< fn_0059f326_elem >::*insert)( fn_0059f326_elem*, unsigned int, const fn_0059f326_elem& ) = &std::vector< fn_0059f326_elem >::insert;
	(v->*insert)( v->begin(), 1, value );
}

// FUNCTION: STARFLEETOP 0x0059f59e
void fn_0059f59e(fn_0059f5fc_elem *_P, const fn_0059f5fc_elem &_V)
{
	new ((void*)_P) nStoredProcedureArguments::tRequestPostMissionTeamUpdate(
		*reinterpret_cast< const nStoredProcedureArguments::tRequestPostMissionTeamUpdate* >( &_V ) );
}

// HYPOTHESIS: the element is tRequestPostMissionTeamUpdate, and this is its assignment, written
// out member by member.
// FUNCTION: STARFLEETOP 0x0059f5fc
fn_0059f5fc_elem &fn_0059f5fc_elem::fn_0059f5fc(const fn_0059f5fc_elem &_X)
{
	nStoredProcedureArguments::tRequestPostMissionTeamUpdate* to =
		reinterpret_cast< nStoredProcedureArguments::tRequestPostMissionTeamUpdate* >( this );
	const nStoredProcedureArguments::tRequestPostMissionTeamUpdate& from =
		*reinterpret_cast< const nStoredProcedureArguments::tRequestPostMissionTeamUpdate* >( &_X );
	( (nSwitch::tRequestWithResponse*)to )->operator=( from );
	to->field_18 = from.field_18;
	to->field_28 = from.field_28;
	to->field_2c = from.field_2c;
	to->field_3c = from.field_3c;
	to->field_50 = from.field_50;
	return *this;
}

// HYPOTHESIS: only the order of two instructions differs: the original loads field_2c's source
// address before its destination, and this loads the destination first. The original's order comes
// out when field_18 and field_28 are one member, a std::pair of a tID and a bool.
// FUNCTION: STARFLEETOP 0x0059f653
nStoredProcedureArguments::tRequestPostMissionTeamUpdate::tRequestPostMissionTeamUpdate( const tRequestPostMissionTeamUpdate& copy )
	: nSwitch::tRequestWithResponse( copy ), field_18( copy.field_18 ), field_28( copy.field_28 ), field_2c( copy.field_2c ), field_3c( copy.field_3c ), field_50( copy.field_50 )
{
}

// MATCH-ONLY: the original's smart pointer assignment is inline (SmartPtr.h only declares it).
template< typename tnPtr >
inline tSmartPtr<tnPtr>& tSmartPtr<tnPtr>::operator=( const tSmartPtr<tnPtr>& copy )
{
	operator=( copy.fObject );
	return *this;
}

// HYPOTHESIS: tRequestWithResponse's assignment; the members and their sizes are that class's.
// FUNCTION: STARFLEETOP 0x0059f6eb
nSwitch::tRequestWithResponse& nSwitch::tRequestWithResponse::operator=( const tRequestWithResponse& copy )
{
	tStreamable::operator=( copy );
	field_0c = copy.field_0c;
	field_10 = copy.field_10;
	field_14 = copy.field_14;
	return *this;
}

// MATCH-ONLY: the original's smart pointer copy is inline (SmartPtr.h only declares it).
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

// FUNCTION: STARFLEETOP 0x0059f71d
nSwitch::tRequestWithResponse::tRequestWithResponse( const tRequestWithResponse& copy )
	: nDataStore::tStreamable( copy ), field_0c( copy.field_0c ), field_10( copy.field_10 ), field_14( copy.field_14 )
{
}

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x0059f7fc
nAsyncScoreProcedures::tPlaceBase::tPlaceBase( void* relay ) :
	field_44( relay )
{
	fn_00718f10( 4, new tMemberCallback<tPlaceBase,const nDataStore::tBuffer*>( this, fn_0059f9aa ) );
	fn_00718f10( 5, new tMemberCallback<tPlaceBase,const nDataStore::tBuffer*>( this, fn_0059fad5 ) );
	fn_00718f10( 6, new tMemberCallback<tPlaceBase,const nDataStore::tBuffer*>( this, fn_0059fd53 ) );
	fn_00718f10( 7, new tMemberCallback<tPlaceBase,const nDataStore::tBuffer*>( this, fn_0059fe58 ) );
	fn_00718f10( 8, new tMemberCallback<tPlaceBase,const nDataStore::tBuffer*>( this, fn_0059ff99 ) );
	fn_00719050();
}
