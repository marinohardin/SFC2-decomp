//	tAIPhaserOfficer.cpp: tAIPhaserOfficer, the ship captain's phaser officer.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tAIOfficer.h"
#include "unsorted/tPriorityPowerRequest.h"

// HYPOTHESIS: the bases are inferred from the offsets 0x00512c58 reads only.
class tAIPhaserOfficer : public tAIOfficer, public tPriorityPowerRequest
{
public:
	virtual void vfunction13(int *param_1, int param_2);
	// HYPOTHESIS: a member; returns a float that 0x00512c58 discards.
	float fn_00512d7e();

	char fField24[0x3f8];           // +0x024
	float field_0x41c;              // +0x41c
};

// FUNCTION: STARFLEETOP 0x00512c58
// HYPOTHESIS: the meaning; the name is the analysis's slot number. Passes the amount at 0x41c
// to the power object.
void tAIPhaserOfficer::vfunction13(int *param_1, int param_2)
{
	fn_00512d7e();
	field_0x8->fn_005238d7(0, field_0x41c, 0, field_0xc, param_1);
}
