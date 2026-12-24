//	fn_0052a550_owner.h: the owner of 0x0052a550 and 0x0052a93d, shared with its callers.

#ifndef fn_0052a550_owner_h
#define fn_0052a550_owner_h 1

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052a550_owner
{
public:
	int fn_0052a550(int a1, int a2);
	int fn_0052a93d(int, int);
	int fn_0052a720(int, int, int);
	// MATCH-ONLY: the library vector's inline begin() and end(), which load before the push.
	int begin() const { return m_4; }
	int end() const { return m_8; }

	char	pad00[0x4];
	int	m_4;
	int	m_8;
};

#endif // fn_0052a550_owner_h
