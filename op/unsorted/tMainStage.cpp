//	tMainStage.cpp

#include "unsorted/tUIStage.h"
#include "unsorted/tApp3dBase.h"

extern tMainStage* g_00c690d0;

// FUNCTION: STARFLEETOP 0x004d3b9f
tMainStage::tMainStage()
	: m48c( std::allocator< int >(), std::less< int >(), true ),
	m4a0( std::allocator< int >(), std::less< int >(), false )
{
	m488 = false;
	g_00c690d0 = this;
	m538 = 0;
	m534 = false;
}

// HYPOTHESIS: a member of the stages' base (the table names the class); when +0x10 is set it
// calls slot 34 with no target.
// FUNCTION: STARFLEETOP 0x004d3c51
void tStageBase::fn_004d3c51()
{
	if ( field_10 )
		vfunction35( 0 );
}

// FUNCTION: STARFLEETOP 0x004d3c62
void tMainStage::vfunction47()
{
	vfunction30();
	vfunction42();
	fn_00673a20();
	vfunction44( 0 );
}

// The base's slot 16 (+0x40): it does nothing and returns false.
// FUNCTION: STARFLEETOP 0x004d3c89
bool tApp3dBase::vfunction17( int, int, int, int )
{
	return false;
}

// FUNCTION: STARFLEETOP 0x004d3c8e ??_GtMainStage@@UAEPAXI@Z
