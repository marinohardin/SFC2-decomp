//	tExtractor.h: shared by unsorted/tExtractor.cpp and the units that take a path apart.

#if !defined( tExtractor_h )
#define tExtractor_h 1

#include <string>

// HYPOTHESIS: only the members the bytes show are declared; the constructor is 0x0070e6b0, and
// the object is four bytes where 0x005d004c builds one.
class tExtractor
{
public:
	tExtractor();
	virtual ~tExtractor();
	void* scalar_deleting_destructor(unsigned char flags);

	std::string GetRawPathFromPathAndFilename( const std::string& pathAndFilename ) const;
	std::string GetFilenameFromFullPath( const std::string& fullPath ) const;
	std::string GetFullyQualifiedExecutablePath() const;
};

#endif
