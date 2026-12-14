#ifndef UNSORTED_TA3WEAPONBUTTON_H
#define UNSORTED_TA3WEAPONBUTTON_H

// HYPOTHESIS: only the destructor is declared. The destructor at 0x004d6078 shows that this class
// derives from tVarImageBtn and has a second vftable at +0x110; tVarImageBtn has no shared
// declaration yet, so the base is left out.
class tWeaponButtonBase
{
public:
	virtual ~tWeaponButtonBase();
};

class tA3WeaponButton : public tWeaponButtonBase
{
public:
	virtual ~tA3WeaponButton();
};

#endif
