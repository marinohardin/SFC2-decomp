//	fn_005e48be_owner.h: the record whose table at +0x50 0x005e48be writes to.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005e48be_owner_h
#define fn_005e48be_owner_h 1

// HYPOTHESIS: the member at +0x50 is a table whose lookup (0x0053a6a3) takes a key by address and
// returns the slot to write.
class fn_005e48be_table
{
public:
	int *fn_0053a6a3(int *key);
};

class fn_005e48be_owner
{
public:
	void fn_005e48be(int key, int value);

	char	pad00[0x50];
	fn_005e48be_table	m_50;
};

#endif	// fn_005e48be_owner_h
