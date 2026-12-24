// unsorted/fn_00434289.cpp: functions of the 4 KB page at 0x00434289.
// Evidence:  page (functions with no unit or class evidence; original file unknown)

#include "unsorted/tNetControl.h"
#include <vector>
#include "unsorted/Integer.h"

// HYPOTHESIS: a tNetControl member; the symbol table gives no class, the offsets are field_8's and field_C's.
// FUNCTION: STARFLEETOP 0x004343a3
float tNetControl::fn_004343a3()
{
	if( !field_8 )
		return 0.0f;
	return field_C;
}

// FUNCTION: STARFLEETOP 0x0043452d
void tNetControl::fn_0043452d()
{
	field_8D05 = true;
	field_8D04 = true;
}

// FUNCTION: STARFLEETOP 0x0043453c
void tNetControl::fn_0043453c()
{
	field_8D06 = true;
	field_8D04 = true;
}

// HYPOTHESIS: a tNetControl member; the symbol table gives no class, the offsets are field_8D04's and field_8D08's.
// FUNCTION: STARFLEETOP 0x0043454b
void tNetControl::fn_0043454b( const tString &s )
{
	field_8D08 = s;
	field_8D04 = true;
}

// FUNCTION: STARFLEETOP 0x00434568
bool tNetControl::fn_00434568()
{
	return field_8D04;
}

// FUNCTION: STARFLEETOP 0x0043456f
bool tNetControl::fn_0043456f()
{
	return field_8D05;
}

// HYPOTHESIS: a tNetControl member; the symbol table gives no class, the offset is field_8D06's.
// FUNCTION: STARFLEETOP 0x00434576
bool tNetControl::fn_00434576()
{
	return field_8D06;
}

// FUNCTION: STARFLEETOP 0x0043457d
tString &tNetControl::fn_0043457d()
{
	return field_8D08;
}

extern bool g_008f5b91;

// FUNCTION: STARFLEETOP 0x00434584
bool fn_00434584()
{
	return g_008f5b91;
}

// HYPOTHESIS: the element class of this entry pointer vector is declared in unsorted/fn_0053434B.cpp.
class fn_00534461_entry;

// HYPOTHESIS: a 0xc-byte element with a virtual destructor, assigned through 0x0060f790; it may
// be c_004329af_entry of unsorted/tNetControl.h. Its real type is not known.
struct fn_004345bf_elem
{
	virtual ~fn_004345bf_elem();
	// MATCH-ONLY: the original assigns the element through 0x0060f790, which the casts name.
	fn_004345bf_elem& operator=( const fn_004345bf_elem& other )
	{
		*(CryptoPP::Integer*)this = *(const CryptoPP::Integer*)&other;
		return *this;
	}

	char	pad04[0x8];
};

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fa94.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x004345bf
template<>
std::vector< fn_004345bf_elem >::iterator std::vector< fn_004345bf_elem >::erase( iterator first, iterator last )
{
	fn_004345bf_elem *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_004345bf_use( std::vector< fn_004345bf_elem >& v )
{
	fn_004345bf_elem* (std::vector< fn_004345bf_elem >::*range_erase)( fn_004345bf_elem*, fn_004345bf_elem* ) = &std::vector< fn_004345bf_elem >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// The insert of a count of copies is defined below; the one-element insert calls it.
template<> void std::vector< fn_00534461_entry* >::insert( iterator _P, size_type _M, fn_00534461_entry* const& _X );

// MATCH-ONLY: the library's single-element insert for the entry pointer vectors; the original is
// the template in the library header. It is written out here so that it has source lines in this
// unit: it passes a count of one to the out-of-line insert at 0x0043463f.
// FUNCTION: STARFLEETOP 0x00434616
template<>
std::vector< fn_00534461_entry* >::iterator std::vector< fn_00534461_entry* >::insert( iterator _P, fn_00534461_entry* const& _X )
{
	size_type _O = _P - begin();
	insert( _P, 1, _X );
	return begin() + _O;
}

// The library's vector::insert( iterator, size_type, const T& ), which the insert above calls.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0043463f
template<> void std::vector< fn_00534461_entry* >::insert( iterator _P, size_type _M, fn_00534461_entry* const& _X )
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

// MATCH-ONLY: nothing in this unit calls the one-element insert above, and it is only emitted with the class.
template class std::vector< fn_00534461_entry* >;
