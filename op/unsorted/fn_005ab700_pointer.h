//	unsorted/fn_005ab700_pointer.h
//
//	The pointer that 0x005ab700 and 0x005ba488 hold on the map controller's vector.

#if !defined( fn_005ab700_pointer_h )
#define fn_005ab700_pointer_h

#include "Common/Thread/Optex.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "unsorted/tAccessPointer_005ab93f.h"

// MATCH-ONLY: the pointer tMapCtlrS::fn_005b9f5c returns. That function is claimed for the vector of
// int, whose pointer has another destructor (0x0042c75e); this one builds the result in place,
// passing the hidden result pointer by hand, and expands the destructor 0x005ab93f inline: the
// release, then the tOptex at +0.
class fn_005ab700_pointer
{
public:
	fn_005ab700_pointer( tMapCtlrS* ctlr ) : field_00( ctlr ) {}
	__forceinline ~fn_005ab700_pointer()
	{
		( (tAccessPointer_005ab93f*)this )->fn_005ab96a();
	}

	// The tOptex, which the called function constructs with the rest of the pointer.
	struct tAccess
	{
		tAccess( tMapCtlrS* ctlr )
		{
			( ctlr->*reinterpret_cast<void (tMapCtlrS::*)( tAccess* )>( &tMapCtlrS::fn_005b9f5c ) )( this );
		}
		~tAccess() { ( (tOptex*)this )->~tOptex(); }
		long pad00[5];
	} field_00;
	long pad14[2];
};

#endif
