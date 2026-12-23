//	fn_0041d396_owner.h: the class of the function at 0x0041d396.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0041d396_owner_h
#define fn_0041d396_owner_h 1

// HYPOTHESIS: the owner is unknown; the dword at +0x1bc is a count and 0x20 means full.
// 0x0041cf1d calls it on a tEntity_DirectFire, so the owner is probably that class or its base.
class fn_0041d396_owner
{
public:
	bool fn_0041d396();

	char	pad00[0x1bc];
	int	m_1bc;
};

#endif	// fn_0041d396_owner_h
