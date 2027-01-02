//	fn_005298A6.h: a small class the exe does not name, built by the constructor in
//	unsorted/fn_005298A6.cpp. tMapObject holds one at +0x20, after its tMapObjectType
//	(unsorted/MapObject.h).

#ifndef fn_005298A6_h
#define fn_005298A6_h 1

// HYPOTHESIS: the 8-byte class 0x005298a6 builds; it clears both words. The names are not known.
class fn_005298a6_Object
{
public:
	// MATCH-ONLY: nothrow for tMapObject.cpp only (0x00529952 has no unwind frame; other units
	// that build this class keep theirs).
#ifdef FN_005298A6_NOTHROW
	__declspec(nothrow)
#endif
	fn_005298a6_Object();
	int m_field0;
	int m_field4;
};

#endif	// fn_005298A6_h
