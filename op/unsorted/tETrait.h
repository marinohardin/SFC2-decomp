//	tETrait.h: tETrait, the base of the entity traits (RTTI: no base of its own; tETrait_Explosion,
//	tETrait_PlasmaVent and the other tETrait_ classes derive from it).
// Evidence:  class (RTTI; original file unknown)

#ifndef tETrait_h
#define tETrait_h 1

#include "Tiger/tvectormath.h"

// The virtuals follow the vftable at 0x007b01b0 (slot N is vfunctionN+1, the destructor slot 0):
// the destructor 0x00520a35 only stores that vftable. Slot 1 (0x00520990) deletes the object when
// it is not null; slot 3 (0x004bd431) is an empty body; slot 4 (0x0052099d) returns 1; slot 5 is
// _purecall (0x00737f86), the class's name in every derived class (0x00536f73 returns the string
// "tETrait_Explosion"); slot 6 (0x00436663) stores its argument at +0xc and slot 7 (0x0043666d)
// returns it, the ID of the entity the trait belongs to (tETrait_Explosion's slot 3 looks the
// entity up with it). Derived classes start at +0x10: tETrait_Explosion keeps a double there.
class tETrait
{
public:
    // Inline: tETrait_PlasmaVent's constructor (0x005373f2) clears +0x4, +0x8 and +0xc and then
    // stores this class's vftable, which VC6 does for an initializer list, not for assignments.
    tETrait() : field_4(0), field_8(0), field_c(0) {}
    virtual ~tETrait();
    virtual int vfunction2();           // returns 0
    virtual void vfunction3(void *a);   // HYPOTHESIS: the argument (tETrait_PlasmaVent's slot 2 reads an int *)
    virtual void vfunction4();          // the per-frame update in tETrait_Explosion and tETrait_PlasmaVent
    // Set-up: with mode 1, tETrait_Explosion and tETrait_PlasmaVent read a point from the second
    // argument and a float from the third. HYPOTHESIS: the types (tETrait_PlasmaVent's mode
    // 0x1000 stores a function and its argument instead).
    virtual int vfunction5(int aMode, tPoint3 *aPoint, float *aValue);
    virtual const char *vfunction6() = 0;
    virtual void vfunction7(int value);
    virtual long vfunction8();

    int field_4;
    int field_8;
    int field_c;
};

typedef char tETrait_size_is_0x10[sizeof(tETrait) == 0x10 ? 1 : -1];

// Inline: tETrait_Explosion's destructor (0x00536f95) stores this vftable itself instead of
// calling 0x00520a35, the out-of-line copy.
// FUNCTION: STARFLEETOP 0x00520a35
inline tETrait::~tETrait()
{
}

#endif	// tETrait_h
