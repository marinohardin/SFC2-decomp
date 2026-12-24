// Unit:      unsorted/fn_0058B394.cpp
// Functions: 0x0058b394 to 0x0058b75f, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "Common/DataStore/Streamable.h"
#include "unsorted/tSpecEntry.h"
#include "unsorted/tFighterSpecEntry.h"
#include "unsorted/tMetaSpecLoader.h"

// The two vector destructors are claimed in unsorted/fn_00588205.cpp.
template<> std::vector< tSpecEntry >::~vector();
template<> std::vector< tFighterSpecEntry >::~vector();

// HYPOTHESIS: a 0x30-byte streamable member with nothing of its own to destroy; its class is not
// known.
class fn_0058b434_member : public nDataStore::tStreamable
{
public:
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

	char pad0c[0x30 - 0x0c];
};

// HYPOTHESIS: the class is not known; only what its destructor destroys is declared.
class fn_0058b434_owner
{
public:
	~fn_0058b434_owner();

	std::vector< tSpecEntry >			field_00;
	std::vector< tFighterSpecEntry >	field_10;
	fn_0058b434_member					field_20;
	tMetaSpecLoader::tMetaSpecSettings	field_50;
};

// FUNCTION: STARFLEETOP 0x0058b434
fn_0058b434_owner::~fn_0058b434_owner()
{
}
