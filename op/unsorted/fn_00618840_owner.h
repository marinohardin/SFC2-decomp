//	fn_00618840_owner.h: the class whose byte at +0x20 0x00618840 sets.

#ifndef fn_00618840_owner_h
#define fn_00618840_owner_h

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00618840_owner
{
public:
	void fn_00618840(char a1);

	char	pad00[0x20];
	char	m_20;
};

#endif // fn_00618840_owner_h
