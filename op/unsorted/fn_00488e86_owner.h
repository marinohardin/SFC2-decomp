//	fn_00488e86_owner.h: the owner of 0x00488e86, a vector of eight-byte elements.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00488e86_owner_h
#define fn_00488e86_owner_h 1

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00488e86_owner
{
public:
	int fn_00488e86(int a1);
	// The library vector's insert (0x00488ecf); fn_00488C53.cpp defines this stand-in for it.
	int fn_00488ecf(const int &, int, int);

	char	pad00[0x8];
	int	m_8;
};

#endif // fn_00488e86_owner_h
