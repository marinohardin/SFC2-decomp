// The reference-counted facet view that 0x00402b3a releases.
// Evidence:  calls (original name and file unknown)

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
