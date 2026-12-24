#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: the original calls the out-of-line tBuffer::Read (0x00428313)
// Unit:      unsorted/fn_00557C15.cpp
// Functions: 0x00557c15 to 0x00557e2a, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/fn_0055809f_Record.h"
#include "unsorted/nStoredProcedureArguments__tCreateShipsRequest.h"
#include "unsorted/tMetaSpecLoader.h"
#include <vector>

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00557dc2_owner
{
public:
	int fn_00557dc2(int a1);
	int fn_00557e2a(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// The vector members the stream operator uses are only declared, so that they are called.
template<> std::vector< tMetaSpecLoader::tCreateShipParams >::iterator std::vector< tMetaSpecLoader::tCreateShipParams >::erase( iterator _F, iterator _L );
template<> void std::vector< tMetaSpecLoader::tCreateShipParams >::reserve( size_type _N );

// FUNCTION: STARFLEETOP 0x00557c15
nDataStore::tOutput& fn_00557c15( nDataStore::tOutput& output, const fn_005578b0_Vector& value )
{
	// MATCH-ONLY: the request's vector, read as the standard vector it probably is.
	const std::vector< tMetaSpecLoader::tCreateShipParams >& params = *(const std::vector< tMetaSpecLoader::tCreateShipParams >*)&value;

	int32u size = params.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< tMetaSpecLoader::tCreateShipParams >::const_iterator i = params.begin();
		 i != params.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

namespace nDataStore
{

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00557c6e
template<> tInput& operator>>( tInput& input, std::vector< tMetaSpecLoader::tCreateShipParams >& value )
{
	value.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	value.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		tMetaSpecLoader::tCreateShipParams type;
		input >> type;
		// MATCH-ONLY: push_back, called as the claim of its body declares it.
		((fn_00557dc2_owner*)&value)->fn_00557dc2( (int)&type );
	}

	return input;
}

};

// FUNCTION: STARFLEETOP 0x00557dc2
int fn_00557dc2_owner::fn_00557dc2(int a1)
{
	return fn_00557e2a(m_8, 1, a1);
}

// HYPOTHESIS: the element's assignment is the function at 0x0055809f, claimed on a placeholder
// record.
// MATCH-ONLY: a stand-in element, so that the library's copy calls that function.
struct fn_00557dd3_Element
{
	fn_00557dd3_Element& operator=( const fn_00557dd3_Element& other )
	{
		((fn_0055809f_Record*)this)->fn_0055809f( (const fn_0055809f_Record*)&other );
		return *this;
	}

	char	pad00[0x24];
};

// The library's vector::erase of a range for this element.
// FUNCTION: STARFLEETOP 0x00557dd3
template<> std::vector< tMetaSpecLoader::tCreateShipParams >::iterator std::vector< tMetaSpecLoader::tCreateShipParams >::erase( iterator _F, iterator _L )
{
	iterator _S = (iterator)copy( (fn_00557dd3_Element*)_L, (fn_00557dd3_Element*)end(), (fn_00557dd3_Element*)_F );
	_Destroy( _S, end() );
	_Last = _S;
	return _F;
}
