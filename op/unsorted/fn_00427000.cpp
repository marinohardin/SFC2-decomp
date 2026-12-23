// Unit:      unsorted/fn_00427000.cpp
// Functions: 0x00427145 to 0x00427160, 2 in op/UNITS.tsv
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner class, the member at +0x18 and the callee's class
// (tMatchedMission, declared only in another unit) are unknown.
class fn_00427145_Owner {
public:
    char pad[0x18];
    char m18[4];
    fn_00427145_Owner *fn_00427145(fn_00427145_Owner *p);
    void fn_00427160(void *p);
};

// FUNCTION: STARFLEETOP 0x00427145
fn_00427145_Owner *fn_00427145_Owner::fn_00427145(fn_00427145_Owner *p)
{
    // MATCH-ONLY: unused zeroed local the original's frame shows
    volatile int zero = 0;
    p->fn_00427160(m18);
    return p;
}

#include "unsorted/tMatchedMission.h"

// MATCH-ONLY: the library's _Construct for one element of the vector at +0x9c, which that vector's
// copy uses; its one definition is written out in unsorted/fn_00427382.cpp (0x00427a8a).
namespace std
{
void _Construct( tPlayingTeamInfo *_P, const tPlayingTeamInfo& _V );
}

// HYPOTHESIS: the compiler's implicit memberwise copy constructor, written out.
// FUNCTION: STARFLEETOP 0x00427160
tMatchedMission::tMatchedMission( const tMatchedMission& other )
	: nDataStore::tStreamable( other ),
	  field_0c( other.field_0c ),
	  field_1c( other.field_1c ),
	  field_2c( other.field_2c ),
	  field_30( other.field_30 ),
	  field_60( other.field_60 ),
	  field_74( other.field_74 ),
	  field_84( other.field_84 ),
	  field_9c( other.field_9c ),
	  field_ac( other.field_ac ),
	  field_b0( other.field_b0 ),
	  field_b4( other.field_b4 ),
	  field_d4( other.field_d4 ),
	  field_f4( other.field_f4 ),
	  field_f8( other.field_f8 ),
	  field_fc( other.field_fc ),
	  field_10c( other.field_10c ),
	  field_11c( other.field_11c ),
	  field_12c( other.field_12c ),
	  field_130( other.field_130 )
{
}
