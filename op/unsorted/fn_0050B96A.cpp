#include "Tiger/tbasicfile.h"

class tBasicFileCache : public tBasicFile
{
public:
	tBasicFileCache( void );
	long	m04;
	long	m08;
	long	m0c;
	long	m10;
	char	m14;
	char	m15;
	char	m16;
};

// FUNCTION: STARFLEETOP 0x0050b96a
tBasicFileCache::tBasicFileCache( void )
{
	m08 = 0;
	m04 = 0;
	m10 = 0;
	m0c = 0;
	m15 = 0;
	m16 = 0;
	m14 = 0;
}
