//	fn_0043242e_owner.h: the class 0x0043242e is claimed on, and its member.
// Evidence:  calls (original name and file unknown); 0x004b94e3 calls it on 0x008f5b98

#ifndef fn_0043242e_owner_h
#define fn_0043242e_owner_h 1

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0043242e_member
{
public:
	virtual void fn_slot0();
	virtual void fn_slot1();
	virtual void fn_slot2();
	virtual void fn_slot3();
	virtual void fn_slot4();
	virtual void fn_slot5();
	virtual void fn_slot6();
	virtual void fn_slot7();
	virtual void fn_slot8();
	virtual void fn_slot9();
	virtual void fn_slot10( int * a, int * b );
};

class fn_0043242e_owner
{
public:
	int fn_0043242e();

	char	pad00[0x8d00];
	fn_0043242e_member *	m_8d00;
};

#endif	// fn_0043242e_owner_h
