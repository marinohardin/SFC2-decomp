//	tAIESGOfficer.cpp: tAIESGOfficer, the ship captain's ESG officer.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tAIOfficer.h"
#include "unsorted/tPriorityPowerRequest.h"

// HYPOTHESIS: the bases are inferred from the offsets 0x0051208a reads only.
class tAIESGOfficer : public tAIOfficer, public tPriorityPowerRequest
{
public:
	virtual void vfunction13(int *param_1, int param_2);
	// HYPOTHESIS: a member; returns a float that 0x0051208a discards.
	float fn_00512172();

	char fField24[0x3dc];           // +0x024
	float field_0x400;              // +0x400
};

// FUNCTION: STARFLEETOP 0x0051208a
// HYPOTHESIS: the meaning; the name is the analysis's slot number. Passes the amount at 0x400
// to the power object.
void tAIESGOfficer::vfunction13(int *param_1, int param_2)
{
	fn_00512172();
	field_0x8->fn_005238d7(1, field_0x400, 0, field_0xc, param_1);
}
