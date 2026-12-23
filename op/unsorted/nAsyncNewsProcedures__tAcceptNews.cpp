// Unit:      unsorted/nAsyncNewsProcedures__tAcceptNews.cpp
// Functions: 0x005a5382 to 0x005a5382, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tReportNewsRequest.h"

// HYPOTHESIS: only what the destructor needs is declared: the member at +0x48, after four
// bytes of which nothing is known here.
namespace nAsyncNewsProcedures { class tAcceptNews : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tAcceptNews();

	protected:
		int32 field_44;
		nStoredProcedureArguments::tReportNewsRequest field_48;
	};
}

// FUNCTION: STARFLEETOP 0x005a5382
nAsyncNewsProcedures::tAcceptNews::~tAcceptNews()
{
}
