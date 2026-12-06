// Unit:      unsorted/tSetupScript.cpp

// HYPOTHESIS: the class of tSetupScript's two members has no name in the exe; only its
// constructor (0x005297a0), its destructor (0x0052b2d1) and its size, the distance between the
// two members, are used.
class fn_0052b2d1_Member
{
public:
	fn_0052b2d1_Member();
	~fn_0052b2d1_Member();

	char m_0[0x1528];
};

// The definition is in unsorted/fn_00430981.cpp.
void* __fastcall fn_004309ad( void* object );

class tSetupScript
{
public:
	tSetupScript();
	virtual ~tSetupScript();

	fn_0052b2d1_Member m_4;
	fn_0052b2d1_Member m_152c;
	// HYPOTHESIS: the size is the extent of the stores in fn_004309ad.
	char m_2a54[0xa];
};

// HYPOTHESIS: fn_004309ad is probably the constructor of m_2a54's class: the original stores the
// vtable pointer after this call, where this form stores it before.
// FUNCTION: STARFLEETOP 0x00534eb9
tSetupScript::tSetupScript()
{
	fn_004309ad( m_2a54 );
}

// FUNCTION: STARFLEETOP 0x00534f05
// FUNCTION: STARFLEETOP 0x00534f21
tSetupScript::~tSetupScript()
{
}
