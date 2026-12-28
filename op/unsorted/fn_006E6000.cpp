// Unit:      unsorted/fn_006E6000.cpp
// Functions: 0x006e6050 to 0x006e6ba0, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define FN_006CF290_TEXT_MEMBERS
#define WONAPI_SOCKETOP_DTOR_DECLARED
#define WONAPI_SOCKETOP_INLINE_CONSTRUCTOR
#include <string>
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006deec0_owner.h"
#include "unsorted/fn_006e5cf0_object.h"

// Connects the download's socket, at once or through a queued operation.
// MATCH-ONLY: the cast: 0x006e13f0 is known on the class of 0x006deec0.
// FUNCTION: STARFLEETOP 0x006e6460
bool fn_006e5cf0_object::fn_006e6460()
{
	fn_006cf290_object address;
	if( m_b8.length() != 0 )
		address.fn_006cf600( m_b8, m_c8 );
	else
		address.fn_006cf600( m_84, 80 );
	if( m2c == 1 )
	{
		WONAPI::ConnectOp* op = new WONAPI::ConnectOp( address, 0 );
		fn_006d0110_owner* socket = m_80;
		socket->fn_006d0110( reinterpret_cast< fn_006deec0_owner* >( this )->fn_006e13f0(
			reinterpret_cast< int >( op ), 1 ), -1 );
		return false;
	}
	fn_006d0110_owner* socket = m_80;
	return fn_006e5c50( socket->fn_006ceb80( address, fn_006e0920() ) );
}
