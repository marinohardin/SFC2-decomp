//	fn_005a616c_class.h: the object 0x005a616c and 0x005a61c0 are called on.
// Evidence:  their own instructions and the caller 0x00601557 (original name and file unknown)

#ifndef fn_005a616c_class_h
#define fn_005a616c_class_h 1

#include <string>

#include "unsorted/tIdiom.h"

// HYPOTHESIS: fn_005a616c is a member of an empty class, called on a temporary; its name is unknown.
// Both forms pass their text on as a tIdiom to fn_005a6212 and return the object.
class fn_005a616c_class
{
public:
	fn_005a616c_class& fn_005a616c( std::string str, int a, int b, int c, int d );
	fn_005a616c_class& fn_005a61c0( tIdiom text, int a, int b, int c, int d );
	void fn_005a6212( tIdiom text, int a, int b, int c, int d );
};

#endif // fn_005a616c_class_h
