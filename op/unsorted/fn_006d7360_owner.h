//	fn_006d7360_owner.h: the class of unsorted/fn_006D7000.cpp that keeps two objects with an expiry.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006d7360_owner_h
#define fn_006d7360_owner_h 1

#include "unsorted/fn_006d4450_object.h"
#include "unsorted/fn_006eedf0_owner.h"

namespace WONAPI { class AuthCertificateBase; }

// HYPOTHESIS: an object with an expiry, taken from the one at +8 and shortened by +0x1c0, and a
// second one at +0x10; the names, and the class of the member at +0x18 beyond its flag, are unknown.
class fn_006d7360_owner
{
public:
	// HYPOTHESIS: its parameter, the certificate just taken apart.
	bool fn_006d7350( WONAPI::AuthCertificateBase* certificate );
	bool fn_006d7360( int margin );
	bool fn_006d7380();
	int fn_006d73b0();

	char	m_00[ 0x8 ];
	fn_006d4450_object*	field_08;
	fn_006d4450_object*	field_0c;	// HYPOTHESIS: another one, which 0x006da560 takes before the one at +8
	fn_006d4450_object*	field_10;
	char	m_14[ 0x4 ];
	fn_006eedf0_owner	field_18;
	char	m_1b9[ 0x1c0 - 0x18 - sizeof( fn_006eedf0_owner ) ];
	int	field_1c0;
};

#endif	// fn_006d7360_owner_h
