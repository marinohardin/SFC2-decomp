#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: the original calls the out-of-line tBuffer::Read (0x00428313)
// Unit:      unsorted/fn_0054D244.cpp
// Functions: 0x0054d244 to 0x0054d5da, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Database/DatabaseObjectUpdate.h"
#include <vector>
#include <new>

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054d279_owner
{
public:
	int fn_0054d279(int a1);
	int fn_0054d28a(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0054d279
int fn_0054d279_owner::fn_0054d279(int a1)
{
	return fn_0054d28a(m_8, 1, a1);
}

// The vector members the stream operator uses are only declared, so that they are called.
template<> std::vector< nDatabase::tDatabaseObjectUpdate >::iterator std::vector< nDatabase::tDatabaseObjectUpdate >::erase( iterator _F, iterator _L );
template<> void std::vector< nDatabase::tDatabaseObjectUpdate >::reserve( size_type _N );

namespace nDataStore
{

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0054d4c0
template<> tInput& operator>>( tInput& input, std::vector< nDatabase::tDatabaseObjectUpdate >& value )
{
	value.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	value.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		nDatabase::tDatabaseObjectUpdate type;
		input >> type;
		// MATCH-ONLY: push_back, called as the claim of its body declares it.
		((fn_0054d279_owner*)&value)->fn_0054d279( (int)&type );
	}

	return input;
}

};

// HYPOTHESIS: the library allocator's construct() instantiation for tDatabaseObjectUpdate.
// FUNCTION: STARFLEETOP 0x0054d5ad
namespace std { template<> inline void _Construct( nDatabase::tDatabaseObjectUpdate* _P, const nDatabase::tDatabaseObjectUpdate& _V )
{
	new ((void*)_P) nDatabase::tDatabaseObjectUpdate( _V );
} }

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void (*fn_0054d5ad_use)( nDatabase::tDatabaseObjectUpdate*, const nDatabase::tDatabaseObjectUpdate& ) = &std::_Construct;
