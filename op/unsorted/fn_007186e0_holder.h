#if !defined( fn_007186e0_holder_h )
#define fn_007186e0_holder_h

#include "Common/BaseTypes.h"

class fn_007186e0_holder
{
public:
	// HYPOTHESIS: the constructor (0x0071a470); tImpl's slot 1 calls it on 8 new bytes.
	fn_007186e0_holder* fn_0071a470( int32u arg, void* callback );
	void fn_007186e0();

	char	pad00[4];
	class fn_007186e0_target	*m_04;
};

#endif
