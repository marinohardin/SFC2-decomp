#ifndef fn_004addff_owner_h
#define fn_004addff_owner_h 1

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence. The values are
// floats, as tCameraMgrEx's constructor (0x004aefd4) passes them.
class fn_004addff_owner
{
public:
	void fn_004addff(float a1, float a2, float a3);

	char	pad00[0x8];
	float	m_8;
	float	m_c;
	float	m_10;
};

#endif	// fn_004addff_owner_h
