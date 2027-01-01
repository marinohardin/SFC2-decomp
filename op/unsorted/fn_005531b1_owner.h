//	fn_005531b1_owner.h: the object 0x005531b1 reads.
// Evidence:  calls (original name and file unknown)

#if !defined( fn_005531b1_owner_h )
#define fn_005531b1_owner_h

// HYPOTHESIS: the owner is unknown; only the member at +0xe0 is used here, handed out by address.
class fn_005531b1_owner
{
public:
	int *fn_005531b1();

	char	pad00[0xe0];
	int	m_e0;
};

#endif
