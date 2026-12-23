//	fn_00714170_owner.h: the class of 0x00714170 and of its member at +0xb4.
// Evidence:  class (original name and file unknown)

#ifndef fn_00714170_owner_h
#define fn_00714170_owner_h 1

// HYPOTHESIS: the owner is unknown; the member at +0xb4 is an object of unknown class whose virtual function at slot 19 is forwarded.
class fn_00714170_member
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual void vfunction18();
	virtual void vfunction19();
};

class fn_00714170_owner
{
public:
	void fn_00714170();

	char	pad00[0xb4];
	fn_00714170_member	*m_b4;
};

#endif	// fn_00714170_owner_h
