// Unit:      unsorted/tINIFile.cpp
// Functions: 0x0062c760 to 0x0062c770, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tinifile.h"

// MATCH-ONLY: never built; the destructor is protected, so a derived class's destructor is what
// makes VC6 emit tINIFile's vftable and with it the deleting destructor claimed in the header.
class fn_0062c770_use : public tINIFile
{
public:
	virtual ~fn_0062c770_use();
};

// MATCH-ONLY: the base destructor kept out of line, so that the unit emits it.
#pragma inline_depth( 0 )
fn_0062c770_use::~fn_0062c770_use()
{
}
#pragma inline_depth()
