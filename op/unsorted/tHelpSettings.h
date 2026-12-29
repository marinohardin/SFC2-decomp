//	tHelpSettings.h: the help settings and the two lists of topics they own.

#ifndef tHelpSettings_h
#define tHelpSettings_h 1

#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: two vectors at +0x4 and +0x14 of owned fn_00604930_object pointers, declared as the
// type their folded destructor (0x00571a7a) is claimed with; the rest of the class is not recovered.
class tHelpSettings
{
public:
	tHelpSettings();
	virtual ~tHelpSettings();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tHelpSettings* scalar_deleting_destructor( unsigned char flags );
	void fn_0060496a();
	void fn_0060497b();
	// HYPOTHESIS: of this class, and the parameter's type: 0x0060556c passes an empty vector to
	// each and reads topics from it.
	void fn_00604efd( fn_005717f7_vector* topics );
	void fn_00604f0d( fn_005717f7_vector* topics );

protected:
	fn_005717f7_vector field_04;
	fn_005717f7_vector field_14;
};

#endif	// tHelpSettings_h
