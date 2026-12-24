// Unit:      unsorted/nAsyncMapProcedures__tGetPoliticalTensionMatrixForUpdate.cpp
// Functions: 0x005ac6b4 to 0x005ac6d0, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest.h"

namespace nAsyncMapProcedures { class tGetPoliticalTensionMatrixForUpdate; }

// Name from the exe's RTTI. Defined by its qualified name: nAsyncDatabaseProcedure has a class
// of the same name.
class nAsyncMapProcedures::tGetPoliticalTensionMatrixForUpdate : public nSwitch::tAsyncProcedure
{
public:
	virtual ~tGetPoliticalTensionMatrixForUpdate();

protected:
	// HYPOTHESIS: the member types follow the destructor, as in tUpdatePoliticalTensionMatrix.
	tSmartPtr<tObject_005d3679> field_44;
	nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest field_48;
};

// FUNCTION: STARFLEETOP 0x005ac6b4
// FUNCTION: STARFLEETOP 0x005ac6d0
nAsyncMapProcedures::tGetPoliticalTensionMatrixForUpdate::~tGetPoliticalTensionMatrixForUpdate()
{
}
