//	fn_005915e6_owner.h: the owner of 0x005915e6, shared with the unit of 0x00590400.

#if !defined( fn_005915e6_owner_h )
#define fn_005915e6_owner_h

// HYPOTHESIS: the owner is unknown; only the float at +0x54 is read.
class fn_005915e6_owner
{
public:
	float fn_005915e6();

	char	pad00[0x54];
	float	m_54;
};

#endif
