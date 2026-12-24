//	tEntityControl.h: tEntityControl, the base class of every entity controller.
// Evidence:  RTTI, vftable 0x00797f3c; original file unknown.

#ifndef tEntityControl_h
#define tEntityControl_h 1

#include "unsorted/tEntity.h"

// 8 bytes: the vftable and the controlled entity.
class tEntityControl {
public:
    // body at 0x004218c2: stores the vftable and the entity at +4.
    tEntityControl(tEntity *entity);
    // body at 0x004218f0; scalar deleting destructor 0x004218d4.
    virtual ~tEntityControl();
    // Slot 1 holds 0x005d80e0 in this class's vftable, a body the linker folded with other
    // classes'; tEntityControlShip overrides it (0x00422711). Named by the addresses in
    // tEntityControlShip's vftable (0x00797f68); signatures unknown.
    virtual void fn_00422711();
    // Slots 2 to 5 are pure: this class's vftable holds _purecall (0x00737f86) in them.
    virtual void fn_004088d6() = 0;
    virtual void fn_00436663() = 0;
    virtual int fn_0043666d() = 0;	// returns the int at +0xc (tEntityControlShip's m_0c)
    virtual void fn_00407d08() = 0;

    // The controlled entity, stored by the constructor.
    tEntity *m_04;
};

typedef char tEntityControl_size_is_0x8[ sizeof( tEntityControl ) == 0x8 ? 1 : -1 ];

#endif	// tEntityControl_h
