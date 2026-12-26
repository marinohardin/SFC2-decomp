// Unit:      unsorted/fn_004C9D02.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/tA3WeaponButton.h"

#include "unsorted/tFlashWeaponButton.h"
// The class is in unsorted/tFlashWeaponButton.h; empty lines keep the line numbers.








// FUNCTION: STARFLEETOP 0x004c9d02
tFlashWeaponButton *fn_004c9d02()
{
	return new tFlashWeaponButton;
}

// FUNCTION: STARFLEETOP 0x004c9d37
tFlashWeaponButton::tFlashWeaponButton()
{
	field_40 |= 8;
}

// FUNCTION: STARFLEETOP 0x004c9d80 ??_GtFlashWeaponButton@@UAEPAXI@Z

// The implicit destructor of tFlashWeaponButton.
// FUNCTION: STARFLEETOP 0x004c9d9c ??1tFlashWeaponButton@@UAE@XZ

// MATCH-ONLY: the base destructor is not expanded here, so this destructor stores the vftables
// and VC6 emits the deleting destructor.
#pragma inline_depth(0)

// MATCH-ONLY: the class's destructor adds no code: the scalar deleting destructor calls
// ~tWeaponButtonBase directly. It is written out empty so that VC6 emits the deleting destructor
// (HYPOTHESIS: the original's was implicit or empty in the class).
// FUNCTION: STARFLEETOP 0x004c9dc5
tA3WeaponButton::~tA3WeaponButton()
{
}
#pragma inline_depth()

// The adjustor thunks of tFlashWeaponButton's deleting destructor, in the other bases' vftables.
// FUNCTION: STARFLEETOP 0x004cad33 ??_EtFlashWeaponButton@@WBBA@AEPAXI@Z

// FUNCTION: STARFLEETOP 0x004cad3e ??_EtFlashWeaponButton@@WCAI@AEPAXI@Z
