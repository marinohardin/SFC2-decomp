// Unit:      unsorted/fn_00551000.cpp
// Functions: 0x0055139d to 0x005513ca, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"

#include "unsorted/fn_0055139d_owner.h"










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
