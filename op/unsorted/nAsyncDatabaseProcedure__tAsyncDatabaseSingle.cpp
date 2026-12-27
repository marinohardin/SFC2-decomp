// Unit:      unsorted/nAsyncDatabaseProcedure__tAsyncDatabaseSingle.cpp
// Functions: 0x0056e792 to 0x0056edb9, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabaseSingle.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/fn_005430ad_owner.h"

// HYPOTHESIS: the owner is unknown; only the string at +0x10 is evidence. This is the destructor that only destroys the
// string.
class fn_0056e863_owner
{
public:
	~fn_0056e863_owner();
	char m_00[0x10];
	std::string m_10;
};

// FUNCTION: STARFLEETOP 0x0056e863
fn_0056e863_owner::~fn_0056e863_owner()
{
}

// HYPOTHESIS: fn_00543bdd is tServCharacter's; it is claimed on fn_005430ad_owner, the
// placeholder class unsorted/fn_00543000.cpp gives the same record, so the character is cast.
// FUNCTION: STARFLEETOP 0x0056ed17
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction65( nDatabase::tID id, bool value )
{
	tServCharacter character;
	vfunction14( id, &character, false );
	( (fn_005430ad_owner*)&character )->fn_00543bdd( value );
	vfunction42( character );
}

// FUNCTION: STARFLEETOP 0x0056edb9
bool nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction66( std::string first, std::string second, std::string third )
{
	return false;
}
