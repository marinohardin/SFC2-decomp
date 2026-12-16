#include <string>

#include "unsorted/tMedalsPanel.h"

// HYPOTHESIS: the globals' names are not known; both are defined in fn_00600BE5.cpp.
extern std::string g_00c39f28;
extern std::string g_00c39f40;
void fn_004d3306( long arg1 );

// FUNCTION: STARFLEETOP 0x00600e70
tMedalsPanel::tMedalsPanel()
{
}

// FUNCTION: STARFLEETOP 0x00600e82
// FUNCTION: STARFLEETOP 0x00600e9e
tMedalsPanel::~tMedalsPanel()
{
}

// FUNCTION: STARFLEETOP 0x00600f61
void tMedalsPanel::fn_slot19( void )
{
	fn_004d3306( (long) g_00c39f28.c_str() );
	fn_004d3306( (long) g_00c39f40.c_str() );
}
