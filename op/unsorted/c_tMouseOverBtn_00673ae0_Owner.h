//	c_tMouseOverBtn_00673ae0_Owner.h: the object at 0x00c690d0 as the controls' event handlers use it.
// Evidence:  0x004c9bf9 and 0x00685c80 call 0x00673ae0 on it (original class unknown)

#ifndef c_tMouseOverBtn_00673ae0_Owner_h
#define c_tMouseOverBtn_00673ae0_Owner_h 1

class tObjBase;

// HYPOTHESIS: the global object at 0x00c690d0; 0x00673ae0 takes the object the mouse is over,
// or 0 when it leaves.
class c_tMouseOverBtn_00673ae0_Owner
{
public:
	void fn_00673ae0( tObjBase *object );

	char pad_000[ 0x538 ];
	tObjBase *field_538;	// HYPOTHESIS: the object the mouse is over (0x00673ae0)
};

#endif	// c_tMouseOverBtn_00673ae0_Owner_h
