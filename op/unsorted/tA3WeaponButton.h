#ifndef UNSORTED_TA3WEAPONBUTTON_H
#define UNSORTED_TA3WEAPONBUTTON_H

#include "unsorted/tVarImageBtn.h"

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

// HYPOTHESIS: only part of the class is declared. 0x004d57ba overrides tVariableBtn's slot 53
// and reads tSystemButton's +0x184 and tVariableBtn's +0x190 to +0x198, so the class is declared
// on tVariableBtn (the destructor at 0x004d6078 shows a second vftable at +0x110) and filled to
// +0x1fc. 0x004d572f's slot 48 (+0xc0) is tSystemButton's vfunction49.
class tWeaponButtonBase : public tVariableBtn
{
public:
	tWeaponButtonBase();
	virtual ~tWeaponButtonBase();
	// 0x004d546e (ret 4): the override of tVarImageBtn's slot 47.
	virtual void vfunction48( int arg );
	// 0x004d57ba (ret 4): the override of tVariableBtn's slot 53.
	virtual void vfunction54( int n );
	// HYPOTHESIS: slot 55; 0x004d6341 passes it one integer of the weapon's stat.
	virtual void vfunction56( int n );
	virtual void vfunction57( int index, float value );
	virtual void vfunction58( float value );
	virtual void vfunction59( float value );
	virtual void vfunction60( bool state );
	// HYPOTHESIS: slot 60; 0x004d57ba calls it with no argument.
	virtual void vfunction61();

	float field_19c;	// the image's width (0x004d554e); 0x004d61cd scales the charge bar by it
	float field_1a0;	// the image's height (0x004d554e)
	// HYPOTHESIS: the array's length; 0x004d5706 indexes it and 0x004d5887 writes +0x1b8.
	float field_1a4[5];
	float field_1b8;
	float field_1bc;	// 0x004d572f's level
	char field_1c0[0x1c4 - 0x1c0];
	bool field_1c4;
	char field_1c5[0x1c8 - 0x1c5];
	c_tScrollBar_FieldA8 *field_1c8;
	c_tScrollBar_FieldA8 *field_1cc;
	int field_1d0;	// HYPOTHESIS: the type; 0x004d56e5 only tests it for 0
	char field_1d4[0x1fc - 0x1d4];	// HYPOTHESIS: the name of the button's asset (0x004d554e)
};

class tA3WeaponButton : public tWeaponButtonBase
{
public:
	tA3WeaponButton();
	virtual ~tA3WeaponButton();
	// 0x004d6341: tNotifiee's slot 0, on the part at +0x110.
	virtual void vfunction1( long param_1 );
	virtual void vfunction8( const tRect *area );
	// 0x004d608d (ret 4): the override of tVarImageBtn's slot 47.
	virtual void vfunction48( int arg );
	virtual void vfunction54( int n );
	// HYPOTHESIS: slot 61, the first after tWeaponButtonBase's.
	virtual void vfunction62( const char *first, const char *second );
	// HYPOTHESIS: slot 62; the argument is the one 0x004d6341 passes.
	virtual void vfunction63( int n );
	// HYPOTHESIS: slot 63, which 0x004d6341 calls for each of the stat's ten values, is
	// 0x004d683d, declared below as a plain member; the two declarations should become this one.
	virtual void vfunction64( int index, int n );
	void fn_004d683d(int param_1, int param_2);

	int field_1fc;
	int field_200;
	// The constructor at 0x004d6033 clears ten pointers.
	tA3WpPnlBtn *field_204[10];
	// HYPOTHESIS: a short name; 0x004d6449 copies three characters into it.
	char field_22c[4];
	int field_230;
	int field_234;
	// HYPOTHESIS: as many entries as field_204.
	int field_238[10];
};

#endif
