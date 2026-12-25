// Unit:      unsorted/fn_00587464.cpp
// Functions: 0x00587464 to 0x005877c4, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the record the function below adjusts; only its two numbers are known.
struct fn_005877c4_record
{
	char	pad00[0x14];
	int		m_14;
	int		m_18;
};

// HYPOTHESIS: a free function: it reads no this, and nothing names its caller.
// FUNCTION: STARFLEETOP 0x005877c4
bool __stdcall fn_005877c4( int param_1, fn_005877c4_record* record )
{
	if( param_1 >= 8 && param_1 <= 15 )
	{
		if( record->m_14 == record->m_18 )
		{
			if( record->m_14 >= 13 && record->m_14 <= 16 )
				return false;
		}
		else if( record->m_14 >= 13 && record->m_14 <= 16 && record->m_18 >= 13 && record->m_18 <= 16 )
			return false;
		else if( record->m_14 >= 13 && record->m_14 <= 16 )
			record->m_14 = 17;
		else if( record->m_18 >= 13 && record->m_18 <= 16 )
			record->m_18 = 12;
	}
	return true;
}
