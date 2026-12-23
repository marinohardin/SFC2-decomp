// Unit:      unsorted/nStoredProcedureArguments__tGetAuctionShipsRequest__tGetAuctionShipsResponse.cpp
// Functions: 0x00556797 to 0x00556850, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"

void __fastcall fn_00556ab0(void *object);

// HYPOTHESIS: a container that 0x00556ab0 destroys; its type and size are not known.
struct fn_00556ab0_Member
{
	char field_00[0x10];
	~fn_00556ab0_Member() { fn_00556ab0( this ); }
};

// HYPOTHESIS: only what the destructor needs is declared: the member at +0x10.
namespace nStoredProcedureArguments { class tGetAuctionShipsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetAuctionShipsResponse : public nSwitch::tResponse
		{
		public:
			fn_00556ab0_Member field_10;
		};
	};
}

// MATCH-ONLY: never called; the copy installs the vtable, which makes VC6 emit the implicit
// destructor with the member's destructor inlined.
typedef nStoredProcedureArguments::tGetAuctionShipsRequest::tGetAuctionShipsResponse fn_005567fc_Response;

fn_005567fc_Response* fn_005567fc_use( const fn_005567fc_Response& response )
{
	return new fn_005567fc_Response( response );
}

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x005567fc ??1tGetAuctionShipsResponse@tGetAuctionShipsRequest@nStoredProcedureArguments@@UAE@XZ
