//	tTagInfo.h
//
//	The tags of a format string: tTagInfo, tFormatTag, tIntTag and tCharTag.
//
#if !defined( tTagInfo_h )
#define tTagInfo_h

#include <string.h>
#include "Tiger/tstring.h"
#include "Tiger/tcglue.h"

class tFormatStr;
class tFormatTag;

// HYPOTHESIS: one entry of a tag's token list, 0x38 bytes: a token kind, the text's length and
// the text
class tTagToken {
public:
    int mType;
    char mLength;
    char mText[0x33];
};

// HYPOTHESIS: layout from the inlined constructor in mAssembleFormattedString; field names are ours
class tTagInfo {
    friend class tFormatStr;
    friend class tFormatTag;

public:
    tTagInfo()
    {
        m37[0] = 0;
        m6C = 0;
        m70 = 0;
        m71 = 0xff;
        m72 = 'R';
    }
    virtual ~tTagInfo();

    // HYPOTHESIS: vtable slot 1, after the destructor, as tFormatTag::mGetString calls it
    virtual tString mGetString(tFormatTag* tag) = 0;

protected:
    signed char mParseTagTokenList(char* text, tTagToken* tokens);
    void mClassifyTagTokens(signed char count, tTagToken* tokens);
    void mSetTagName(signed char count, tTagToken* tokens);

    char m04[0x33];   // HYPOTHESIS: the tag's text between the % signs
    char m37[0x35];   // HYPOTHESIS: the tag's name, the label it is found under
    int m6C;
    char m70;
    unsigned char m71;
    char m72;
};

// MATCH-ONLY: the class's own empty inline destructor, written out of the class so that the
// deleting destructor can carry its claim.
// FUNCTION: STARFLEETOP 0x0062dcd0
// FUNCTION: STARFLEETOP 0x0062dda0
inline tTagInfo::~tTagInfo()
{
}

// HYPOTHESIS: 0xac bytes; vtable order from the tag classes' virtual functions
class tFormatTag : public tTagInfo {
    friend class tFormatStr;
    friend class tIntTag;

public:
    tFormatTag(char* text)
    {
        clib::strcpy(m04, text);
        m74 = NULL;
        m78[0] = 0;
    }

    virtual iTruth mValidate();
    virtual tString mGetString(tFormatTag* tag);
    virtual void mAddCopy(tFormatStr* str);

    tString mGetString();

protected:
    virtual void mSetGroupSpec(signed char count, tTagToken* tokens);

    tTagInfo* m74;  // HYPOTHESIS: the tag stored in the bag under this tag's name
    char m78[0x34]; // HYPOTHESIS: the group spec, as tIntTag::m74
};

// HYPOTHESIS: 0xac bytes; the integer stored at +0xa8, the byte at +0x74 begins a text buffer
class tIntTag : public tTagInfo {
    friend class tFormatStr;

public:
    tIntTag(char* text, long value)
    {
        clib::strcpy(m04, text);
        mA8 = value;
        m74[0] = 0;
    }

    // vtable order from the original's tIntTag vtable
    virtual tString mGetString(tFormatTag* tag);
    virtual iTruth mValidate();
    virtual void mAddCopy(tFormatStr* str);
    // MATCH-ONLY: the compiler's deleting destructor, written out as a member.
    tIntTag* fn_0062dd80(unsigned int flags);

protected:
    virtual void mSetGroupSpec(signed char count, tTagToken* tokens);

    char m74[0x34];
    long mA8;
};

// HYPOTHESIS: 0x9c bytes; the string value at +0x74. The class name is from the exe's
// tCharTag methods, which sit next to tIntTag's; the vtable order follows tIntTag's
class tCharTag : public tTagInfo {
    friend class tFormatStr;

public:
    tCharTag(char* text, tString& value)
    {
        clib::strcpy(m04, text);
        m74 = value;
    }
    virtual ~tCharTag();

    virtual tString mGetString(tFormatTag* tag);
    virtual iTruth mValidate();
    virtual void mAddCopy(tFormatStr* str);

protected:
    virtual void mSetGroupSpec(signed char count, tTagToken* tokens);

    tString m74;
};

// HYPOTHESIS: the sizes follow from the members.
typedef char tTagToken_size_is_0x38[ sizeof( tTagToken ) == 0x38 ? 1 : -1 ];
typedef char tTagInfo_size_is_0x74[ sizeof( tTagInfo ) == 0x74 ? 1 : -1 ];
typedef char tFormatTag_size_is_0xac[ sizeof( tFormatTag ) == 0xac ? 1 : -1 ];
typedef char tIntTag_size_is_0xac[ sizeof( tIntTag ) == 0xac ? 1 : -1 ];
typedef char tCharTag_size_is_0x9c[ sizeof( tCharTag ) == 0x9c ? 1 : -1 ];

#endif
