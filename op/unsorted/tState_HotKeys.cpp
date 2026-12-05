// Unit:      unsorted/tState_HotKeys.cpp
// Functions: 0x0046adf5 to 0x0046b421, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"

// HYPOTHESIS: derives from tGameState, as the other states do; only the slot recovered here is
// declared.
class tState_HotKeys : public tGameState
{
public:
	tState_HotKeys();
	virtual char *vfunction13();	// slot 12

	// HYPOTHESIS: types and meanings unknown; the constructor sets only the word at +0x10.
	int m_0c;
	int m_10;
};

// HYPOTHESIS: returns the state's name.
// FUNCTION: STARFLEETOP 0x0046adf5
char *tState_HotKeys::vfunction13()
{
	return "HotKeys";
}

// HYPOTHESIS: a table of word pairs (key, value) that a zero key ends.
extern int g_00845d30[][2];

// HYPOTHESIS: returns the value paired with the key, or zero; types are guessed.
// FUNCTION: STARFLEETOP 0x0046b18d
int fn_0046b18d(int key)
{
	for (int i = 0; g_00845d30[i][0] != 0; i++)
	{
		if (g_00845d30[i][0] == key)
			return g_00845d30[i][1];
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0046b417
tState_HotKeys g_0090e018;

// FUNCTION: STARFLEETOP 0x0046b421
tState_HotKeys::tState_HotKeys()
{
	m_10 = 1;
}
