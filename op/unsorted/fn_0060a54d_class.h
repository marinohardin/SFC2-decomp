//	fn_0060a54d_class.h: the object fn_00607d61 returns. The exe does not name the class; the
//	symbol table calls it after its method 0x0060a54d.

#ifndef fn_0060a54d_class_h
#define fn_0060a54d_class_h 1

#include <vector>
#include "Tiger/tstring.h"

class tMetaClientMapPanel;
class fn_004cf594_class;
class tMetaClientPanel;

class fn_0060a54d_class
{
public:
	tMetaClientMapPanel *fn_0060a54d();
	fn_004cf594_class *fn_005e488e();
	// HYPOTHESIS: a list of view labels; 0x005e3ad8 clears it (erase 0x0042500f over its +0x4 and
	// +0x8) and pushes "Empires View" and "Cartels View" (push_back 0x00424f16).
	std::vector<tString> *fn_0055e60f();
	void fn_0060a672();
	// HYPOTHESIS: the parameter types, from tMetaClientPanel's slot 20.
	void fn_00609dcb( tMetaClientPanel* panel, bool arg );
	void fn_0060a4b8( const std::string& message, long param_2 );
#ifdef FN_0060A54D_CLASS_NAMES	// MATCH-ONLY: only unsorted/tPlayerInfoPanel_005FECA4.cpp, tMetaClientPlayerListPanel_00602F16.cpp and fn_0060A000.cpp set it; other units keep the class as it was
	// HYPOTHESIS: the names for a number of the character (0x0042aa6b) and for a ship's number
	// (0x005e8f29); the class and the types follow the calls and the use of the results.
	std::string fn_0060a077( int param_1 );
	std::string fn_0060a21f( int param_1 );
#endif
#ifdef FN_0060A54D_CLASS_EMPIRE_NAME	// MATCH-ONLY: only unsorted/tMetaClientPlayerListPanel_00602F16.cpp, fn_006099F1.cpp and fn_005E8000.cpp set it
	// HYPOTHESIS: the name for the character's number 0x0042aa4b answers, shown after "Empire : ".
	std::string fn_00609f3f( int param_1 );
#endif
};

fn_0060a54d_class *fn_00607d61();

#endif	// fn_0060a54d_class_h
