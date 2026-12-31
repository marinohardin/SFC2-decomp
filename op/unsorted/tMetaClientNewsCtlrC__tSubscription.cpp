#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#include "unsorted/fn_00406003_append.h"
#include "unsorted/tMetaClientNewsCtlrC.h"

long __fastcall fn_005c7fb3(char* param_1);
const std::string& fn_005dd5f6();
const std::string& fn_005dd60a();

// FUNCTION: STARFLEETOP 0x005ddfea
tMetaClientNewsCtlrC::tSubscription::tSubscription( tMenuItem::eType type, void* param_2, const char* label, void* param_4 ) :
	tMenuItem( type, label ),
	fParam0c( param_2 ),
	fParam10( param_4 )
{
}

// fn_005c7fb3 returns the long at +0x18, which is fParam0c here.
// FUNCTION: STARFLEETOP 0x005de014
std::string tMetaClientNewsCtlrC::tSubscription::fn_005de014()
{
	std::string label = tMenuItem::fn_005ddfb4();

	switch( fn_005c7fb3( (char*) this ) )
	{
	case 0:
		return label + fn_005dd5f6();

	case 1:
		return label + fn_005dd60a();
	}

	return label;
}
