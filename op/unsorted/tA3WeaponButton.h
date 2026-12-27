#ifndef UNSORTED_TA3WEAPONBUTTON_H
#define UNSORTED_TA3WEAPONBUTTON_H

#include "unsorted/tVarImageBtn.h"

class tA3WeaponButton;
class tArcButton;
class tVarButtonGroup;

// RTTI puts tVarImageBtn between this class and tValueBtn. Slots 1 to 47 are tVarImageBtn's
// (tVarImageBtn.h), up to vfunction50; vfunction51 is slot 50, which tA3WeaponButton's
// 0x004d683d calls.
// Object size 0x188: 0x004c9a43 allocates it and holds the constructor inline.
class tA3WpPnlBtn : public tVarImageBtn
{
public:
	tA3WpPnlBtn() : field_184( 0 ) {}
	virtual void vfunction51( int n );
	// 0x004c9aa4 (slot 51): 0x004d6501 passes it the button's index and the weapon button it
	// belongs to.
	virtual void vfunction52( int index, tA3WeaponButton *button );
	// HYPOTHESIS: 0x004c9b48 (ret 4) overrides tControl's slot 42, which takes a tPoint; its
	// definition still takes an int, so it is declared last, past the slots it would move.
	virtual void vfunction43( int n );

	int field_180;
	tA3WeaponButton *field_184;	// HYPOTHESIS: the weapon button vfunction52 is given
};

// HYPOTHESIS: only part of the class is declared. 0x004d57ba overrides tVariableBtn's slot 53
// and reads tSystemButton's +0x184 and tVariableBtn's +0x190 to +0x198, so the class is declared
// on tVariableBtn (the destructor at 0x004d6078 shows a second vftable at +0x110) and filled to
// +0x1fc. 0x004d572f's slot 48 (+0xc0) is tSystemButton's vfunction49.
class tWeaponButtonBase : public tVariableBtn
{
public:
	tWeaponButtonBase();
	// Inline: the destructors of the derived classes store the vftables themselves.
	virtual ~tWeaponButtonBase();
	// 0x004d546e: the override of tVarImageBtn's slot 47; tWeaponButton's (0x004d5cc7) calls it.
	virtual void vfunction48( int arg );
	// 0x004d57ba (ret 4): the override of tVariableBtn's slot 53.
	virtual void vfunction54( int n );
	// 0x004d58aa (slot 55): tWeaponButton's 0x004d5d9a passes the last index of the stat's values.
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
	int field_1c0;	// the number of bars 0x004d59df draws; 0x004d6501 names the weapon count (0 to 4) by it
	bool field_1c4;
	// The images 0x004d59df draws with 0x00675280: +0x1c8 for a bar, +0x1cc under the bars and
	// +0x1d0 over them while +0x1c4 is set.
	c_tScrollBar_FieldA8 *field_1c8;
	c_tScrollBar_FieldA8 *field_1cc;
	c_tScrollBar_FieldA8 *field_1d0;
	char field_1d4[0x1fc - 0x1d4];
};

inline tWeaponButtonBase::~tWeaponButtonBase()
{
}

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
	// 0x004d62c3 (ret 4): the override of tSystemButton's slot 48.
	virtual void vfunction49( bool a );
	// 0x004d6501 (ret 4): the override of tVariableBtn's slot 50.
	virtual void vfunction51( tIndividualShipSystem *system );
	virtual void vfunction54( int n );
	// HYPOTHESIS: slot 61 (+0xf4), the first after tWeaponButtonBase's; 0x0048d8f6 passes a schematic's
	// prefix ("PlayerSchem") and the name of a weapon's place in it ("Weapon1" on).
	virtual void vfunction62( const char *prefix, const char *name );
	// HYPOTHESIS: slot 62; the argument is the one 0x004d6341 passes.
	virtual void vfunction63( int n );
	// HYPOTHESIS: slot 63, which 0x004d6341 calls for each of the stat's ten values, is
	// 0x004d683d, declared below as a plain member; the two declarations should become this one.
	virtual void vfunction64( int index, int n );
	void fn_004d683d(int param_1, int param_2);
	// 0x004c9b48 passes the pressed button's index: 0 for "Defense", 1 to 4 for the groups.
	void fn_004d6863( int n );

	tArcButton *field_1fc;	// the group's button for the weapon's arc (0x004d6501)
	tA3WpPnlBtn *field_200;	// the group's "Defense" button (0x004d6501)
	// The constructor at 0x004d6033 clears ten pointers.
	tA3WpPnlBtn *field_204[10];
	// HYPOTHESIS: a short name; 0x004d6449 copies three characters into it.
	char field_22c[4];
	tVarButtonGroup *field_230;	// the parent, when it is one (0x004d6501)
	int field_234;
	// HYPOTHESIS: as many entries as field_204.
	int field_238[10];
};

#ifndef TA3WEAPONBUTTON_OWN_UNIT	// MATCH-ONLY: unsorted/tA3WeaponButton.cpp has the same definition, to claim it
// The class's destructor adds no code: it stores only tWeaponButtonBase's vftables, whose empty
// destructor it expands (0x004d6078).
// HYPOTHESIS: the original's was implicit or empty in the class.
inline tA3WeaponButton::~tA3WeaponButton()
{
}
#endif

#endif
