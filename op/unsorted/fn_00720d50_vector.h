//	fn_00720d50_vector.h: the pipe list of nSwitch::tSwitchDirectory with its insert (0x00720d50) a call.
//	Used by unsorted/fn_0071E990.cpp and Switch/SwitchDirectory.cpp.

#if !defined( fn_00720d50_vector_h )
#define fn_00720d50_vector_h

#include <vector>
#include "Switch/SwitchDirectory.h"

// MATCH-ONLY: the library's push_back, whose single-element insert (0x00720d50) the original calls;
// VC6 would expand the library's own here. No symbol names the insert, so it is a member of a
// class that adds nothing to the vector.
class fn_00720d50_vector : public std::vector< tSmartPtr<nSwitch::tInterSwitchConnection> >
{
public:
	iterator fn_00720d50( iterator _P, const tSmartPtr<nSwitch::tInterSwitchConnection>& _X );
	void push_back( const tSmartPtr<nSwitch::tInterSwitchConnection>& _X )
	{
		fn_00720d50( end(), _X );
	}
};

#endif
