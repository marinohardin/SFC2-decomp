//	tFontFileIOBase.h: the font code's file factory.

#ifndef tFontFileIOBase_h
#define tFontFileIOBase_h 1

class tBasicFile;

// HYPOTHESIS: tFontFileIOBase supplies the file factory and the name of the font index file;
// the exe names both static members (mNewBasicFile, mGetFontIndexFilename).
class tFontFileIOBase {
public:
    static tBasicFile* mNewBasicFile(void);
    static const char* mGetFontIndexFilename(void);
};

#endif	// tFontFileIOBase_h
