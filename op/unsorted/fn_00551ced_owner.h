//	fn_00551ced_owner.h
//
//	The class 0x00551ced is claimed on, and its argument.
//
#if !defined( fn_00551ced_owner_h )
#define fn_00551ced_owner_h

// HYPOTHESIS: the owner and the argument's type are unknown; the member copies three fields of the
// argument (a word, a byte and a word) into its own members at +0x1c.
struct fn_00551ced_arg
{
	int	m_00;
	int	m_04;
	char	m_08;
	int	m_0c;
};

class fn_00551ced_owner
{
public:
	void fn_00551ced( const fn_00551ced_arg &arg );

	char	pad00[0x1c];
	int	m_1c;
	char	m_20;
	int	m_24;
};

#endif
