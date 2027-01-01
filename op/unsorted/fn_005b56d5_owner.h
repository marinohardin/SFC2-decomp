//	unsorted/fn_005b56d5_owner.h
//
//	The functions of this class are in unsorted/fn_005B56D5.cpp.

#if !defined( fn_005b56d5_owner_h )
#define fn_005b56d5_owner_h

#include <string>
#include "Common/GenericFile.h"

// HYPOTHESIS: the class is not named by the exe; it holds a section at +0x2c and a settings section
// at +0x38, and the four functions are taken to be its members.
class fn_005b56d5_owner
{
public:
	bool fn_005b56d5( int type );
	tGFSection* fn_005b5a32( std::string name );
	bool fn_005b5a9e( void* target, tGFSection* section, void* context );
	bool fn_005b5ae0( void* target, tGFSection* section, void* context );	// true (0x005b600a) or false (0x005b6010)

	char	pad00[0x20];
	int	m_20;	// where the data starts in the stream
	int	m_24;	// the stream's place while a text is read
	int	m_28;	// where the texts start, counted from m_20
	tGFSection*	m_2c;
	tGFSection*	m_30;
	char	pad34[0x4];
	tGFSection*	m_38;
	int	m_3c[4];	// the sizes of the data types, by the index tDataFactory::fn_005b5136 gives
	char	m_4c[0x100];	// one value as read from the stream
	int*	m_14c;	// this and the next point at m_4c (0x005b5309)
	float*	m_150;
};

#endif
