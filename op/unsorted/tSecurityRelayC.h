//	unsorted/tSecurityRelayC.h
//
//	The functions are in unsorted/tSecurityRelayC.cpp.
//
#if !defined( tSecurityRelayC_h )
#define tSecurityRelayC_h

#include <string>
#include "unsorted/tRelay.h"

class tSecurityRelayC : public tRelay
{
public:
	tSecurityRelayC();
	virtual ~tSecurityRelayC();
	virtual bool fn_slot3( void );
	virtual void fn_slot4( void );

protected:
	// +0xd0: not recovered.
	int32u		field_d0;
	// +0xd4: destroyed by the destructor.
	std::string	field_d4;
};

#endif
