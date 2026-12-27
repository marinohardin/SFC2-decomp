//	tMPEGPart.h: tMPEGPart, a system part bound through the part list.
//	Its type descriptor (0x00883148) and its binding's cache pointer at 0x00c69300 name it.

#ifndef tMPEGPart_h
#define tMPEGPart_h 1

#include "Tiger/tpart.h"

class c_00c692fc_Object;

// HYPOTHESIS: only the virtual slots up to the one 0x0067fc40 calls; the last takes the object at
// 0x00c692fc, which its caller forgets afterwards.
class tMPEGPart : public tPart
{
public:
	virtual void vfunction6();
	virtual void vfunction7( c_00c692fc_Object *object );

	GenAbstractBinding( tMPEGPart );
};

#endif	// end tMPEGPart_h block
