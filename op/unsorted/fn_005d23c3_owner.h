//	unsorted/fn_005d23c3_owner.h
//
//	The constructor is in unsorted/fn_005D2000.cpp.
//
#if !defined( fn_005d23c3_owner_h )
#define fn_005d23c3_owner_h

#include "unsorted/tInfoCtlrS.h"
#include "unsorted/tRelay.h"

// The object at +0xd0 of tInfoRelayS is a tInfoCtlrS (0x1c4 bytes, built by 0x005d16fe).
typedef tInfoCtlrS fn_005d16fe_object;

// HYPOTHESIS: the constructor of tInfoRelayS (vftable 0x007b493c, the class declared in
// unsorted/tInfoRelayS.cpp); a stand-in derived from tRelay, as for 0x005d0426.
class fn_005d23c3_owner : public tRelay
{
public:
	fn_005d23c3_owner();
	virtual ~fn_005d23c3_owner();
	virtual bool fn_slot3( void );

	fn_005d16fe_object *field_d0;
};

#endif
