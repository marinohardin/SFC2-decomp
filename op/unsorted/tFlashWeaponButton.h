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
	// 0x004c9e5b (ret 4): tObjBase's slot 7.
	virtual void vfunction8( const tRect *area );
	// 0x004c9e28 (ret 4): stops the flashing, then runs tVariableBtn's slot 42.
	virtual void vfunction43( tPoint pt );
	// 0x004c9de1: tFlashPToggle's slot 29 (0x004c92bf), with the tFlasher part at +0x208.
	virtual void vfunction30();
};

typedef char tFlashWeaponButton_size_is_0x220[ sizeof( tFlashWeaponButton ) == 0x220 ? 1 : -1 ];

#endif
