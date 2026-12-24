// Unit:      unsorted/fn_0053CAB7.cpp
// Functions: 0x0053cab7 to 0x0053cba4, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_00483387_owner.h"
#include "unsorted/tPlayingTeamInfo.h"

// HYPOTHESIS: stands for the vector's out-of-line members, whose class is not recovered.
class fn_0053cb10_owner
{
public:
	int fn_0048340c(int, int);
	void fn_0053cba4(int);
};

namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x0053cb10
tInput& operator>>( tInput& input, std::vector< tPlayingTeamInfo >& value )
{
	((fn_0053cb10_owner*)&value)->fn_0048340c( (int)value.begin(), (int)value.end() );

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	((fn_0053cb10_owner*)&value)->fn_0053cba4( size );

	for( int i = 0; i < size; i++ )
	{
		tPlayingTeamInfo type;
		input >> type;
		((fn_00483387_owner*)&value)->fn_00483387( (int)&type );
	}

	return input;
}

}
