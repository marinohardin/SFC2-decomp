//	unsorted/fn_005c5062_Holder.h
//
//	The functions of this class are in unsorted/fn_005C5000.cpp.

#if !defined( fn_005c5062_Holder_h )
#define fn_005c5062_Holder_h

#include <string>
#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owning class is not recovered; the optex sits at offset 4 and the string
// copied under the lock at offset 0x3b4.
class fn_005c5062_Holder
{
public:
	std::string FUN_005c5062();
	std::string fn_005c50d0();
	std::string fn_005c513e();
	std::string fn_005c51ac();
	std::string fn_005c521a();
	std::string fn_005c5288();
	std::string fn_005c52f6();
	std::string fn_005c5364();
	std::string fn_005c53d2();
	std::string fn_005c5440();
	std::string fn_005c54ae();
	std::string fn_005c551c();
	std::string fn_005c558a();

	int			m00;
	tOptex		m04;
	char		pad[0x3b4 - 4 - sizeof(tOptex)];
	std::string	m3b4;
	std::string	m3c4;
	std::string	m3d4;
	std::string	m3e4;
	std::string	m3f4;
	std::string	m404;
	std::string	m414;
	std::string	m424;
	std::string	m434;
	std::string	m444;
	std::string	m454;
	std::string	m464;
	std::string	m474;
};

#endif
