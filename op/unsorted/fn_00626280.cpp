// Unit:      unsorted/fn_00626280.cpp
// Functions: 0x00626280 to 0x00626750, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include <vector>

// Defined below, in address order; declared here because operator=, reserve and insert use them first.
template<> inline std::vector<unsigned short>::size_type std::vector<unsigned short>::capacity() const;
template<> inline std::vector<unsigned short>::size_type std::vector<unsigned short>::size() const;
template<> inline std::vector<unsigned short>::iterator std::vector<unsigned short>::_Ucopy( const_iterator first, const_iterator last, iterator place );
namespace std
{
template<> inline unsigned short *copy( const unsigned short *first, const unsigned short *last, unsigned short *place );
template<> inline void _Construct( unsigned short *place, const unsigned short &value );
}

// The library's own bodies, written out so that the annotations have a definition to sit on.
// FUNCTION: STARFLEETOP 0x00626280
template<> inline std::vector<unsigned short>& std::vector<unsigned short>::operator=( const std::vector<unsigned short>& other )
{
	if ( this == &other )
		;
	else if ( other.size() <= size() )
	{
		iterator end = std::copy( other.begin(), other.end(), _First );
		_Destroy( end, _Last );
		_Last = _First + other.size();
	}
	else if ( other.size() <= capacity() )
	{
		const_iterator middle = other.begin() + size();
		std::copy( other.begin(), middle, _First );
		_Ucopy( middle, other.end(), _Last );
		_Last = _First + other.size();
	}
	else
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = allocator.allocate( other.size(), (void *)0 );
		_Last = _Ucopy( other.begin(), other.end(), _First );
		_End = _Last;
	}
	return ( *this );
}

// FUNCTION: STARFLEETOP 0x00626400
template<> inline void std::vector<unsigned short>::reserve( size_type count )
{
	if ( capacity() < count )
	{
		iterator start = allocator.allocate( count, (void *)0 );
		_Ucopy( _First, _Last, start );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = start + count;
		_Last = start + size();
		_First = start;
	}
}

// FUNCTION: STARFLEETOP 0x006264a0
template<> inline std::vector<unsigned short>::size_type std::vector<unsigned short>::capacity() const
{
	return ( _First == 0 ? 0 : _End - _First );
}

// FUNCTION: STARFLEETOP 0x006264c0
template<> inline std::vector<unsigned short>::size_type std::vector<unsigned short>::size() const
{
	return ( _First == 0 ? 0 : _Last - _First );
}

// FUNCTION: STARFLEETOP 0x006264e0
template<> inline void std::vector<unsigned short>::insert( iterator position, const_iterator first, const_iterator last )
{
	size_type count = 0;
	_Distance( first, last, count );
	if ( _End - _Last < count )
	{
		size_type length = size() + ( count < size() ? size() : count );
		iterator start = allocator.allocate( length, (void *)0 );
		iterator next = _Ucopy( _First, position, start );
		next = _Ucopy( first, last, next );
		_Ucopy( position, _Last, next );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = start + length;
		_Last = start + size() + count;
		_First = start;
	}
	else if ( _Last - position < count )
	{
		_Ucopy( position, _Last, position + count );
		_Ucopy( first + ( _Last - position ), last, _Last );
		std::copy( first, first + ( _Last - position ), position );
		_Last += count;
	}
	else if ( 0 < count )
	{
		_Ucopy( _Last - count, _Last, _Last );
		std::copy_backward( position, _Last - count, _Last );
		std::copy( first, last, position );
		_Last += count;
	}
}

// FUNCTION: STARFLEETOP 0x006266f0
template<> inline std::vector<unsigned short>::iterator std::vector<unsigned short>::_Ucopy( const_iterator first, const_iterator last, iterator place )
{
	for ( ; first != last; ++place, ++first )
		allocator.construct( place, *first );
	return ( place );
}

namespace std
{
// FUNCTION: STARFLEETOP 0x00626720
template<> inline unsigned short *copy( const unsigned short *first, const unsigned short *last, unsigned short *place )
{
	for ( ; first != last; ++place, ++first )
		*place = *first;
	return ( place );
}

// FUNCTION: STARFLEETOP 0x00626750
template<> inline void _Construct( unsigned short *place, const unsigned short &value )
{
	new ( static_cast<void *>( place ) ) unsigned short( value );
}
}

// MATCH-ONLY: makes this unit emit the eight instances above. Not a function of the original.
#pragma inline_depth( 0 )
class fn_emit_006266f0 : public std::vector<unsigned short>
{
public:
	void Emit( const unsigned short *first, const unsigned short *last, unsigned short *place )
	{
		_Ucopy( first, last, place );
		std::copy( first, last, place );
	}
};

void fn_emit_00626720( fn_emit_006266f0 *values, unsigned short *place )
{
	values->Emit( place, place, place );
}

void fn_emit_00626280( std::vector<unsigned short> *values, unsigned short *place, const unsigned short &value )
{
	*values = *values;
	values->reserve( 0 );
	values->capacity();
	values->size();
	values->insert( place, place, place );
	std::_Construct( place, value );
}
#pragma inline_depth()
