//	fn_005159be_owner.h: fn_005159be_owner, whose table 0x005159be reads.
// Evidence:  shape (original name and file unknown)

#ifndef fn_005159be_owner_h
#define fn_005159be_owner_h 1

// HYPOTHESIS: a table of 12-byte entries at +0x28 whose first short is read through a 1-based index held
// at +0x25; an index of 0 answers 0. The owner is unknown.
struct fn_005159be_entry
{
	short	m_00;
	char	m_02[10];
};

class fn_005159be_owner
{
public:
	short fn_005159be() const;

	char	pad00[0x25];
	char	m_25;
	char	pad26[2];
	fn_005159be_entry	m_28[4];
};

#endif	// fn_005159be_owner_h
