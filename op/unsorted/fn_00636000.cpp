#include "Tiger/tFSCookiePart.h"

// FUNCTION: STARFLEETOP 0x00636770
iTruth twDir::operator==( const twDir &other )
{
	return f_64 == other.f_64 && f_4c.fCookie == other.f_4c.fCookie;
}

// FUNCTION: STARFLEETOP 0x00636a90
iTruth twPath::operator==( const twPath &other )
{
	return f_54 == other.f_54 && f_40 == other.f_40;
}
