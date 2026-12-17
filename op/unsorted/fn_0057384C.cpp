//	fn_0057384C.cpp: functions of 0x0057384c to 0x00573c31 with no unit or class evidence.
// Evidence:  marker (original file unknown)

#include "Common/DataStore/DataStoreBuffer.h"
#include "Source/entity/entity_physical.h"

#include <string>
#include <stdio.h>

// HYPOTHESIS: the class of these two member functions; the symbol table gives none and no
// header declares one. The parameter types are read from how 0x00573a8a passes them on.
class fn_00573a8a_Object
{
public:
	void fn_005739a2(int param_1, std::string param_2, std::string param_3, long param_4, unsigned long param_5, int param_6);
	void fn_00573a8a(int param_1, std::string param_2, std::string param_3, const nDataStore::tBuffer& param_4, int param_5);
};

// FUNCTION: STARFLEETOP 0x00573a8a
void fn_00573a8a_Object::fn_00573a8a(int param_1, std::string param_2, std::string param_3, const nDataStore::tBuffer& param_4, int param_5)
{
	// HYPOTHESIS: the getter at 0x0043666d returns the dword at +0xc of the buffer; the linker
	// folded identical bodies, so the method the original named here is not known.
	// MATCH-ONLY: the cast reaches that body under the one symbol the table claims for it.
	fn_005739a2(param_1, param_2, param_3,
		((tDynamicMemoryFreeList*)&param_4)->tDynamicMemoryFreeList::vfunction17(),
		param_4.Size(), param_5);
}

// FUNCTION: STARFLEETOP 0x00573b22
std::string __stdcall fn_00573b22(const unsigned char* param_1, int param_2)
{
	// HYPOTHESIS: the calling convention; the callee pops its arguments and never reads ecx, so
	// this may also be a member of a class the table does not give.
	std::string result;
	char text[3];
	text[2] = 0;

	for (int i = 0; i < param_2; i++)
	{
		sprintf(text, "%02X", param_1[i]);
		result.append(text);
	}

	return result;
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00573c0d
void fn_00573c0d()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00573c19
void fn_00573c19()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00573c25
void fn_00573c25()
{
	atexit(fn_004bd431);
}
