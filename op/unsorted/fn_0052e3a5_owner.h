//	fn_0052e3a5_owner.h: the holder of a script library.

#ifndef fn_0052e3a5_owner_h
#define fn_0052e3a5_owner_h 1

#include <windows.h>
#include "Tiger/tstring.h"
#include "Common/Crypto/CRC32.h"
#include "unsorted/fn_00529e49_owner.h"

// HYPOTHESIS: the holder of a script library (its "ScriptEntry" result and module handle); the
// name is unknown. 0x00531306 and 0x0052e64c appear to use the same object.
class fn_0052e3a5_owner
{
public:
	fn_0052e3a5_owner(int a1);
	~fn_0052e3a5_owner();
	void fn_0052e3a5();
	int fn_0052e3e7(const char *aName);
	int fn_0052e41e(const char *aName);
	void fn_00531350();
	void fn_0052ecdf();

	void *	m_00;	// a fn_00531079_target
	HMODULE	m_04;
	tString	m_08;
	tString	m_30;
	bool	m_58;
	fn_00529e49_owner	m_5c;
	char	m_18c;
	tCRC32 *	m_190;
	int32u	m_194;	// the CRC of the library's file
	int	m_198;
};

#endif	// fn_0052e3a5_owner_h
