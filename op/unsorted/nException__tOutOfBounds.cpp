#include "Common/Exceptions/OutOfBounds.h"

namespace nException
{

// FUNCTION: STARFLEETOP 0x0042838f
tOutOfBounds::tOutOfBounds( const tOutOfBounds& other )
	: tBaseException( other ), fObject( other.fObject ), fMin( other.fMin ), fMax( other.fMax ), fValue( other.fValue )
{
}

// The destructor the compiler writes (a jump to ~tBaseException) and its deleting destructor.
// FUNCTION: STARFLEETOP 0x005b3315 ??1tOutOfBounds@nException@@UAE@XZ

// The deleting destructor, in the same vftable.
// FUNCTION: STARFLEETOP 0x005b334d ??_GtOutOfBounds@nException@@UAEPAXI@Z

}
