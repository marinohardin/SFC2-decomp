//	tMPEGPart.h: tMPEGPart, a system part bound through the part list.
//	Its type descriptor (0x00883148) and its binding's cache pointer at 0x00c69300 name it.

#ifndef tMPEGPart_h
#define tMPEGPart_h 1

#include "Tiger/tpart.h"

class c_00c692fc_Object;
class tString;

// HYPOTHESIS: only the virtual slots up to the one 0x0067fc40 calls; slot 6 makes the object of a
// file's name (0x0067f830), and the last takes the object at 0x00c692fc, which its caller forgets
// afterwards.
class tMPEGPart : public tPart
{
public:
	virtual c_00c692fc_Object *vfunction6( const tString &name );
	virtual void vfunction7( c_00c692fc_Object *object );

	GenAbstractBinding( tMPEGPart );
};

#endif	// end tMPEGPart_h block
