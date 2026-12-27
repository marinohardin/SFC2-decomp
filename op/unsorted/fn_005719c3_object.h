// fn_005719c3_object: the declaration fn_00570000.cpp and fn_00571000.cpp share.
#pragma once

// HYPOTHESIS: the body of a scalar deleting destructor, written as a function: 0x00570309 is the
// destructor body, flag bit 0 asks for operator delete.
class fn_005719c3_object {
public:
	void fn_00570309();
	fn_005719c3_object* fn_005719c3(unsigned char flags);
};
