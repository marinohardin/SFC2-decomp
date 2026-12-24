// Unit:      unsorted/nAsyncMapProcedures__tProcessBattle.cpp
// Functions: 0x005b0a7c to 0x005b0a98, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseObject.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/c_004280f1.h"
#include "unsorted/nStoredProcedureArguments__tProcessBattleRequest.h"
#include "unsorted/tMetaMapHex.h"

// HYPOTHESIS: the database object tProcessBattle holds at +0x160, known by its destruction
// alone: a member at +0x48 that 0x0045275f destroys, then the base. No destructor is declared:
// the original stores no vftable there, as for VC6's implicit one.
class fn_005b0a98_object : public nDatabase::tDatabaseObject
{
public:
	c_0045275f field_48;
};

// HYPOTHESIS: RTTI names the class; the members are those its destructor (0x005b0a98) destroys,
// at the offsets it uses. What lies between them is not known.
namespace nAsyncMapProcedures { class tProcessBattle : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tProcessBattle();

	protected:
		nStoredProcedureArguments::tProcessBattleRequest field_44;
		int8u field_70[0x20];
		tMetaMapHex field_90;
		fn_005b0a98_object field_160;
		// HYPOTHESIS: these bytes may be the end of the object above.
		int8u field_1b8[0x20];
		tSmartPtr<tObject_005d3679> field_1d8;
	};
}

// FUNCTION: STARFLEETOP 0x005b0a98
nAsyncMapProcedures::tProcessBattle::~tProcessBattle()
{
}
