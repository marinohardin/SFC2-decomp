// Unit:      unsorted/tSetupScript.cpp

// HYPOTHESIS: the class of tSetupScript's two members has no name in the exe; only its
// destructor (0x0052b2d1) and its size, the distance between the two members, are used.
class fn_0052b2d1_Member
{
public:
	~fn_0052b2d1_Member();

	char m_0[0x1528];
};

class tSetupScript
{
public:
	virtual ~tSetupScript();

	fn_0052b2d1_Member m_4;
	fn_0052b2d1_Member m_152c;
};

// FUNCTION: STARFLEETOP 0x00534f05
// FUNCTION: STARFLEETOP 0x00534f21
tSetupScript::~tSetupScript()
{
}
