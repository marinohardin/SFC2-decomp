#ifndef fn_004bcfd3_class_h
#define fn_004bcfd3_class_h 1

#include <list>
#include "Common/Thread/Optex.h"

class tMessageDialog;

// HYPOTHESIS: the object 0x004bcfd3 returns; 0x20 bytes, built by 0x004bd03d. The list holds the
// message dialogs as ints (the library calls are std::list<int>'s).
class fn_004bcfd3_class
{
public:
	fn_004bcfd3_class();
	// HYPOTHESIS: 0x004bd1d1 is not expanded in 0x004bcfd3, so the class has one of its own.
	~fn_004bcfd3_class();
	void fn_004bd0e5( tMessageDialog* param_1 );
	void fn_004bd135( tMessageDialog* param_1 );

	std::list<int> m00;
	tOptex m0c;
};

typedef char fn_004bcfd3_class_size_check[ sizeof( fn_004bcfd3_class ) == 0x20 ? 1 : -1 ];

#endif	// fn_004bcfd3_class_h
