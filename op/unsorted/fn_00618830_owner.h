//	fn_00618830_owner.h: the connection description that 0x00618830 checks.

#ifndef fn_00618830_owner_h
#define fn_00618830_owner_h

class fn_00619190_owner;

// HYPOTHESIS: the owner's name is unknown. 0x006104d0 throws "connectionDescription->mIsValid()"
// when 0x00618830 returns zero.
class fn_00618830_owner
{
public:
	char fn_00618830();

	char	pad00[0x18];
	int	m_18;	// HYPOTHESIS: the kind of connection, which 0x006104d0 copies
	fn_00619190_owner	*m_1c;	// HYPOTHESIS: its address, which 0x00611f90 fills in
	char	m_20;
};

#endif // fn_00618830_owner_h
