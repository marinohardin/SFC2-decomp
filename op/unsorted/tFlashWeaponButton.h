//	tFlashWeaponButton.h
//
//	A weapon button that flashes. Name and bases from the exe's RTTI.
//
#if !defined( tFlashWeaponButton_h )
#define tFlashWeaponButton_h

#include "unsorted/tWeaponButton.h"
#include "unsorted/tFlasher.h"

// 0x220 bytes (0x004c9d02 allocates that much): tWeaponButton, whose constructor 0x004c9d37
// calls, and tFlasher at +0x208. HYPOTHESIS: the overrides are not declared yet.
class tFlashWeaponButton : public tWeaponButton, public tFlasher
{
public:
	tFlashWeaponButton();
};

typedef char tFlashWeaponButton_size_is_0x220[ sizeof( tFlashWeaponButton ) == 0x220 ? 1 : -1 ];

#endif
