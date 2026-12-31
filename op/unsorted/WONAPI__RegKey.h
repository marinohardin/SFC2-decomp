//	WONAPI__RegKey.h: a registry key and the buffer its values are read into.
// Evidence:  rtti (original file unknown)

#ifndef WONAPI__RegKey_h
#define WONAPI__RegKey_h 1

#include <windows.h>
#include <string>

// The exe's type information names the class. The exact members claimed as fn_006e1db0_object are
// this class's too; they keep that name.
// HYPOTHESIS: the members' names, and that nothing but the three virtuals is in the vftable.
namespace WONAPI { class RegKey
{
public:
	RegKey( int root, const std::string& path, bool create, bool keep );
	virtual ~RegKey();
	virtual bool fn_006e2330( const std::string& name );
	virtual bool fn_006e2370( RegKey& key );

	HKEY m04;
	bool m08;			// set while the key is open
	std::string m0c;	// the key's path
	char* m1c;			// the last value read
	unsigned long m20;	// the size of m1c
	long m24;
	long m28;
}; }

#endif	// WONAPI__RegKey_h
