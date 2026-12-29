// Unit:      unsorted/tBasicFileCRTNamespace__tBasicFileCRT_0066D590.cpp
// Functions: 0x0066d590 to 0x0066d5b0, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tBasicFileCRTNamespace__tBasicFileCRT.h"

namespace tBasicFileCRTNamespace
{

// FUNCTION: STARFLEETOP 0x0066d590
void* tBasicFileCRT::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tBasicFileCRT::~tBasicFileCRT();
	if (flags & 1)
		::operator delete(this);
	return this;
}

// FUNCTION: STARFLEETOP 0x0066d5b0
tBasicFileCRT::~tBasicFileCRT()
{
	if ( mFile )
	{
		fclose( mFile );
		mFile = NULL;
	}
}

}
