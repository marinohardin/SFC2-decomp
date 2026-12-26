//	fn_00618830_owner.h: the connection description that 0x00618830 checks.

#ifndef fn_00618830_owner_h
#define fn_00618830_owner_h

// HYPOTHESIS: the owner's name is unknown. 0x006104d0 throws "connectionDescription->mIsValid()"
// when 0x00618830 returns zero.
class fn_00618830_owner
{
public:
	char fn_00618830();

	char	pad00[0x18];
	int	m_18;	// HYPOTHESIS: the kind of connection, which 0x006104d0 copies
	char	pad1c[0x4];
	char	m_20;
};

#endif // fn_00618830_owner_h
