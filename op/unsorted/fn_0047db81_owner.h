//	fn_0047db81_owner.h: the view of the object fn_0047db81 works on.
// Evidence:  calls (class and original file unknown)

#ifndef fn_0047db81_owner_h
#define fn_0047db81_owner_h 1

// HYPOTHESIS: the owner is unknown; only the flags at +0xe24 and +0xe26 are evidenced.
class fn_0047db81_owner
{
public:
	void fn_0047db81();

	char	pad00[0xe24];
	bool	m_e24;
	bool	m_e25;
	bool	m_e26;
};

#endif // fn_0047db81_owner_h
