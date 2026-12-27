//	fn_006d0110_owner.h: the socket that starts an operation.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006d0110_owner_h
#define fn_006d0110_owner_h 1

namespace WONAPI { class CryptTransform; }

// HYPOTHESIS: the class held at 0x80 is unknown; the call shape is the only evidence.
class fn_006d0110_owner
{
public:
	void fn_006d0110(int a1, int a2);
	void fn_006cdd40(WONAPI::CryptTransform* a1);
};

#endif
