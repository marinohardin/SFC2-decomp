//	fn_00457d02_Object.h: the object 0x00457d02 asks about.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00457d02_Object_h
#define fn_00457d02_Object_h 1

class tEntityShip;

// HYPOTHESIS: the class of 0x00457d02 is not known; only the ship pointer at offset 0 is read.
class fn_00457d02_Object
{
public:
	bool fn_00457d02();

	tEntityShip *field_0;
};

#endif	// fn_00457d02_Object_h
