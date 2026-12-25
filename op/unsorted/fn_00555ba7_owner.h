//	unsorted/fn_00555ba7_owner.h
//
//	The function of this class is in unsorted/fn_00555BA7.cpp.

#if !defined( fn_00555ba7_owner_h )
#define fn_00555ba7_owner_h

// HYPOTHESIS: the owner is unknown; only the member at +0x110 is used here, handed out by address.
class fn_00555ba7_owner
{
public:
	int *fn_00555ba7();

	char	pad00[0x110];
	int	m_110;
};

#endif
