// Unit:      unsorted/nSwitch__tCreateHandler.cpp

#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/tMetaClientCreator.h"

namespace nSwitch
{

// HYPOTHESIS: the 0x30 bytes at +4 are a tUniqueName, the type the second constructor takes;
// the destructor destroys it.
// FUNCTION: STARFLEETOP 0x0071d410
// FUNCTION: STARFLEETOP 0x0071d450
tCreateHandler::~tCreateHandler()
{
	// MATCH-ONLY: the header declares the member as bytes.
	((tUniqueName *)m_0x04)->tUniqueName::~tUniqueName();
}

}
