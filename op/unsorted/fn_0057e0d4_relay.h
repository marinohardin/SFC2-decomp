#if !defined( fn_0057e0d4_relay_h )
#define fn_0057e0d4_relay_h

#include "Switch/DataHandler.h"

// MATCH-ONLY: the relay's slot 12 (0x0071b660) with a 16-bit argument: the original pushes field_40
// without extending it, and the slot is declared with an int32u.
class fn_0057e0d4_relay : public nSwitch::tDataHandler
{
public:
	virtual void	fn_slot11( void );
	virtual void	fn_slot12( int16 arg );
};

#endif
