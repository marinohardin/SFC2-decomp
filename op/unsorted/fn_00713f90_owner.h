//	fn_00713f90_owner.h: the class of 0x00713f90 and of its member at +0xb4.
// Evidence:  class (original name and file unknown)

#ifndef fn_00713f90_owner_h
#define fn_00713f90_owner_h 1

// HYPOTHESIS: the owner is unknown; the member at +0xb4 is an object of unknown class whose
// virtual function at slot 16 is forwarded. The types of the two arguments and the absence of
// a result are guesses. fn_00714170_owner.h has the same layout and may be the same class.
class fn_00713f90_member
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
	virtual void vfunction16( int arg0, int arg1 );
};

class fn_00713f90_owner
{
public:
	void fn_00713f90( int arg0, int arg1 );

	char	pad00[0xb4];
	fn_00713f90_member	*m_b4;
};

#endif	// fn_00713f90_owner_h
