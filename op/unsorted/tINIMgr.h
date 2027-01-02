//	tINIMgr.h: tINIMgr, the manager of the current INI file. Its functions are in unsorted/tINIMgr.cpp.
// Evidence:  class (RTTI: vftable 0x00795c0c; original file unknown)

#ifndef tINIMgr_h
#define tINIMgr_h 1

#include "Tiger/tinifile.h"

class tINIMgr {
public:
	tINIMgr() : m_field4(0) {}
	virtual ~tINIMgr();
	virtual void dc_OpenFile(const char* fileName);	// slot 1
	// HYPOTHESIS: 0x0040cf2e is the virtual at vftable slot +8; 0x0040cf12 calls it
	// through the vftable before replacing the member at +4.
	virtual void dc_CloseFile();	// slot 2
	virtual void dc_FlushFile();	// slot 3
	virtual int dc_ReadUnsigned(int section, int key, int defaultValue);	// slot 4
	virtual unsigned char dc_WriteUnsigned(int section, int key, int value);	// slot 5
	virtual int dc_ReadSigned(int section, int key, int defaultValue);	// slot 6
	virtual unsigned char dc_WriteSigned(int section, int key, int value);	// slot 7
	virtual int dc_ReadString(int section, int key, int defaultValue, int buffer, int size);	// slot 8
	virtual unsigned char dc_WriteString(int section, int key, int value);	// slot 9
	tINIMgr* fn_0040cec0(unsigned int flags);
private:
	tINIFile* m_field4;
};

// FUNCTION: STARFLEETOP 0x00457836
inline tINIMgr::~tINIMgr()
{
	dc_CloseFile();
}

#endif	// tINIMgr_h
