//	c_008cc580.h: the object at 0x008cc580 that reads the settings, shared by the units that call it.
// Evidence:  calls (original name and file unknown)

#ifndef c_008cc580_h
#define c_008cc580_h 1

// HYPOTHESIS: the settings object pointed to by 0x008cc580; slot 0x18 reads a flag and slot
// 0x20 a string (section, key, default, buffer, buffer size), as the uses here suggest.
class c_008cc580
{
public:
	virtual void fn_vtbl_00();
	virtual void fn_vtbl_04();
	virtual void fn_vtbl_08();
	virtual void fn_vtbl_0C();
	virtual int fn_vtbl_10( const char *section, const char *key, int def );	// HYPOTHESIS: reads a number
	virtual void fn_vtbl_14( const char *section, const char *key, int value );	// HYPOTHESIS: writes a number (0x00458b0c)
	virtual int fn_vtbl_18( const char *section, const char *key, int def );	// 0x00462150 tests all of eax
	virtual void fn_vtbl_1C();
	virtual void fn_vtbl_20( const char *section, const char *key, const char *def, char *buffer,
		int size );
	virtual void fn_vtbl_24( const char *section, const char *key, const char *value );	// HYPOTHESIS: writes a string
};

#endif	// c_008cc580_h
