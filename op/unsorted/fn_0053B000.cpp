// Unit:      unsorted/fn_0053B000.cpp
// Functions: 0x0053b2bc to 0x0053bf12, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: SQLFillUpdateStream destroys the buffer's vector through the folded 0x00571a7a,
// claimed as fn_005717f7_vector's destructor, as in tNewsStory.cpp. The buffer's member is declared
// as that type, which has none of the vector's functions, so the functions that use them are left out.
#include "unsorted/fn_005717f7_vector.h"
#define DATASTORE_FOLDED_BUFFER_VECTOR
#define DATASTORE_OUT_OF_LINE_WRITE
#define DATASTORE_OUT_OF_LINE_BUFFER_GET
#define DATASTORE_OUT_OF_LINE_BUFFER_READ
#include "unsorted/fn_0053bc45_owner.h"

#include <iostream>
#include <vector>

#include "unsorted/fn_00402b73_Src.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Settings.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/fn_0045cf63_owner.h"
#include "unsorted/fn_00573a8a_Object.h"
#include "unsorted/tStoresState.h"
#include "unsorted/fn_0041a7d6_use_facet.h"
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

// The SDK's inline destructor, which the original also keeps out of line.
// FUNCTION: STARFLEETOP 0x0053b307
inline tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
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

// MATCH-ONLY: never called; it makes the compiler emit the destructor above out of line.
#pragma inline_depth( 0 )
void fn_0053b307_use( nDataStore::tBuffer* buffer )
{
	nDataStore::tOutput output( buffer );
}
#pragma inline_depth()

// The SDK's inline destructors of the buffer and its writer, expanded into the SQL function
// below as in the original.

inline nDataStore::tBuffer::~tBuffer()
{
}

namespace nDataStore
{

// The vector write at 0x005500fa, defined in unsorted/fn_00550000.cpp.
tOutput& operator<<( tOutput& output, const std::vector<tStoresState::tFighterInfo>& value );

}

// MATCH-ONLY: the vector write is claimed for tStoresState::tFighterInfo, whose elements have the
// same size; the cast names it.
// FUNCTION: STARFLEETOP 0x0053b33e
void tPoliticalTensionMatrix::SQLFillUpdateStream( std::stringstream* SQL, bool lastOne )
{
	nDataStore::tBuffer buffer;
	nDataStore::tOutput output( &buffer );

	tDatabaseObject::SQLFillUpdateStream( SQL, lastOne );

	output << *(const std::vector<tStoresState::tFighterInfo>*)&field_0x48;
	fn_00573882()->fn_00573a8a( SQL, "MatrixSize", "Matrix", buffer, 1 );

	*SQL << ", AllyRatio = " << field_0x58 * 100.0f << ", NeutralRatio = " << field_0x5c * 100.0f << " ";
}

extern char g_0085b458[];

// HYPOTHESIS: the text at 0x0085b458 is probably a literal; it is declared by address.
// FUNCTION: STARFLEETOP 0x0053b46c
const char* tPoliticalTensionMatrix::fn_0053b46c() const
{
	return g_0085b458;
}

extern char g_0085b470[];

// HYPOTHESIS: the text at 0x0085b470 is probably a literal; it is declared by address.
// FUNCTION: STARFLEETOP 0x0053b472
const char* tPoliticalTensionMatrix::fn_0053b472() const
{
	return g_0085b470;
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

#include "unsorted/c_00692f60_Error.h"	// g_0083b344

tSettings *fn_0040c868();
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// The text of a tension between two empires, from the ally and neutral ratios. The flag chooses
// between the first person ("We are") and the third ("is"). The spelling is the original's.
// FUNCTION: STARFLEETOP 0x0053b4bf
std::string tPoliticalTensionMatrix::fn_0053b4bf( const tPoliticalTensionVector::tPoliticalTension& tension, bool param_2 )
{
	float neutralRange = field_0x5c - field_0x58;
	float enemyRange = 1.0f - field_0x5c;

	float ally1 = field_0x58 * 0.2f;
	float ally2 = field_0x58 * 0.4f;
	float ally3 = field_0x58 * 0.6f;
	float ally4 = field_0x58 * 0.8f;
	float ally5 = field_0x58;
	float neutral1 = neutralRange * 0.2f + field_0x58;
	float neutral2 = neutralRange * 0.6f + field_0x58;
	float neutral3 = field_0x5c;
	float enemy1 = enemyRange * 0.16f + field_0x5c;
	float enemy2 = enemyRange * 0.26f + field_0x5c;
	float enemy3 = enemyRange * 0.46f + field_0x5c;
	float enemy4 = enemyRange * 0.66f + field_0x5c;
	float enemy5 = enemyRange * 0.86f + field_0x5c;

	std::stringstream stream;

	if( tension.field_0x14 < ally1 )
	{
		if( param_2 )
			stream << "We are a";
		else
			stream << "is a";
		stream << " long term partner of the";
	}
	else if( tension.field_0x14 < ally2 )
	{
		if( param_2 )
			stream << "We are a";
		else
			stream << "is a";
		stream << " highly trusted ally with the";
	}
	else if( tension.field_0x14 < ally3 )
	{
		if( param_2 )
			stream << "We are a";
		else
			stream << "is a";
		stream << " friendly ally with the";
	}
	else if( tension.field_0x14 < ally4 )
	{
		if( param_2 )
			stream << "We have";
		else
			stream << "has";
		stream << " good trade relations with the";
	}
	else if( tension.field_0x14 < ally5 )
	{
		if( param_2 )
			stream << "We are";
		else
			stream << "is";
		stream << " working on a trade agreement with the";
	}
	else if( tension.field_0x14 < neutral1 )
	{
		if( param_2 )
			stream << "We are";
		else
			stream << "is";
		stream << " discussing the details of an alliance with the";
	}
	else if( tension.field_0x14 < neutral2 )
	{
		if( param_2 )
			stream << "We are";
		else
			stream << "is";
		stream << " on friendly terms with the";
	}
	else if( tension.field_0x14 < neutral3 )
	{
		if( param_2 )
			stream << "We have";
		else
			stream << "has";
		stream << " a non-aggression pact with the";
	}
	else if( tension.field_0x14 < enemy1 )
	{
		if( param_2 )
			stream << "We distrust the";
		else
			stream << "distrusts the";
	}
	else if( tension.field_0x14 < enemy2 )
	{
		if( param_2 )
			stream << "We do";
		else
			stream << "does";
		stream << " not interact with the";
	}
	else if( tension.field_0x14 < enemy3 )
	{
		if( param_2 )
			stream << "We are having a border disputes with the";
		else
			stream << "is having border skirmishes with the";
	}
	else if( tension.field_0x14 < enemy4 )
	{
		if( param_2 )
			stream << "We are enemies with the";
		else
			stream << "is the enemey of the";
	}
	else if( tension.field_0x14 < enemy5 )
	{
		if( param_2 )
			stream << "We are";
		else
			stream << "is";
		stream << " at war with the";
	}
	else
	{
		if( param_2 )
			stream << "We are mortal enemies with the";
		else
			stream << "is the mortal enemey of the";
	}

	std::vector<std::string> names;
	fn_0040c868()->GetList( "RaceNames/FullEmpireNames", &names, NULL );
	if( names.size() > tension.field_0xc )
		fn_00404e8a( stream << " ", names[tension.field_0xc] );
	else
		stream << " " << g_0083b344;

	return stream.str();
}

// FUNCTION: STARFLEETOP 0x0053ba92
std::string tPoliticalTensionMatrix::fn_0053ba92( const tPoliticalTensionVector::tPoliticalTension& tension, bool param_2 )
{
	return fn_0053b4bf( tension, param_2 );
}



// std::ostream::operator<<(float), out of line, as the library header writes it.
// MATCH-ONLY: getloc and use_facet are called by the names 0x00402b73 and 0x0041a7d6 are claimed under.
// FUNCTION: STARFLEETOP 0x0053baaf
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<(float _X)
{
	iostate _St = goodbit;
	const sentry _Ok(*this);
	if (_Ok)
		{const _Nput& _Fac = fn_0041a7d6(((const fn_00402b73_Src *)((const char *)this + (*(const int **)this)[1]))->fn_00402b73(), (_Nput *)0, true);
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

#include "unsorted/fn_0053bc56_owner.h"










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
// Defined in unsorted/fn_00427382.cpp (0x00427a53).
void _Construct( tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension *_P, const tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension& _V );
};

// The library's vector::insert( iterator, size_type, const T& ), which the push_back at 0x0053bc45 calls.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0053bcbe
template<> void std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::insert( iterator _P, size_type _M, const tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension& _X )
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
void fn_0053bcbe_use( std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >* elements, const tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension& value )
{
	elements->insert( elements->end(), 1, value );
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
