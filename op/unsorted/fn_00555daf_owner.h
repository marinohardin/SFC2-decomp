//	fn_00555daf_owner.h
//
#if !defined( fn_00555daf_owner_h )
#define fn_00555daf_owner_h

// HYPOTHESIS: the owner and the argument's type are unknown; the member copies three fields of the
// argument (a word, a byte and a word) into its own members at +0x14.
struct fn_00555daf_arg
{
	int	m_00;
	int	m_04;
	char	m_08;
	int	m_0c;
};

class fn_00555daf_owner
{
public:
	void fn_00555daf( const fn_00555daf_arg &arg );

	char	pad00[0x14];
	int	m_14;
	char	m_18;
	int	m_1c;
};

#endif
