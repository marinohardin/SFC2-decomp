//	fn_005eca87_class.h: the class of the constructor 0x005eca87, shared by the units that build one.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005eca87_class_h
#define fn_005eca87_class_h 1

#include <string>

// HYPOTHESIS: an unnamed class that begins with a string; 0x005ec9b0 writes a name of at most
// 19 characters for its two arguments.
class fn_005eca87_class
{
public:
	fn_005eca87_class( int param_1, int param_2 );
	void fn_005ec9b0( int param_1, char *name, int param_2 );

	std::string field_0;
};

#endif	// fn_005eca87_class_h
