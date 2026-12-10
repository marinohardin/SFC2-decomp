// Unit:      unsorted/tHelpMgr_Base.cpp
// Evidence:  class (RTTI); original file unknown

class tHelpMgr_Base
{
public:
	virtual ~tHelpMgr_Base();
};

// The deleting destructor (0x004c4d57) stores the vtable itself, so the original destructor
// was inline; it stays unclaimed until the use that emitted the copy below is written.
// FUNCTION: STARFLEETOP 0x004c4d50
tHelpMgr_Base::~tHelpMgr_Base()
{
}
