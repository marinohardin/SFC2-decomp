#include "Tiger/tbasicfile.h"

// HYPOTHESIS: a file that forwards to two files; only the members the matched functions use
// are declared, and the member names are unknown.
class tBasicFileMirror : public tBasicFile
{
public:
	virtual unsigned char	mIsOpen( void );
	virtual unsigned char	mClose( void );

private:
	tBasicFile				*field_4;
	tBasicFile				*field_8;
};

// FUNCTION: STARFLEETOP 0x005105f9
unsigned char tBasicFileMirror::mIsOpen( void )
{
	return field_4->mIsOpen() && field_8->mIsOpen();
}

// FUNCTION: STARFLEETOP 0x0051061d
unsigned char tBasicFileMirror::mClose( void )
{
	return field_4->mClose() && field_8->mClose();
}
