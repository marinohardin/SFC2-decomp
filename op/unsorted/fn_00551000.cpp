// Unit:      unsorted/fn_00551000.cpp
// Functions: 0x0055139d to 0x005513ca, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"

// HYPOTHESIS: the owner of this by-value getter is not known (the symbol table takes the name of
// the tID it builds); the body copies a tID held at 0x18. The names are placeholders.
class fn_0055139d_owner
{
public:
	nDatabase::tID fn_0055139d() const;

	char m_00[0x18];
	nDatabase::tID m_18;
};

// FUNCTION: STARFLEETOP 0x0055139d
nDatabase::tID fn_0055139d_owner::fn_0055139d() const
{
	return m_18;
}

// FUNCTION: STARFLEETOP 0x005513ca
template<> nSwitch::tAddress* tSmartPtr<nSwitch::tAddress>::operator=( nSwitch::tAddress* pPtr )
{
	if( fObject != pPtr )
	{
		if( fObject )
		{
			fObject->Release();
		}
		if( pPtr )
		{
			fObject = pPtr;
			fObject->AddRef();
		}
		else
		{
			fObject = 0;
		}
	}
	return fObject;
}
