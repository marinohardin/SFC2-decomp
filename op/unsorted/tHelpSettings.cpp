// Unit:      unsorted/tHelpSettings.cpp
// Functions: 0x00604831 to 0x006048a2, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_00604930_object.h"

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

protected:
	fn_005717f7_vector field_04;
	fn_005717f7_vector field_14;
};

// FUNCTION: STARFLEETOP 0x00604831
tHelpSettings::tHelpSettings()
{
	fn_0060496a();
}

// FUNCTION: STARFLEETOP 0x00604886
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tHelpSettings* tHelpSettings::scalar_deleting_destructor( unsigned char flags )
{
	this->tHelpSettings::~tHelpSettings();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x006048a2
tHelpSettings::~tHelpSettings()
{
	void** it;
	if( field_04.m_first != field_04.m_last )
	{
		for( it = field_04.m_first; it != field_04.m_last; ++it )
		{
			delete (fn_00604930_object*)*it;
		}
	}
	for( it = field_14.m_first; it != field_14.m_last; ++it )
	{
		delete (fn_00604930_object*)*it;
	}
}
