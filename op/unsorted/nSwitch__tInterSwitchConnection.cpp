// Unit:      unsorted/nSwitch__tInterSwitchConnection.cpp

#include "Switch/SwitchDirectory.h"

// MATCH-ONLY: the SDK's smart pointer assignment, which SmartPtr.h only declares; the original
// inlines it.
inline tSmartPtr<nSwitch::tSwitchDirectory>& tSmartPtr<nSwitch::tSwitchDirectory>::operator=( const tSmartPtr<nSwitch::tSwitchDirectory>& copy )
{
	nSwitch::tSwitchDirectory* pPtr = copy.fObject;
	if( fObject != pPtr )
	{
		if( fObject )
		{
			fObject->Release();
		}
		if( pPtr )
		{
			fObject = pPtr;
			pPtr->AddRef();
		}
		else
		{
			fObject = 0;
		}
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x0071dd50
void nSwitch::tInterSwitchConnection::vfunction2( tSmartPtr< tSwitchDirectory > directory, long switchID )
{
	field_08 = directory;
	field_0c = switchID;
}
