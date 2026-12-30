// Unit:      unsorted/fn_0074C740.cpp
// Functions: 0x0074c740 to 0x0074cd11, 9 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: 0x0074c758 calls the string's assign (0x00403b49)
#include <locale.h>
#include <locale>
#include <string>
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0074c740
void fn_0074c740()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: as above.
// FUNCTION: STARFLEETOP 0x0074c74c
void fn_0074c74c()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: no caller or class name is known; the function returns a copy of a string at +0x30.
class fn_0074c758_Owner
{
public:
	std::string fn_0074c758() const;
	char m0[0x30];
	std::string m30;
};

// FUNCTION: STARFLEETOP 0x0074c758
std::string fn_0074c758_Owner::fn_0074c758() const
{
	return m30;
}

// FUNCTION: STARFLEETOP 0x0074cc58
std::_Locinfo::_Locinfo( const char* name )
{
	_Oname = setlocale( LC_ALL, 0 );
	const char* current;
	_Nname = !name || !( current = setlocale( LC_ALL, name ) ) ? "*" : current;
}

// FUNCTION: STARFLEETOP 0x0074cd11
std::_Locinfo::~_Locinfo()
{
	if( _Oname.size() > 0 )
		setlocale( LC_ALL, _Oname.c_str() );
}
