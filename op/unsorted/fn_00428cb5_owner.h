#ifndef fn_00428cb5_owner_h
#define fn_00428cb5_owner_h 1

#include "unsorted/tObject_00528a11.h"

struct fn_004285dd_Holder;
class fn_00524933;

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00428cb5_owner
{
public:
	int fn_00428cb5();
	// HYPOTHESIS: 0x00519915 starts it with two IDs, then takes entries from it until it returns
	// false.
	void fn_00428c10(int param_1, int param_2);
	bool fn_00428e53(fn_004285dd_Holder *param_1);

	// HYPOTHESIS: returns the float 0x00428c10 stores at +0x170.
	float fn_00428d19();

	// HYPOTHESIS: the fields 0x00428c10 fills; the layout is that of fn_004288d1_Data, whose
	// bytes from +0x134 these are.
	char	pad00[0x134];
	int	m_134;
	int	m_138;
	tObject_00528a11	m_13c;
	float	m_160;
	int	m_164;
	unsigned char	m_168;
	unsigned char	m_169;
	float	m_16c;
	float	m_170;
	char	m_174[10][0x324];	// each a fn_004d703f_Array
	fn_00524933	*m_20dc;
};

#endif	// fn_00428cb5_owner_h
