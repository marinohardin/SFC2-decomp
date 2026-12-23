// Unit:      unsorted/nStoredProcedureArguments__tRequestRemoveBase.cpp
// Functions: 0x0055e8bf to 0x0055e9c7, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/Streamable.h"
#include "unsorted/tCompressedPosition.h"

// HYPOTHESIS: only what the destructor needs is declared: the member at +0x0c.
namespace nStoredProcedureArguments { class tRequestRemoveBase : public nDataStore::tStreamable
	{
	public:
		virtual ~tRequestRemoveBase();

	protected:
		tCompressedPosition field_0c;
	};
}

// FUNCTION: STARFLEETOP 0x0055e966
nStoredProcedureArguments::tRequestRemoveBase::~tRequestRemoveBase()
{
}
