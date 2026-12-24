//	fn_005596e9_owner.h
//
#if !defined( fn_005596e9_owner_h )
#define fn_005596e9_owner_h

// HYPOTHESIS: the owner is unknown; only the member at +0x28 is used here, handed out by address.
class fn_005596e9_owner
{
public:
	int *fn_005596e9();

	char	pad00[0x28];
	int	m_28;
};

#endif
