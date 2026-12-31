//	WONAPI__BlockingSocket.h: the socket whose operations are waited for.
// Evidence:  the symbol evidence for 0x006ce990 (original file unknown)

#ifndef WONAPI__BlockingSocket_h
#define WONAPI__BlockingSocket_h 1

#include "unsorted/fn_005d913f_object.h"

// MATCH-ONLY: the base the bytes of 0x006ce990 show, for the unit that sets the switch.
#ifdef WONAPI_QUEUESOCKET_POLYMORPHIC
#include "unsorted/WONAPI__QueueSocket.h"
#define WONAPI_BLOCKINGSOCKET_BASE QueueSocket
#else
#define WONAPI_BLOCKINGSOCKET_BASE fn_0046de63_object
#endif

// Name from the symbol evidence for 0x006ce990; 0x006df130 allocates 0x70 bytes.
// HYPOTHESIS: the base, as QueueSocket's, the parameter's type and that 0x006cedb0 is a member.
namespace WONAPI { class BlockingSocket : public WONAPI_BLOCKINGSOCKET_BASE
	{
	public:
		BlockingSocket( long param_1 );	// 0x006ce990
		// HYPOTHESIS: makes another socket with the same setting.
		BlockingSocket* fn_006ce9b0();
		int fn_006cedb0( fn_0046de63_object* message, unsigned int timeout );	// 0 when it succeeds
		int fn_006cee90( fn_0046de63_object** message, unsigned int timeout );	// 0 when it succeeds

#ifndef WONAPI_QUEUESOCKET_POLYMORPHIC
	private:
		char field_10[ 0x70 - 0x10 ];
#endif
	};
}

#endif	// WONAPI__BlockingSocket_h
