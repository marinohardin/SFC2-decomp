//	fn_00556aac_owner.h: a class of unsorted/fn_00556AAC.cpp.

#if !defined( fn_00556aac_owner_h )
#define fn_00556aac_owner_h

// HYPOTHESIS: the owner is unknown; only the float at +0x28 is read.
class fn_00556aac_owner
{
public:
	float fn_00556aac();

	char	pad00[0x28];
	float	m_28;
};

#endif
