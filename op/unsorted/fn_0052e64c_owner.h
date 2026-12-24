//	fn_0052e64c_owner.h: fn_0052e64c_owner, shared by the units that use it.
// Evidence:  its own functions (original name and file unknown)

#ifndef fn_0052e64c_owner_h
#define fn_0052e64c_owner_h 1

#include "Tiger/tstring.h"

class fn_0052e64c_elem;
class fn_0052e64c_object;

class fn_0052e64c_owner
{
public:
	void fn_0052e64c(fn_0052e64c_elem * a1);
	// HYPOTHESIS: 0x0052c03b hands it the same record after 0x0052e64c; no result is used.
	void fn_0052ec40(fn_0052e64c_elem * a1);

	fn_0052e64c_object *	m_00;
	char	pad04[0x2c];
	tString	m_30;
	char	pad58[0x48];
	int	m_a0;
};

#endif // fn_0052e64c_owner_h
