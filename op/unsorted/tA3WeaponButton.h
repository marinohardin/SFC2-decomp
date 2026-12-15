#ifndef UNSORTED_TA3WEAPONBUTTON_H
#define UNSORTED_TA3WEAPONBUTTON_H

#include "unsorted/tValueBtn.h"

class fn_004d6863_owner;

// HYPOTHESIS: RTTI puts tVarImageBtn between this class and tValueBtn; tVarImageBtn has no shared
// declaration yet, so the members at +0x17c and +0x180 are declared here though the analysis puts
// the byte in tVarImageBtn's part. Slots 1 to 47 are tControl's (tControl.h); vfunction48 to
// vfunction50 only hold the vftable positions up to vfunction51 (slot 50, which tA3WeaponButton's
// 0x004d683d calls); their signatures are not known.
class tA3WpPnlBtn : public tValueBtn
{
public:
	virtual void vfunction48();
	virtual void vfunction49();
	virtual void vfunction50();
	virtual void vfunction51( int n );
	// HYPOTHESIS: 0x004c9b48 (ret 4) overrides tControl's slot 42, which takes a tPoint; its
	// definition still takes an int, so it is declared last, past the slots it would move.
	virtual void vfunction43( int n );

	bool field_17c;
	int field_180;
	fn_004d6863_owner *field_184;
};

// HYPOTHESIS: only the constructor and destructor are declared. The destructor at 0x004d6078 shows that
// this class derives from tVarImageBtn and has a second vftable at +0x110; tVarImageBtn has no shared
// declaration yet, so the class is declared on tValueBtn, tVarImageBtn's base, and filled to +0x1fc.
class tWeaponButtonBase : public tValueBtn
{
public:
	tWeaponButtonBase();
	virtual ~tWeaponButtonBase();

	char field_17c_base[0x1fc - 0x17c];
};

class tA3WeaponButton : public tWeaponButtonBase
{
public:
	tA3WeaponButton();
	virtual ~tA3WeaponButton();
	void fn_004d683d(int param_1, int param_2);

	int field_1fc;
	int field_200;
	// The constructor at 0x004d6033 clears ten pointers.
	tA3WpPnlBtn *field_204[10];
	bool field_22c;
	int field_230;
	int field_234;
	// HYPOTHESIS: as many entries as field_204.
	int field_238[10];
};

#endif
