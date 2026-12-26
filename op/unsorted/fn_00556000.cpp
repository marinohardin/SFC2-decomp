// Unit:      unsorted/fn_00556000.cpp
// Functions: 0x00556552 to 0x0055664e, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the copy in fn_00428313.cpp (0x00428313)
#include "unsorted/tSpecEntry.h"
#include "Common/Database/DatabaseID.h"

#include "unsorted/fn_00556552_owner.h"










// FUNCTION: STARFLEETOP 0x00556552
nDatabase::tID fn_00556552_owner::fn_00556552() const
{
	return m_28;
}

// FUNCTION: STARFLEETOP 0x0055657f
int tSpecEntry::fn_0055657f()
{
	return field_0x38;
}

#include "unsorted/fn_00556583_owner.h"









// FUNCTION: STARFLEETOP 0x00556583
int fn_00556583_owner::fn_00556583()
{
	return m_3c;
}

#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_005717f7_vector.h"

class tObject;
class fn_00534461_entry;
template<> inline std::vector< tObject* >::iterator std::vector< tObject* >::erase( iterator _F, iterator _L );
// Defined below (0x0055664e).
template<> void std::vector< float >::reserve( size_type _N );

// MATCH-ONLY: hands the call in the stream reader below on to the vector's reserve.
class fn_0055664e_owner
{
public:
	void fn_0055664e( unsigned int count ) { ((std::vector< float >*)this)->reserve( count ); }
};

// HYPOTHESIS: the class is unknown; only the double the getter returns is declared.
class fn_00556587_owner
{
public:
	double fn_00556587();

	char m_00[0x40];
	double m_40;
};

// FUNCTION: STARFLEETOP 0x00556587
double fn_00556587_owner::fn_00556587()
{
	return m_40;
}

// FUNCTION: STARFLEETOP 0x0055658b
const nDatabase::tID& tShip::fn_0055658b() const
{
	return field_0x48;
}

// HYPOTHESIS: the SDK's template stream operators for vectors, instanced for a vector of floats
// held as fn_005717f7_vector; the bodies are the templates'.
// FUNCTION: STARFLEETOP 0x0055658f
nDataStore::tOutput& fn_0055658f( nDataStore::tOutput& output, const fn_005717f7_vector& value )
{
	int32u size = value.m_first == 0 ? 0 : value.m_last - value.m_first;
	output.Write( (const byte*)&size, sizeof( size ) );

	for( void** i = value.m_first; i != value.m_last; i++ )
	{
		output << *(const float*)i;
	}

	return output;
}

// MATCH-ONLY: the erase and push_back the linker kept are those of vectors of pointers.
// FUNCTION: STARFLEETOP 0x005565e9
nDataStore::tInput& fn_005565e9( nDataStore::tInput& input, fn_005717f7_vector& value )
{
	((std::vector< tObject* >*)&value)->erase( (tObject**)value.m_first, (tObject**)value.m_last );

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	((fn_0055664e_owner*)&value)->fn_0055664e( size );

	for( int i = 0; i < size; i++ )
	{
		float type;
		input >> type;
		((std::vector< fn_00534461_entry* >*)&value)->push_back( *(fn_00534461_entry**)&type );
	}

	return input;
}

// The library's vector::reserve for the floats that the reader above fills.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0055664e
template<> void std::vector< float >::reserve( size_type _N )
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
