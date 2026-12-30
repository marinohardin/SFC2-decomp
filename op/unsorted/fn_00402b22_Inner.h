//	fn_00402b22_Inner.h: the reference-counted facet whose release step is 0x00402b3a.
// Evidence:  calls (no class name in the exe; moved from unsorted/fn_00402000.cpp)

#ifndef fn_00402b22_Inner_h
#define fn_00402b22_Inner_h 1

class fn_00402b22_Base
{
public:
    virtual ~fn_00402b22_Base();
};

// HYPOTHESIS: a reference-counted facet; this is its release step
class fn_00402b22_Inner : public fn_00402b22_Base
{
public:
    fn_00402b22_Base* fn_00402b3a();
    unsigned long m4;
};

#endif	// fn_00402b22_Inner_h
