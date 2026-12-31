//	g_00c38958_Owner.h: the std::auto_ptr that owns the logon object 0x005d5643 returns.

#ifndef g_00c38958_Owner_h
#define g_00c38958_Owner_h 1

#include <memory>
#include "unsorted/fn_005d6b1f_object.h"

class fn_005d4ee3_class;

// MATCH-ONLY: the pointer's destructor is called by the name its address is claimed with (0x005d6b1f).
template<> inline std::auto_ptr<fn_005d4ee3_class>::~auto_ptr() { ( (fn_005d6b1f_object*)this )->fn_005d6b1f_object::~fn_005d6b1f_object(); }

// HYPOTHESIS: the original's atexit destructor is guarded, as a static data member's is; the
// class that declares it is not known.
class g_00c38958_Owner
{
public:
	static std::auto_ptr<fn_005d4ee3_class> g_00c38958;
};

#endif	// g_00c38958_Owner_h
