//	fn_0090db88_owner.h: the class of the object at 0x0090db88.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0090db88_owner_h
#define fn_0090db88_owner_h 1

class fn_0090db88_owner
{
public:
	fn_0090db88_owner();	// 0x00469a44
	bool fn_0046995a();	// HYPOTHESIS: 0x005e08aa tests the byte it returns.
	void fn_0046995e();
	// Pauses the game when the argument is set, else resumes it; the calls nest.
	void fn_00469979(int param_1);

	int m_00;
	int m_04;
	int m_08;
	int m_0c;
	int m_10;
	char m_14;
	int m_18;	// the constructor stores -1
	char m_1c;	// HYPOTHESIS: a flag 0x0046995e sets
	int m_20;	// the count of nested pauses (0x00469979)
};

#endif	// fn_0090db88_owner_h
