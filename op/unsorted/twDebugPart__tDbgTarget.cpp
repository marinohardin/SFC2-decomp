// Unit:      unsorted/twDebugPart__tDbgTarget.cpp
// Functions: 0x0062aa10 to 0x0062aa10, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/twdebug.h"

// MATCH-ONLY: never built; a derived class's destructor is what makes VC6 emit tDbgTarget's
// vftable and with it the deleting destructor claimed in the header.
class fn_0062aa10_use : public twDebugPart::tDbgTarget
{
public:
	virtual ~fn_0062aa10_use();
};

fn_0062aa10_use::~fn_0062aa10_use()
{
}
