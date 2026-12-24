#ifndef fn_00428cb5_owner_h
#define fn_00428cb5_owner_h 1

struct fn_004285dd_Holder;

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00428cb5_owner
{
public:
	int fn_00428cb5();
	// HYPOTHESIS: 0x00519915 starts it with two IDs, then takes entries from it until it returns
	// false.
	void fn_00428c10(int param_1, int param_2);
	bool fn_00428e53(fn_004285dd_Holder *param_1);

	char	pad00[0x164];
	int	m_164;
};

#endif	// fn_00428cb5_owner_h
