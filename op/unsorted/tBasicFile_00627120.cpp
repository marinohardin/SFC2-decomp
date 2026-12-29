#include "Tiger/tbasicfile.h"

// The C runtime file layer's initializer (0x0066d370); no header declares it.
unsigned char _InitNewBasicFileCRT( unsigned char );

// FUNCTION: STARFLEETOP 0x00627120
unsigned char tBasicFile::mInit(unsigned char bUseAppDir)
{
	return _InitNewBasicFileCRT(bUseAppDir);
}
