//	fn_0045fe71_owner.h: the view of the campaign selector state that 0x0045fe71 is written on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0045fe71_owner_h
#define fn_0045fe71_owner_h 1

// HYPOTHESIS: what creator.vfunction2 makes; only the slot of its virtual destructor (10) is known.
class fn_0045fe71_object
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
	virtual ~fn_0045fe71_object();
};

// HYPOTHESIS: the class is not known; it replaces the object it holds at +0x100.
class fn_0045fe71_owner
{
public:
	void fn_0045fe71();

	char	pad00[0x100];
	fn_0045fe71_object*	m_100;
};

#endif	// fn_0045fe71_owner_h
