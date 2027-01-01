// Unit:      unsorted/tFile.cpp
// Functions: 0x00759630 to 0x00759850, 12 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define FN_00757310_VECTOR_ASSIGN
#include "unsorted/fn_00757310_vector.h"
#include "Tiger/tFile.h"

// The library's construct helper, out of line in the original (0x00759e20).
namespace std { template<> void _Construct( tDir* _P, const tDir& _V ); }

// The sized reads and writes: each one calls the virtual function of its C type.
// FUNCTION: STARFLEETOP 0x00759630
unsigned char tFile::mRead32s( long* value )
{
	return mReadLong( value );
}

// FUNCTION: STARFLEETOP 0x00759640
unsigned char tFile::mRead32u( unsigned long* value )
{
	return mReadUlong( value );
}

// FUNCTION: STARFLEETOP 0x00759650
unsigned char tFile::mRead16s( short* value )
{
	return mReadShort( value );
}

// FUNCTION: STARFLEETOP 0x00759660
std::vector<tDir>& std::vector<tDir>::operator=( const std::vector<tDir>& _X )
{
	if( this == &_X )
		;
	else if( _X.size() <= size() )
	{
		iterator _S = std::copy( _X.begin(), _X.end(), _First );
		_Destroy( _S, _Last );
		_Last = _First + _X.size();
	}
	else if( _X.size() <= capacity() )
	{
		const_iterator _S = _X.begin() + size();
		std::copy( _X.begin(), _S, _First );
		_Ucopy( _S, _X.end(), _Last );
		_Last = _First + _X.size();
	}
	else
	{
		_Destroy( _First, _Last );
		_Alloc.deallocate( _First, _End - _First );
		_First = _Alloc.allocate( _X.size(), (void*)0 );
		_Last = _Ucopy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x007597e0
unsigned char tFile::mRead16u( unsigned short* value )
{
	return mReadUshort( value );
}

// FUNCTION: STARFLEETOP 0x007597f0
unsigned char tFile::mRead8s( signed char* value )
{
	return mReadChar( (char*)value );
}

// FUNCTION: STARFLEETOP 0x00759800
unsigned char tFile::mRead8u( unsigned char* value )
{
	return mReadByte( value );
}

// FUNCTION: STARFLEETOP 0x00759810
unsigned char tFile::mWrite32s( long* value )
{
	return mWriteLong( value );
}

// FUNCTION: STARFLEETOP 0x00759820
unsigned char tFile::mWrite32u( unsigned long* value )
{
	return mWriteUlong( value );
}

// FUNCTION: STARFLEETOP 0x00759830
unsigned char tFile::mWrite16s( short* value )
{
	return mWriteShort( value );
}

// FUNCTION: STARFLEETOP 0x00759840
unsigned char tFile::mWrite16u( unsigned short* value )
{
	return mWriteUshort( value );
}

// FUNCTION: STARFLEETOP 0x00759850
unsigned char tFile::mWrite8s( signed char* value )
{
	return mWriteChar( (char*)value );
}
