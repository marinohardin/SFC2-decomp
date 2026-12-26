//	tHelmOfficerSystem.h: tHelmOfficerSystem, the helm officer.
// Evidence:  class (RTTI; functions 0x0043b959 to 0x0043c076; original file unknown)

#ifndef tHelmOfficerSystem_h
#define tHelmOfficerSystem_h 1

#include "unsorted/tOfficerSystem.h"
#include "unsorted/tValueBase.h"

// HYPOTHESIS: only the members its functions touch; names and types are unknown. The three
// functions with no vftable reference are taken to be members because they lie among this
// class's functions and use its offsets.
class tHelmOfficerSystem : public tOfficerSystem
{
public:
	tHelmOfficerSystem(fn_owner_type* pOwner, tIndividualShipSystem* pGroup, const tShipSystemEntry* pEntry, int nFlag);
	virtual void vfunction39(float param_1);
	virtual void vfunction100(long param_1);
	void fn_0043bb91(int param_1);
	void fn_0043bdb6(bool param_1);
	int fn_0043bfc1();
	void fn_0043bfd7();	// sets field_b1 and reports it
	void fn_0043bff8();
	void fn_0043c020();
	// HYPOTHESIS: a member of this class, from its offsets and calls; no caller is known. It steps
	// the manoeuvre 0x0043bdb6 starts by the elapsed time.
	void fn_0043c108(float param_1);
	// HYPOTHESIS: returns a float 0x0043bdb6 stores in field_d0.
	float fn_0043c50f();
	// HYPOTHESIS: both return a float; 0x00517f6e uses the first as a fraction up to 1.
	float fn_0043c547();
	float fn_0043beed();
	float fn_0043bf5e();
	// HYPOTHESIS: 0x0043bdb6 calls 0x0043c6d6 on this with no argument; the symbol table's name
	// for the address (tNetMsg_kMoveInDirection's constructor or destructor) does not fit that.
	void fn_0043c6d6();
	// HYPOTHESIS: taken to be the helm officer's, as the functions around it are; it queues a
	// break down message.
	void fn_0043c653(char param_1);
	// HYPOTHESIS: 0x0048a9c1 calls these on the ship's helm officer with no argument, one for each
	// of the helm panel's controls.
	void fn_0043c6aa();
	void fn_0043c6b5();
	void fn_0043c6c0();
	void fn_0043c6cb();
	// HYPOTHESIS: 0x004498e2 calls it on this class when a mode message sets mode 10.
	void fn_0043c5ca();
	// HYPOTHESIS: the argument's type; sends a mode message with mode 0.
	void fn_0043c60e(char param_1);
	virtual float vfunction72();
	// vftable slot 75 (body at 0x0043c076).
	virtual float vfunction76(float param_1, float param_2);

	char field_b0;
	char field_b1;
	char field_b2;
	char pad_b3;
	float field_b4;
	char field_b8;
	char pad_b9[3];
	float field_bc;
	// HYPOTHESIS: a level 0x0043bbb7 raises with time, up to 0.3333.
	float field_c0;
	// HYPOTHESIS: the captain's rank raises or lowers it by a sixth.
	float field_c4;
	bool field_c8;
	char pad_c9[3];
	float field_cc;
	float field_d0;
	float field_d4;
	float field_d8;
	char pad_dc[0xe0 - 0xdc];
	float field_e0;
	float field_e4;
	float field_e8;
	char field_ec;
	char field_ed;
	char pad_ee[0xf0 - 0xee];
	// A time: 0x0043c5ca stores the clock at 0x0090bef0 plus 0.5.
	double field_f0;
	char field_f8;
	char pad_f9[3];
	// HYPOTHESIS: a pending turn, 0 to 4, or -1 for none; 0x0043bbb7 sends it as a heading.
	int field_fc;
	tMinMaxFloat field_100;
	tValue<float> field_124;
	int field_140;
	int field_144;
};

#endif	// tHelmOfficerSystem_h
