// Unit:      unsorted/nSwitch__tCreateHandler.cpp

#include "unsorted/nSwitch__tUniqueName.h"
#define CREATE_HANDLER_NAME_MEMBER	// MATCH-ONLY: see the header
#include "unsorted/tMetaClientCreator.h"
#include "Switch/Switch.h"

// MATCH-ONLY: slot 2 of tCreateHandler's vtable returns the handler that slot 1 registers, but
// the header's slot 2 returns nothing, as the derived classes' declarations do.
class tCreateHandlerSlots
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual nSwitch::tDataHandler* slot2();
};

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x0071d3f0
tCreateHandler::tCreateHandler()
{
}

// FUNCTION: STARFLEETOP 0x0071d430
tCreateHandler::tCreateHandler(const tUniqueName &name) :
	m_0x04( name )
{
}

// HYPOTHESIS: the 0x30 bytes at +4 are a tUniqueName, the type the second constructor takes;
// the destructor destroys it.
// FUNCTION: STARFLEETOP 0x0071d410
// FUNCTION: STARFLEETOP 0x0071d450
tCreateHandler::~tCreateHandler()
{
	// MATCH-ONLY: the header declares the member as bytes.
	((tUniqueName *)m_0x04)->tUniqueName::~tUniqueName();
}

// Slot 1 of the vtable: makes the handler, gives it the name and hands it to the switch.
// HYPOTHESIS: the name is passed to the handler as a number, as fn_0071d090 is declared.
// FUNCTION: STARFLEETOP 0x0071d460
void* tCreateHandler::vfunction2()
{
	tDataHandler* handler = ((tCreateHandlerSlots *)this)->slot2();
	handler->fn_0071d090( (int32u)m_0x04 );
	handler->fn_slot4();
	tSwitch::fn_00713b20()->fn_00713f00( handler );
	if( handler->fn_slot3() )
	{
		handler->fn_slot7();
	}
	return handler;
}

}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0071d4f0
void fn_0071d4f0()
{
	atexit( fn_004bd431 );
}
