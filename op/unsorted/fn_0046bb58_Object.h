//	fn_0046bb58_Object.h
//
#if !defined( fn_0046bb58_Object_h )
#define fn_0046bb58_Object_h 1

#include <string>

// HYPOTHESIS: the 0x1c-byte class whose copy constructor is 0x0046bb58; 0x0046bb9c takes it by
// value and destroys it. Only the int at 0x04 is read here.
class fn_0046bb58_Object {
public:
	fn_0046bb58_Object( const fn_0046bb58_Object& other );
	int m00;
	int m04;
	int m08;
	std::string m0c;
};

#endif
