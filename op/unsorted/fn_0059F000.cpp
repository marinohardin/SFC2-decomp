#include "unsorted/nStoredProcedureArguments__tRequestPostMissionTeamUpdate.h"
// The class is in unsorted/nStoredProcedureArguments__tRequestPostMissionTeamUpdate.h; empty lines keep the line numbers.
#include "unsorted/nAsyncScoreProcedures__tPlaceBase.h"
#include "Common/MemberCallback.h"

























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

// HYPOTHESIS: the original copies tCompressedPosition inline with only tStreamable's vftable
// between; tCompressedPosition.h's tHexPoint base makes this call tHexPoint's copy constructor.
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
