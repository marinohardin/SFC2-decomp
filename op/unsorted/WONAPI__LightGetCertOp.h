//	WONAPI__LightGetCertOp.h: shared by fn_006DB000.cpp and fn_006DA000.cpp.
// Evidence:  class (RTTI; original file unknown)

#ifndef WONAPI__LightGetCertOp_h
#define WONAPI__LightGetCertOp_h 1

#include "unsorted/WONAPI__SocketOp.h"

// Name and base from the exe's RTTI. The class declares no destructor.
// HYPOTHESIS: what the smart pointer points at.
namespace WONAPI { class LightGetCertOp : public WONAPI::AsyncOp
	{
	public:
		LightGetCertOp() {}
		// HYPOTHESIS: inline; 0x006dac40 takes the object the operation got.
		fn_0046de63_Object* object() const { return field_3c.get(); }

	private:
		SmartPtr< fn_0046de63_Object > field_3c;
	};
}

#endif	// WONAPI__LightGetCertOp_h
