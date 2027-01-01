//	fn_00409793.h
//
//	The function (0x00409793) is in unsorted/fn_00409000.cpp; its callers are 0x00447af2 and 0x0045b26e.

#if !defined( fn_00409793_h )
#define fn_00409793_h

class tObject_0042496f;
class tShipSpecs;

// Makes a ship from its specs.
// HYPOTHESIS: the return type; the object it makes is a tEntityShip, which 0x0045b26e casts it to.
tObject_0042496f *fn_00409793(tShipSpecs *specs, int id, int loadModel, int name, int value);

#endif
