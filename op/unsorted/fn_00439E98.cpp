// Unit:      unsorted/fn_00439E98.cpp
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the base class and member types; only what vfunction72 reads is declared.
class tProbeSystem
{
public:
	virtual float vfunction72();

	// MATCH-ONLY: the first test reads m_b8 through an inline accessor, which loads the
	// limit before the member; its name is not known.
	float fn_b8() { return m_b8; }

	char  unk_04[0x80 - 0x04];
	int   m_80;
	char  unk_84[0x9c - 0x84];
	int   m_9c;
	char  unk_a0[0xb8 - 0xa0];
	float m_b8;
};

// FUNCTION: STARFLEETOP 0x00439ff6
float tProbeSystem::vfunction72()
{
	if (m_9c > 0)
	{
		if (m_80 == 0)
		{
			if (fn_b8() < 1.0f)
				return 1.0f;
		}
		else
		{
			if (m_b8 < 1.0f)
				return 2.0f;
		}
	}
	return 0.0f;
}
