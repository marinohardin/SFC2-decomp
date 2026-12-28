//	fn_004329a1_owner.h: the class 0x004329a1 is a member of, shared by the units that call it.
// Evidence:  calls (original name and file unknown); 0x00462150 calls it on 0x008f5b98

#ifndef fn_004329a1_owner_h
#define fn_004329a1_owner_h 1

// HYPOTHESIS: the owner is unknown; the member at +0x8d00 is an object of unknown class whose virtual function at slot 36 is forwarded.
class fn_004329a1_member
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
	virtual void vfunction20();
	virtual void vfunction21();
	virtual void vfunction22();
	virtual void vfunction23();
	virtual void vfunction24();
	virtual void vfunction25();
	virtual void vfunction26();
	virtual void vfunction27();
	virtual void vfunction28();
	virtual void vfunction29();
	virtual void vfunction30();
	virtual void vfunction31();
	virtual void vfunction32();
	virtual void vfunction33();
	virtual void vfunction34();
	virtual void vfunction35();
	virtual void vfunction36();
};

class fn_004329a1_owner
{
public:
	void fn_004329a1();

	char	pad00[0x8d00];
	fn_004329a1_member	*m_8d00;
};

#endif	// fn_004329a1_owner_h
