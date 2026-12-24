// Unit:      unsorted/fn_004ADDAF.cpp
// Functions: 0x004addaf to 0x004ade17, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004addff_owner
{
public:
	void fn_004addff(int a1, int a2, int a3);

	char	pad00[0x8];
	int	m_8;
	int	m_c;
	int	m_10;
};

// FUNCTION: STARFLEETOP 0x004addff
void fn_004addff_owner::fn_004addff(int a1, int a2, int a3)
{
	m_8 = a1;
	m_c = a2;
	m_10 = a3;
}

extern double g_00c7c150;	// HYPOTHESIS: the game clock
extern float g_00c7c15c;	// HYPOTHESIS: the frame time step

// HYPOTHESIS: a digital control axis with a tap step and a delayed repeat rate; names unknown.
class fn_004ade17_owner
{
public:
	float fn_004ade17();

	float	m00;
	float	m04;
	float	m08;
	float	m0c;
	float	m10;
	int	m14;
	int	m18;
	bool	m1c;
};

// FUNCTION: STARFLEETOP 0x004ade17
float fn_004ade17_owner::fn_004ade17()
{
	if (m14 > 0)
		m14 = 1;
	else if (m14 < 0)
		m14 = -1;

	int dir = m14;
	if (dir != 0)
	{
		if (m18 != 0 && ((m18 ^ dir) & 0x80000000) == 0)
		{
			if (!m1c)
			{
				double now = g_00c7c150;
				float elapsed = now - m04;
				if (elapsed >= m10)
				{
					if (m00 < 0.0f)
						m00 = -m0c;
					else
						m00 = m0c;
					m1c = true;
				}
			}
		}
		else
		{
			double now = g_00c7c150;
			m04 = now;
			m00 = dir * m08;
			m1c = false;
		}
	}
	else if (m18 != 0)
	{
		m00 = 0.0f;
	}

	m14 = 0;
	m18 = dir;
	return g_00c7c15c * m00;
}
