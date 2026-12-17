// Unit:      unsorted/fn_00714000.cpp
// Functions: 0x00714000 to 0x00714190, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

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

// FUNCTION: STARFLEETOP 0x00714170
void fn_00714170_owner::fn_00714170()
{
	m_b4->vfunction19();
}

// HYPOTHESIS: the owner is unknown; the member at +0xb4 is an object of unknown class whose virtual function at slot 20 is forwarded.
class fn_00714180_member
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
};

class fn_00714180_owner
{
public:
	void fn_00714180();

	char	pad00[0xb4];
	fn_00714180_member	*m_b4;
};

// FUNCTION: STARFLEETOP 0x00714180
void fn_00714180_owner::fn_00714180()
{
	m_b4->vfunction20();
}
