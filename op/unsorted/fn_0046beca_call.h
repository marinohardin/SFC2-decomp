//	fn_0046beca_call.h: the call of 0x0046beca as a member of the class of 0x0046b6ac.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0046beca_call_h
#define fn_0046beca_call_h 1

#include "unsorted/fn_0046b6ac_Object.h"

void __stdcall fn_0046beca( tSurface* surface, const tRect* clip, int color, const tRect* rect );

// MATCH-ONLY: the original loads this into ecx for the calls to 0x0046beca, as for a member; its
// claimed symbol is a free __stdcall function, so it is called through a member pointer.
union fn_0046beca_call {
	void (__stdcall *plain)( tSurface*, const tRect*, int, const tRect* );
	void (fn_0046b6ac_Object::*member)( tSurface*, const tRect*, int, const tRect* );
};

#endif	// fn_0046beca_call_h
