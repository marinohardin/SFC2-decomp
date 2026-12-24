// Unit:      unsorted/fn_00535998.cpp
// Functions: 0x00535998 to 0x00535de0, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_READ_INT32U
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in fn_00428313.cpp
#include <vector>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/fn_00463046_owner.h"
#include "unsorted/tShipStrength.h"

namespace nDataStore
{

// MATCH-ONLY: operator>>( int32u& ) is declared inline in Common/DataStore, so the compiler emits its
// out-of-line copy (0x00535998) only for a use it cannot inline; this pointer is that use.
tInput& (tInput::*gEmitInputReadInt32u)( int32u& ) = &tInput::operator>>;

// HYPOTHESIS: the linker folded the 4-byte readers here; tPlayingTeamInfo::StreamIn (0x0053e70e)
// calls it as the int32u one, which it also expands inline.
// FUNCTION: STARFLEETOP 0x00535998
tInput& tInput::operator>>( int32u& value )
{
	Read( (byte*)&value, sizeof( value ) );

	return *this;
}

// HYPOTHESIS: the element is tShipStrength, as for the input operator at 0x00535d1b.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00535cc2
template<> tOutput& operator<<( tOutput& output, const std::vector< tShipStrength >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< tShipStrength >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00535a23_owner
{
public:
	int fn_00535a23(int a1, int a2);
	int fn_00535c7d(int, int);
	int fn_00535a47(int, int, int);
	void fn_00535de0(int);

	char	pad00[0x4];
	int	m_4;
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x00535a23
int fn_00535a23_owner::fn_00535a23(int a1, int a2)
{
	fn_00535c7d(m_4, m_8);
	return fn_00535a47(m_4, a1, a2);
}

// HYPOTHESIS: the input operator of a vector of tShipStrength; the vector's out-of-line members
// keep the names of the shape-only classes that hold them.
// FUNCTION: STARFLEETOP 0x00535d1b
nDataStore::tInput& fn_00535d1b( nDataStore::tInput& input, std::vector< tShipStrength >& value )
{
	((fn_00535a23_owner*)&value)->fn_00535c7d( (int)value.begin(), (int)value.end() );

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	((fn_00535a23_owner*)&value)->fn_00535de0( size );

	for( int i = 0; i < size; i++ )
	{
		tShipStrength type;
		input >> type;
		((fn_00463046_owner*)&value)->fn_00463046( (int)&type );
	}

	return input;
}
