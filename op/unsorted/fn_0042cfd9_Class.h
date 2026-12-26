//	unsorted/fn_0042cfd9_Class.h
//
//	Used by unsorted/fn_0042C000.cpp and unsorted/nChat__tDecoratedChannelSeed.cpp.

#if !defined( fn_0042cfd9_Class_h )
#define fn_0042cfd9_Class_h

#include <string>

// HYPOTHESIS: a string-like class; 0x0042d079 passes this itself to the string inserter.
class fn_0042cfd9_Class : public std::string
{
public:
	std::string fn_0042cfd9( const std::string& prefix, int unused );
	std::string fn_0042d079();
};

#endif
