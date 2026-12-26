//	fn_0072a7e0_vector.h: the vector of packets whose _Destroy is 0x0072a7e0.
// Evidence:  calls (nSwitch::tObjectDirectory's slot 31, 0x007296c0)

#ifndef fn_0072a7e0_vector_h
#define fn_0072a7e0_vector_h 1

#include "Common/SmartPtr.h"

namespace nSwitch { class tPacket; }

// HYPOTHESIS: std::vector< tSmartPtr<nSwitch::tPacket> >: 0x007296c0 erases from it and hands its
// elements to slot 17, which takes a tPacket.
// MATCH-ONLY: a class of its own: VC6 emits the library's _Destroy in every unit that names it,
// even where a specialization is only declared.
class fn_0072a7e0_vector
{
public:
	void _Destroy( tSmartPtr<nSwitch::tPacket>* _F, tSmartPtr<nSwitch::tPacket>* _L );
};

#endif	// fn_0072a7e0_vector_h
