// Unit:      unsorted/fn_0053B000.cpp
// Functions: 0x0053b2bc to 0x0053bf12, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0053bc45_owner.h"

#include <iostream>
#include <vector>
#include "unsorted/fn_0053baaf.h"
#include "unsorted/fn_00402b73_Src.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/fn_0045cf63_owner.h"

namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x0053b2bc
tOutput::tOutput( tBuffer* buffer )
	: fOutputFlags( fDefaultOutputFlags ), fCleanUpBuffer( false ), fBuffer( buffer )
{
	// The inlined SDK assertion retains DataStoreOutput.cpp as its source.
	if( !fBuffer )
	{
		nException::tValidationFailed failed( "fBuffer", "..\\..\\Common\\DataStore\\DataStoreOutput.cpp", 41 );
		failed.ReportException();
	}
}

// FUNCTION: STARFLEETOP 0x0053b311
tBuffer* tOutput::Close( bool cleanUpBuffer )
{
	tBuffer* result = 0;
	if( fBuffer )
	{
		if( cleanUpBuffer )
			delete fBuffer;
		else
			result = fBuffer;
		fBuffer = 0;
	}
	return result;
}

};

// MATCH-ONLY: never called; it makes the compiler emit the two inline members above out of line.
void fn_0053b311_use( nDataStore::tBuffer* buffer )
{
	nDataStore::tBuffer* (nDataStore::tOutput::*close)( bool ) = &nDataStore::tOutput::Close;
	((new nDataStore::tOutput( buffer ))->*close)( true );
}

// FUNCTION: STARFLEETOP 0x0053b478
bool tPoliticalTensionMatrix::fn_0053b478( int32 param_1, int32 param_2, tPoliticalTensionVector::tPoliticalTension& tension )
{
	for( std::vector< tPoliticalTensionVector >::iterator i = field_0x48.begin(); i != field_0x48.end(); ++i )
	{
		if( i->field_0xc == param_1 )
		{
			for( std::vector< tPoliticalTensionVector::tPoliticalTension >::iterator j = i->field_0x10.begin(); j != i->field_0x10.end(); ++j )
			{
				if( j->field_0xc == param_2 )
				{
					// MATCH-ONLY: the element's assignment is claimed as fn_0045cf63.
					((fn_0045cf63_owner&)tension).fn_0045cf63( (const fn_0045cf63_owner&)*j );
					return true;
				}
			}
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x0053ba92
std::string tPoliticalTensionMatrix::fn_0053ba92( const tPoliticalTensionVector::tPoliticalTension& tension, bool param_2 )
{
	return fn_0053b4bf( tension, param_2 );
}

// std::ostream::operator<<(float), out of line, as the library header writes it.
// MATCH-ONLY: getloc is called by the name 0x00402b73 is claimed under, on the stream's virtual base
// (found through its vbtable: a cast to the base would test the pointer for null).
// HYPOTHESIS: short of exact in the tail only: the analysis ends the function at the jump over its catch
// funclet, so the rebuilt setstate and sentry destructor score as extra.
// FUNCTION: STARFLEETOP 0x0053baaf
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<(float _X)
{
	iostate _St = goodbit;
	const sentry _Ok(*this);
	if (_Ok)
		{const _Nput& _Fac = std::use_facet(((const fn_00402b73_Src *)((const char *)this + (*(const int **)this)[1]))->fn_00402b73(), (_Nput *)0, true);
		_TRY_IO_BEGIN
		if (_Fac.put(_Iter(rdbuf()), *this, fill(), (double)_X).failed())
			_St |= badbit;
		_CATCH_IO_END}
	setstate(_St);
	return (*this);
}

// MATCH-ONLY: never called; it makes the compiler emit the operator above out of line.
void fn_0053baaf_use( std::ostream& stream, float value )
{
	stream << value;
}










// The library's vector<unsigned char>::reserve (the data store buffer's byte vector).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0053bbc7
template<> void std::vector< unsigned char >::reserve( size_type _N )
{
	if( capacity() < _N )
	{
		iterator _S = allocator.allocate( _N, (void *)0 );
		_Ucopy( _First, _Last, _S );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size();
		_First = _S;
	}
}

// MATCH-ONLY: never called; it makes the compiler emit the reserve above out of line.
void fn_0053bbc7_use( std::vector< unsigned char >* bytes )
{
	bytes->reserve( 1 );
}

// FUNCTION: STARFLEETOP 0x0053bc45
int fn_0053bc45_owner::fn_0053bc45(int a1)
{
	return fn_0053bcbe(m_8, 1, a1);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0053bc56_owner
{
public:
	int fn_0053bc56(int a1);
	int fn_0053bf12(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0053bc56
int fn_0053bc56_owner::fn_0053bc56(int a1)
{
	return fn_0053bf12(m_8, 1, a1);
}

#include <vector>

// HYPOTHESIS: the out-of-line element copy construction 0x0053c357 (the library's _Construct); the
// element type its other caller uses is declared in unsorted/fn_00572000.cpp.
struct fn_00572ac3_elem;
void fn_0053c357( fn_00572ac3_elem* dst, const fn_00572ac3_elem& src );

#include "unsorted/fn_0045beac_object.h"







#include "unsorted/fn_0053bf12_elem.h"














// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fa94.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0053bc67
template<>
std::vector< fn_0053bf12_elem >::iterator std::vector< fn_0053bf12_elem >::erase( iterator first, iterator last )
{
	fn_0053bf12_elem *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0053bc67_use( std::vector< fn_0053bf12_elem >& v )
{
	fn_0053bf12_elem* (std::vector< fn_0053bf12_elem >::*range_erase)( fn_0053bf12_elem*, fn_0053bf12_elem* ) = &std::vector< fn_0053bf12_elem >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

namespace std
{
// MATCH-ONLY: names the out-of-line copy 0x0053c357 as this element's _Construct.
template<> inline void _Construct( fn_0053bf12_elem* _P, const fn_0053bf12_elem& _V )
{
	fn_0053c357( (fn_00572ac3_elem*)_P, *(const fn_00572ac3_elem*)&_V );
}
};

// The library's vector::insert( iterator, size_type, const T& ), which the push_back above calls.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0053bf12
template<> void std::vector< fn_0053bf12_elem >::insert( iterator _P, size_type _M, const fn_0053bf12_elem& _X )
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

// MATCH-ONLY: never called; it makes the compiler emit the insert above out of line.
void fn_0053bf12_use( std::vector< fn_0053bf12_elem >* elements, const fn_0053bf12_elem& value )
{
	elements->insert( elements->end(), 1, value );
}
