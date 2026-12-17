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

// HYPOTHESIS: only part of the class is declared. The destructor at 0x004d6078 shows that
// this class derives from tVarImageBtn and has a second vftable at +0x110; tVarImageBtn has no shared
// declaration yet, so the class is declared on tValueBtn, tVarImageBtn's base, and filled to +0x1fc.
class tWeaponButtonBase : public tValueBtn
{
public:
	tWeaponButtonBase();
	virtual ~tWeaponButtonBase();
	// HYPOTHESIS: vftable slots, declared virtual without the ones before them, so these do not
	// hold their slot positions.
	// HYPOTHESIS: slots 47 and 48 (0x004d572f calls +0xc0 with a bool), declared as tA3WpPnlBtn
	// declares them; the class that introduces them is not known.
	virtual void vfunction48();
	virtual void vfunction49( bool state );
	virtual void vfunction57( int index, float value );
	virtual void vfunction58( float value );
	virtual void vfunction59( float value );
	virtual void vfunction60( bool state );

	bool field_17c;	// HYPOTHESIS: tVarImageBtn's byte; 0x004d572f tests it
	char field_17d[0x184 - 0x17d];
	int field_184;	// 0x004d572f acts only when it is 1
	char field_188[0x190 - 0x188];
	int field_190;	// 0x004d572f stores 0xd or 0 after slot 48
	char field_194[0x1a4 - 0x194];
	// HYPOTHESIS: the array's length; 0x004d5706 indexes it and 0x004d5887 writes +0x1b8.
	float field_1a4[5];
	float field_1b8;
	float field_1bc;	// 0x004d572f's level
	char field_1c0[0x1c4 - 0x1c0];
	bool field_1c4;
	char field_1c5[0x1d0 - 0x1c5];
	int field_1d0;	// HYPOTHESIS: the type; 0x004d56e5 only tests it for 0
	char field_1d4[0x1fc - 0x1d4];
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
