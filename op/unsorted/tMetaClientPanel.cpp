#include "unsorted/tMetaClientPanel.h"

// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
// FUNCTION: STARFLEETOP 0x006075c6
tMetaClientPanel* tMetaClientPanel::scalar_deleting_destructor( unsigned char flags )
{
	this->tMetaClientPanel::~tMetaClientPanel();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x006075e2
tMetaClientPanel::~tMetaClientPanel()
{
	field_b8.Enter();
	field_b8.Leave();
}

// FUNCTION: STARFLEETOP 0x006076ea
long tMetaClientPanel::fn_slot16( void )
{
	return 600;
}
