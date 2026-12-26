//	fn_00618910_owner.h: the class whose byte at +0x18 0x00618910 returns.

#ifndef fn_00618910_owner_h
#define fn_00618910_owner_h

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00618910_owner
{
public:
	char fn_00618910();

	char	pad00[0x18];
	char	m_18;
};

#endif // fn_00618910_owner_h
