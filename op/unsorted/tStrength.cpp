// Unit:      unsorted/tStrength.cpp
// Functions: 0x005355b0 to 0x00535782, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy (0x00428313)
#include "unsorted/tStrength.h"
#include "unsorted/fn_004630dd_insert.h"
#include "unsorted/fn_00463046_owner.h"
#include "unsorted/fn_00535a23_owner.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

namespace nDataStore
{
template<> tOutput& operator<<( tOutput& output, const std::vector< tShipStrength >& value );
}

nDataStore::tInput& fn_00535d1b( nDataStore::tInput& input, std::vector< tShipStrength >& value );

// MATCH-ONLY: the library member claimed at 0x00535c7d, by a name of its own: named as the library's, VC6 would emit a second copy here.
struct fn_00535c7d_owner : public std::vector<tShipStrength>
{
	iterator fn_00535c7d( iterator _F, iterator _L );
	void clear() { fn_00535c7d( begin(), end() ); }
};

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global not identified yet; 0x004bd431 is its destructor.
// FUNCTION: STARFLEETOP 0x005355a4
void fn_005355a4()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005355b0
tStrength::tStrength()
{
	( (fn_00535c7d_owner*)&field_0x14 )->clear();

	field_0xc = 0;
	field_0x10 = 0;
}

// FUNCTION: STARFLEETOP 0x0053560a
tStrength& tStrength::operator=(const tStrength &other)
{
	if (this != &other)
	{
		field_0xc = other.field_0xc;
		field_0x10 = other.field_0x10;
		// MATCH-ONLY: the vector's assign is reached through the name claimed at 0x00535a23.
		((fn_00535a23_owner*)&field_0x14)->fn_00535a23( (int)other.field_0x14.begin(), (int)other.field_0x14.end() );
	}

	return *this;
}

// MATCH-ONLY: the library member claimed at 0x005359b6, by a name of its own: named as the library's, VC6 would emit a second copy here.
struct fn_005359b6_owner { void fn_005359b6( unsigned int count, const tShipStrength& value ); };

// FUNCTION: STARFLEETOP 0x00535635
tStrength::tStrength(std::vector<tShipStrength> ships)
{
	for (std::vector<tShipStrength>::iterator it = ships.begin(); it != ships.end(); ++it)
	{
		// MATCH-ONLY: push_back is reached through the folded copy claimed at 0x00463046.
		((fn_00463046_owner*)&field_0x14)->fn_00463046((int)&*it);
	}

	if (ships.size() == 0)
	{
		field_0x10 = 0;
		field_0xc = 0;
	}
	else
	{
		field_0xc = 1;
		if (ships.size() > 3)
		{
			((fn_005359b6_owner*)&ships)->fn_005359b6( 3, tShipStrength() );
			field_0x10 = 3;
		}
		else
		{
			field_0x10 = ships.size();
		}
	}
}

// FUNCTION: STARFLEETOP 0x00529bf7
// FUNCTION: STARFLEETOP 0x00535701
tStrength::~tStrength()
{
	( (fn_00535c7d_owner*)&field_0x14 )->clear();
}

// HYPOTHESIS: the two longs are written through the long operator, which the linker folded
// with the float one.
// FUNCTION: STARFLEETOP 0x00535756
void tStrength::StreamOut(nDataStore::tOutput& output) const
{
	output << field_0xc << field_0x10;
	nDataStore::operator<<( output, field_0x14 );
}

// HYPOTHESIS: the two longs are read through the int32u operator.
// FUNCTION: STARFLEETOP 0x00535782
void tStrength::StreamIn(nDataStore::tInput& input)
{
	input >> *(int32u*)&field_0xc >> *(int32u*)&field_0x10;
	fn_00535d1b( input, field_0x14 );
}
