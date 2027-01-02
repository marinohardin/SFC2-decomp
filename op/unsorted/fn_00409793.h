//	fn_00409793.h
//
//	The function (0x00409793) is in unsorted/fn_00409000.cpp; its callers are 0x00447af2 and 0x0045b26e.

#if !defined( fn_00409793_h )
#define fn_00409793_h

class tEntityShip;
class tShipSpecs;

// Makes a ship from its specs.
// HYPOTHESIS: loadModel is a bool; the body reads it as one byte.
tEntityShip *fn_00409793(tShipSpecs *specs, int id, bool loadModel, char *name, int value);

#endif
