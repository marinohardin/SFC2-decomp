// Unit:      unsorted/nSwitch__tGetConnectionIP.cpp
// Functions: 0x00726760 to 0x00726a50, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define DATASTORE_INLINE_NUMBER_WRITE	// MATCH-ONLY: StreamOut inlines the int32 writes
#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the base copy constructor in the throw tables is 0x004283d4
#define EXCEPTION_OUT_OF_LINE_BOUNDS_DTOR	// MATCH-ONLY: the destructor in the throw tables is 0x005b3315
#define DATASTORE_BUFFER_FILE "..\\Common\\DataStore\\DataStoreBuffer.cpp"	// MATCH-ONLY: StreamIn's inlined reads throw with the original's file and line
#include "unsorted/fn_00428430_vector.h"	// MATCH-ONLY: StreamOut calls the game's range insert (0x00428430)
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nSwitch__tGetConnectionIP.h"

// MATCH-ONLY: the library's range insert under a name of its own: StreamOut calls the game's copy
// for its first number and expands the body for its second.
class fn_00726840_vector : public std::vector< byte >
{
public:
	inline void fn_insert( iterator _P, const_iterator _F, const_iterator _L )
	{
		size_type _M = 0;
		std::_Distance( _F, _L, _M );
		if( _End - _Last < _M )
		{
			size_type _N = size() + ( _M < size() ? size() : _M );
			iterator _S = allocator.allocate( _N, (void *)0 );
			iterator _Q = _Ucopy( _First, _P, _S );
			_Q = _Ucopy( _F, _L, _Q );
			_Ucopy( _P, _Last, _Q );
			_Destroy( _First, _Last );
			allocator.deallocate( _First, _End - _First );
			_End = _S + _N;
			_Last = _S + size() + _M;
			_First = _S;
		}
		else if( _Last - _P < _M )
		{
			_Ucopy( _P, _Last, _P + _M );
			_Ucopy( _F + ( _Last - _P ), _L, _Last );
			std::copy( _F, _F + ( _Last - _P ), _P );
			_Last += _M;
		}
		else if( 0 < _M )
		{
			_Ucopy( _Last - _M, _Last, _Last );
			std::copy_backward( _P, _Last - _M, _Last );
			std::copy( _F, _L, _P );
			_Last += _M;
		}
	}
};

// MATCH-ONLY: tBuffer::Write and the writer's operator<<( int32s ) around it.
class fn_00726840_buffer : public nDataStore::tBuffer
{
public:
	inline void fn_write( const byte* data, int32u size )
	{
		( (fn_00726840_vector&)fBuffer ).fn_insert( fBuffer.end(), data, data + size );
	}
};

class fn_00726840_output : public nDataStore::tOutput
{
public:
	inline void fn_write( const byte* data, int32 size )
	{
		( (fn_00726840_buffer*)fBuffer )->fn_write( data, size );
	}
	inline nDataStore::tOutput& fn_write( int32s value )
	{
		fn_write( (const byte*)&value, sizeof( value ) );

		return *this;
	}
};

// FUNCTION: STARFLEETOP 0x00726760
nSwitch::tGetConnectionIP::tGetConnectionIP( const tAddress& address, int32 param_2, int32 param_3 ) :
	field_0c( address ),
	field_54( param_2 ),
	field_58( param_3 )
{
}

// FUNCTION: STARFLEETOP 0x007267f0
nSwitch::tGetConnectionIP::tGetConnectionIP()
{
}

// FUNCTION: STARFLEETOP 0x00726840
void nSwitch::tGetConnectionIP::StreamOut( nDataStore::tOutput& output ) const
{
	( (fn_00726840_output&)( output << field_0c << field_54 ) ).fn_write( field_58 );
}

// MATCH-ONLY: the SDK's inline read; DataStoreInput.h only declares it.
inline nDataStore::tInput& nDataStore::tInput::operator>>( int32s& value )
{
	Read( (byte*)&value, sizeof( value ) );

	return *this;
}

// FUNCTION: STARFLEETOP 0x00726a50
void nSwitch::tGetConnectionIP::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_54 >> field_58;
}
