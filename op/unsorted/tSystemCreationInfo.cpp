class tSystemCreationInfo {
public:
	tSystemCreationInfo();
	virtual ~tSystemCreationInfo();
	long m04;
	long m08;
	long m0c;
	long m10;
};

// FUNCTION: STARFLEETOP 0x0040a5b9
tSystemCreationInfo::tSystemCreationInfo()
{
	m0c = -1;
	m10 = 0;
	m04 = 0;
	m08 = 0;
}

// FUNCTION: STARFLEETOP 0x0040a5d8
// FUNCTION: STARFLEETOP 0x0040a5d1
inline tSystemCreationInfo::~tSystemCreationInfo()
{
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the inline destructor.
#pragma inline_depth(0)
void fn_0040a5d1_use(tSystemCreationInfo* info)
{
    info->tSystemCreationInfo::~tSystemCreationInfo();
}
#pragma inline_depth()
