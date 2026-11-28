//	tESG2.h: tESG2, the ESG weapon system, as other units use it.
// Evidence:  class (RTTI; original file unknown)

#ifndef tESG2_h
#define tESG2_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: tESG2 derives from tBaseWeapon; tShipSystemsExt's 0x0044cb6f casts a weapon to
// it with dynamic_cast.
class tESG2 : public tBaseWeapon
{
public:
    // 0x004dc297: (owner, a four-integer value), as tPlasmaLauncher's.
    tESG2(int param_1, fn_004e1e99_arg* param_2);

    // HYPOTHESIS: a count 0x0044cb6f sums over the ship's ESGs.
    int fn_004dd414();

    // Offsets 0x04 to 0x14b are tBaseWeapon's members.
    char pad14c[0x508 - 0x14c];
};

typedef char tESG2_size_is_0x508[ sizeof( tESG2 ) == 0x508 ? 1 : -1 ];

#endif // tESG2_h
