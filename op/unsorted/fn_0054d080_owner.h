//	fn_0054d080_owner.h
//
//	The object the setter 0x0054d080 (unsorted/fn_0054D000.cpp) works on.
//
#if !defined( fn_0054d080_owner_h )
#define fn_0054d080_owner_h

// HYPOTHESIS: the owner and the member at +0x18 are unknown; the argument is passed on as one word.
class fn_0054d080_member
{
public:
	void fn_005b69b0(int arg);
};

class fn_0054d080_owner
{
public:
	void fn_0054d080(int arg);

	char	pad00[0x18];
	fn_0054d080_member	m_18;
};

#endif
