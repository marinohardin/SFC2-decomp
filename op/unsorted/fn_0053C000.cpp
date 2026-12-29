#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in nDataStore__tBuffer_00428313.cpp (0x00428313)
// Unit:      unsorted/fn_0053C000.cpp
// Functions: 0x0053c136 to 0x0053c5b7, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include "unsorted/tPoliticalTensionMatrix.h"
#include "Common/DynamicAllocator.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_0053bc45_owner.h"

extern "C" int atexit(void (*func)(void));

#include "unsorted/fn_0053bc56_owner.h"
#include "unsorted/fn_0053bf12_elem.h"

struct fn_00572ac3_elem;

// Defined in unsorted/fn_00427382.cpp (0x004277ae), in unsorted/fn_0053B000.cpp (0x0053bc67) and
// below (0x0053c444).
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::~vector();
template<> void std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::reserve( size_type _N );
template<> std::vector< fn_0053bf12_elem >::iterator std::vector< fn_0053bf12_elem >::erase(iterator first, iterator last );
template<> void std::vector< fn_0053bf12_elem >::reserve( size_type _N );

template<> tAllocatedClass* tClassAllocator<tPoliticalTensionMatrix>::mAllocate();
template<> void tClassAllocator<tPoliticalTensionMatrix>::mAssignAllocID( iAllocatorID allocID );

// FUNCTION: STARFLEETOP 0x0053c136
template<>
tClassAllocator<tPoliticalTensionMatrix>::tClassAllocator()
{
	tDynamicAllocator::Instance()->mAddToAllocList( typeid( tPoliticalTensionMatrix ), this );
}

// MATCH-ONLY: the SDK's template mAllocate, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// FUNCTION: STARFLEETOP 0x0053c172
template<>
tAllocatedClass* tClassAllocator<tPoliticalTensionMatrix>::mAllocate()
{
	tPoliticalTensionMatrix* pClass = new tPoliticalTensionMatrix();

	pClass->mSetAllocatorID( fAllocID );

	return pClass;
}

// MATCH-ONLY: the SDK's template mAssignAllocID, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// FUNCTION: STARFLEETOP 0x0053c1bb
template<>
void tClassAllocator<tPoliticalTensionMatrix>::mAssignAllocID( iAllocatorID allocID )
{
	fAllocID = allocID;
}

#include "Common/DataStore/DataStoreOutput.h"

// HYPOTHESIS: the element is tPoliticalTension, the 0x18-byte streamable that 0x0053c220 reads;
// the call to the tStreamable operator does not tell the element type apart.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x0053c1c7
template<>
tOutput& operator<<( tOutput& output, const std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

}

// HYPOTHESIS: the template stream operator for a vector, instanced for the political tensions.
// MATCH-ONLY: the cast names the push_back the original calls (0x0053bc45).
namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x0053c220
template<>
tInput& operator>>( tInput& input, std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >& value )
{
	value.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	value.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension type;
		input >> type;
		((fn_0053bc45_owner*)&value)->fn_0053bc45( (int)&type );
	}

	return input;
}

}

// HYPOTHESIS: the same operator, instanced for the vectors of tensions.
// MATCH-ONLY: the casts name the erase, the reserve and the push_back the original calls (0x0053bc67,
// 0x0053c444, 0x0053bc56), claimed for a placeholder element of the same size.
namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x0053c2b4
template<>
tInput& operator>>( tInput& input, std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >& value )
{
	((std::vector< fn_0053bf12_elem >*)&value)->clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	((std::vector< fn_0053bf12_elem >*)&value)->reserve( size );

	for( int i = 0; i < size; i++ )
	{
		tPoliticalTensionMatrix::tPoliticalTensionVector type;
		input >> type;
		((fn_0053bc56_owner*)&value)->fn_0053bc56( (int)&type );
	}

	return input;
}

}

// HYPOTHESIS: the library's _Construct for the element of unsorted/fn_00572000.cpp; the copy
// constructor it calls makes that element a tPoliticalTensionVector.
// FUNCTION: STARFLEETOP 0x0053c357
void fn_0053c357( fn_00572ac3_elem* dst, const fn_00572ac3_elem& src )
{
	new ( (void*)dst ) tPoliticalTensionMatrix::tPoliticalTensionVector(
		*(const tPoliticalTensionMatrix::tPoliticalTensionVector*)&src );
}

namespace std
{
// Defined in unsorted/fn_00427382.cpp (0x00427a53).
void _Construct( tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension *_P, const tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension& _V );
};

// The library's vector::reserve for the political tensions.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0053c384
template<> void std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::reserve( size_type _N )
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

#include "unsorted/fn_0053bf12_elem.h"

namespace std
{
// MATCH-ONLY: names the out-of-line copy 0x0053c357 as this element's _Construct.
template<> inline void _Construct( fn_0053bf12_elem* _P, const fn_0053bf12_elem& _V )
{
	fn_0053c357( (fn_00572ac3_elem*)_P, *(const fn_00572ac3_elem*)&_V );
}
};

// The library's vector::reserve for this element.
// FUNCTION: STARFLEETOP 0x0053c444
template<> void std::vector< fn_0053bf12_elem >::reserve( size_type _N )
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
void fn_0053c444_use( std::vector< fn_0053bf12_elem >* elements )
{
	elements->reserve( 1 );
}

#include "unsorted/fn_0045cf63_owner.h"

// HYPOTHESIS: the element of the vector below: 0x18 bytes with a virtual destructor, assigned by
// 0x0045cf63; its real type is not known.
struct fn_0053c4fe_elem
{
	virtual ~fn_0053c4fe_elem();
	fn_0053c4fe_elem& operator=( const fn_0053c4fe_elem& other )
	{
		((fn_0045cf63_owner*)this)->fn_0045cf63( *(const fn_0045cf63_owner*)&other );
		return *this;
	}

	char	pad04[0x14];
};

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fa94.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0053c4fe
template<> std::vector< fn_0053c4fe_elem >::iterator std::vector< fn_0053c4fe_elem >::erase( iterator first, iterator last )
{
	fn_0053c4fe_elem *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0053c4fe_use( std::vector< fn_0053c4fe_elem >& v )
{
	fn_0053c4fe_elem* (std::vector< fn_0053c4fe_elem >::*range_erase)( fn_0053c4fe_elem*, fn_0053c4fe_elem* ) = &std::vector< fn_0053c4fe_elem >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0053c593
void fn_0053c593()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0053c59f
void fn_0053c59f()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0053c5ab
void fn_0053c5ab()
{
	atexit(fn_004bd431);
}
