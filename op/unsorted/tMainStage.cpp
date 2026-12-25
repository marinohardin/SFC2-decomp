//	tMainStage.cpp

#include "unsorted/tUIStage.h"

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

// FUNCTION: STARFLEETOP 0x004d3c62
void tMainStage::vfunction47()
{
	vfunction30();
	vfunction42();
	fn_00673a20();
	vfunction44( 0 );
}

// FUNCTION: STARFLEETOP 0x004d3c8e ??_GtMainStage@@UAEPAXI@Z
