#include "unsorted/tMetaClientPanel.h"
#include "unsorted/fn_0060a54d_class.h"

// FUNCTION: STARFLEETOP 0x0060757e
// HYPOTHESIS: the object fn_00607d61 returns is the panel manager.
tMetaClientPanel::tMetaClientPanel() :
	field_d0( reinterpret_cast<tPanelMgr*>( fn_00607d61() ) ),
	field_d4( false ),
	field_d5( true )
{
}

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

// FUNCTION: STARFLEETOP 0x006076cf
void tMetaClientPanel::fn_slot20( bool arg )
{
	field_d5 = arg;
	fn_00607d61()->fn_00609dcb( this, arg );
}

// FUNCTION: STARFLEETOP 0x006076ea
long tMetaClientPanel::fn_slot16( void )
{
	return 600;
}
