// unsorted/WONAPI__CloseOp.h

#if !defined( WONAPI__CloseOp_h )
#define WONAPI__CloseOp_h

#include "unsorted/WONAPI__SocketOp.h"

// Name and vftable (0x007b4bcc) from the exe's RTTI; 0x006cfc90 allocates 0x54 bytes.
// HYPOTHESIS: the base; the constructor calls SocketOp's.
namespace WONAPI { class CloseOp : public WONAPI::SocketOp
	{
	public:
		CloseOp( long socket ) : SocketOp( socket ) {}
		virtual ~CloseOp();
		// HYPOTHESIS: a member in the vftable; its name is not known.
		int fn_005d91bc();
	};
}

#endif
