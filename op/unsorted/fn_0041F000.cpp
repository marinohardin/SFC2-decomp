// Unit:      unsorted/fn_0041F000.cpp
// Functions: 0x0041f016 to 0x0041f5f5, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the parameters' meanings; 0x0041f089 passes a number times 128, a kind and a
// fraction below one.
int fn_0041f114(int param_1, int aKind, float aFraction);

// HYPOTHESIS: scales a fraction by the share its kind covers and looks the result up, unless it
// lies outside that share.
// FUNCTION: STARFLEETOP 0x0041f089
int fn_0041f089(int param_1, int aKind, float aFraction)
{
	float share = 1.0f;
	switch (aKind)
	{
	case 0:
		share = 31.0f / 36.0f;
		break;
	case 1:
		share = 26.0f / 36.0f;
		break;
	case 2:
		share = 21.0f / 36.0f;
		break;
	case 3:
		share = 16.0f / 36.0f;
		break;
	case 4:
		share = 16.0f / 36.0f;
		break;
	case 6:
		share = 0.62f;
		break;
	case 7:
		share = 26.0f / 36.0f;
		break;
	case 5:
	case 40:
		share = 16.0f / 36.0f;
		break;
	}
	float fraction = aFraction / share;
	if (fraction < 1.0f)
		return fn_0041f114(param_1 << 7, aKind, fraction);
	return 0;
}
