//	tgPrefsPart.h
//
//	The class of 0x006fa450 (Common/Database/DatabaseID.cpp).
//
#if !defined( tgPrefsPart_h )
#define tgPrefsPart_h

#include "Tiger/tpart.h"

// HYPOTHESIS: tgPrefsPart derives from tPart; only the slot mActivate touches (+0xc) is known.
class tgPrefsPart : public tPart
{
public:
	virtual	iTruth	mIsValid	( void );
	virtual	iTruth	mIsReady	( void );
	virtual	void	mActivate	( void );
	virtual	void	mDeactivate	( void );

	int32s			fField0c;
};

#endif
