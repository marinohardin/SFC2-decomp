//	C_00530b76.h: the lines a text is split into.
// Evidence:  calls (original name unknown); 0x0053080e uses it, unsorted/fn_00530B70.cpp builds it

#ifndef C_00530b76_h
#define C_00530b76_h 1

#include <string>

// HYPOTHESIS: the lines a text is split into by 0x00530c03: a count, then a number and a string
// for each of up to 62 lines. The number is sent as the message's time. The name is unknown.
class C_00530b76
{
public:
	C_00530b76();
	~C_00530b76();	// 0x00530bed
	void fn_00530c03(std::string aText);

	int m_000;
	int m_004[62];
	std::string m_0fc[62];
};

#endif // C_00530b76_h
