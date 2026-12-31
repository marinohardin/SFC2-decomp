//	tstring.cpp: tString, Tiger's wide character string.
#define fn_tstring_cpp	// MATCH-ONLY: see tstring.h
#include "Tiger/tstring.h"
#include "Tiger/tcglue.h"
template<> void std::vector< int16u >::insert( iterator _P, size_type _M, const int16u& _X );	// 0x0071b990
// MATCH-ONLY: inline and throw() stand for the original's /Ob2, where VC6 may inline this member and
// already knows that it cannot throw; operator+ below then calls it without an unwind state of its own.
// FUNCTION: STARFLEETOP 0x006230b0
inline void tString::mInitInstanceControl(void) throw()
{
	fInstanceControl.fTempExternalCharRepresentation = NULL;
	fInstanceControl.fSizeOfExternalCharAllocation = 0;
	fInstanceControl.fTempOperatorSpace = NULL;
	fInstanceControl.fMemLimit = 0;
	fInstanceControl.fDataCount = 0;
}

// FUNCTION: STARFLEETOP 0x006230d0
tString::tString()
{
	// MATCH-ONLY: the original inlines mInitInstanceControl here (built with /Ob2); the
	// profile has no /Ob, so its body is written out.
	fInstanceControl.fTempExternalCharRepresentation = NULL;
	fInstanceControl.fSizeOfExternalCharAllocation = 0;
	fInstanceControl.fTempOperatorSpace = NULL;
	fInstanceControl.fMemLimit = 0;
	fInstanceControl.fDataCount = 0;
}

// MATCH-ONLY: the length loop is its own inline level behind the NULL test below; written in
// one body, VC6 saves ebx around the call and tests the first character in memory.
// HYPOTHESIS: the original's name for this helper is unknown.
inline int32 fn_CharListLength(const char *s)
{
	int32 length = 0;
	char c;
	while ((c = s[length]) != '\0')
		length++;
	return length;
}

// MATCH-ONLY: the original inlines this single-argument form (built with /Ob2).
inline iTruth tString::mIncorporateCharList(const char *s)
{
	int32 length = 0;
	if (s != NULL)
		length = fn_CharListLength(s);
	return mIncorporateCharList(s, length);
}

// FUNCTION: STARFLEETOP 0x006231a0
// FUNCTION: STARFLEETOP 0x00623120
tString::tString(const char *s)
{
	fInstanceControl.fTempExternalCharRepresentation = NULL;
	fInstanceControl.fSizeOfExternalCharAllocation = 0;
	fInstanceControl.fTempOperatorSpace = NULL;
	fInstanceControl.fMemLimit = 0;
	fInstanceControl.fDataCount = 0;

	mIncorporateCharList(s);
}

// FUNCTION: STARFLEETOP 0x006231d0
tString::tString(const std::string& s)
{
	fInstanceControl.fTempExternalCharRepresentation = NULL;
	fInstanceControl.fSizeOfExternalCharAllocation = 0;
	fInstanceControl.fTempOperatorSpace = NULL;
	fInstanceControl.fMemLimit = 0;
	fInstanceControl.fDataCount = 0;

	mIncorporateCharList(s.c_str());
}

// MATCH-ONLY: the length loop is its own inline level behind the NULL test below, as in the char
// form above; written in one body, VC6 swaps two registers in the single-character constructor.
// HYPOTHESIS: the original's name for this helper is unknown.
inline int32 fn_CharListLength(const iBasicStringElement *s)
{
	int32 length = 0;
	while (*s != 0)
	{
		s++;
		length++;
	}
	return length;
}

// MATCH-ONLY: the original inlines this single-argument form (built with /Ob2).
inline iTruth tString::mIncorporateCharList(const iBasicStringElement *s)
{
	int32 length = 0;
	if (s != NULL)
		length = fn_CharListLength(s);
	return mIncorporateCharList(s, length);
}

// FUNCTION: STARFLEETOP 0x00623260
tString::tString(const iBasicStringElement *s)
{
	fInstanceControl.fTempExternalCharRepresentation = NULL;
	fInstanceControl.fSizeOfExternalCharAllocation = 0;
	fInstanceControl.fTempOperatorSpace = NULL;
	fInstanceControl.fMemLimit = 0;
	fInstanceControl.fDataCount = 0;

	mIncorporateCharList(s);
}

// FUNCTION: STARFLEETOP 0x006232f0
tString::tString(const iBasicStringElement c)
{
	fInstanceControl.fTempExternalCharRepresentation = NULL;
	fInstanceControl.fSizeOfExternalCharAllocation = 0;
	fInstanceControl.fTempOperatorSpace = NULL;
	fInstanceControl.fMemLimit = 0;
	fInstanceControl.fDataCount = 0;

	iBasicStringElement s[2];
	s[0] = c;
	s[1] = 0;
	mIncorporateCharList(s);
}

// MATCH-ONLY: the original (/Ob2) inlines tString::mExpansionRoom here and keeps its out-of-line copy below; under /Ob1 the body is written out.
inline int32 fn_ExpansionRoomInline(int32 size)
{
	if (size < 50)
		return size * 2 + 1;
	if (size < 1000)
		return size * 20 / 100;
	return size * 5 / 100;
}

// MATCH-ONLY: the original inlines this (built with /Ob2).
inline int32 tString::mGetMemSize(void)
{
	return fInstanceControl.fMemSpace.capacity();
}

// MATCH-ONLY: the original inlines this (built with /Ob2).
inline int32 tString::mGetDataCount(void)
{
	return fInstanceControl.fDataCount;
}

// MATCH-ONLY: the original inlined this small member into substr and find.
inline int32 tString::size() const
{
	return fInstanceControl.fDataCount;
}

// MATCH-ONLY: the inline copy of operator=(const tString &) (0x00624690) for the callers the original
// (/Ob2) expands it in: mEndStrAt, mStrICmp and NumToString. On a class of this file only: declared in
// tString, it changes the code VC6 generates for 0x004dae0e, whose unit includes the header.
class fn_tStringInline : public tString
{
	public:
		tString&	fn_AssignGrow(const fn_tStringInline &s);
		tString&	fn_AssignSize(const fn_tStringInline &s);
		tString&	fn_Assign(const fn_tStringInline &s);
		void	fn_Append(const iBasicStringElement *first, const iBasicStringElement *last);
		void	fn_AppendChars(const char *s);
		int32s	fn_StrCmp(const fn_tStringInline &s) const;
};

inline tString& fn_tStringInline::fn_AssignGrow(const fn_tStringInline &s)
{
	if (fInstanceControl.fMemLimit < s.fInstanceControl.fDataCount)
	{
		int32 newSize = s.fInstanceControl.fDataCount + fn_ExpansionRoomInline(s.fInstanceControl.fDataCount);
		fInstanceControl.fMemSpace.reserve(newSize);
		fInstanceControl.fMemLimit = newSize;
	}
	if (mGetMemSize() != 0)
	{
		fInstanceControl.fDataCount = s.fInstanceControl.fDataCount;
		fInstanceControl.fMemSpace = s.fInstanceControl.fMemSpace;
	}
	return *this;
}

// MATCH-ONLY: the same copy for tString(const tString &) (0x00623390): the count read through size()
// is what leaves the vector's _Destroy a call there, as in the original.
inline tString& fn_tStringInline::fn_AssignSize(const fn_tStringInline &s)
{
	if (fInstanceControl.fMemLimit < s.fInstanceControl.fDataCount)
	{
		int32 newSize = s.fInstanceControl.fDataCount + fn_ExpansionRoomInline(s.fInstanceControl.fDataCount);
		fInstanceControl.fMemSpace.reserve(newSize);
		fInstanceControl.fMemLimit = newSize;
	}
	if (mGetMemSize() != 0)
	{
		fInstanceControl.fDataCount = s.size();
		fInstanceControl.fMemSpace = s.fInstanceControl.fMemSpace;
	}
	return *this;
}

// MATCH-ONLY: the inline twin of mInitInstanceControl() (0x006230b0); see the header.
inline void tString::mInitInstanceControl(fn_eInlineTwin)
{
	fInstanceControl.fTempExternalCharRepresentation = NULL;
	fInstanceControl.fSizeOfExternalCharAllocation = 0;
	fInstanceControl.fTempOperatorSpace = NULL;
	fInstanceControl.fMemLimit = 0;
	fInstanceControl.fDataCount = 0;
}

// FUNCTION: STARFLEETOP 0x00623390
tString::tString(const tString &s)
{
	mInitInstanceControl(fn_kInlineTwin);
	((fn_tStringInline *)this)->fn_AssignSize((const fn_tStringInline &)s);
}

// FUNCTION: STARFLEETOP 0x00623500
tString::tString(const iterator &i)
{
	fInstanceControl.fTempExternalCharRepresentation = NULL;
	fInstanceControl.fSizeOfExternalCharAllocation = 0;
	fInstanceControl.fTempOperatorSpace = NULL;
	fInstanceControl.fMemLimit = 0;
	fInstanceControl.fDataCount = 0;

	mIncorporateCharList(&i.fString->fInstanceControl.fMemSpace[i.fIndex], i.fString->fInstanceControl.fDataCount - i.fIndex);
}

// MATCH-ONLY: mEndStrAt inlines the destructor of its temporary (built with /Ob2); this copy is the vtable's.
// FUNCTION: STARFLEETOP 0x00623100
// FUNCTION: STARFLEETOP 0x00623580
inline tString::~tString()
{
	if (fInstanceControl.fTempExternalCharRepresentation)
		delete [] fInstanceControl.fTempExternalCharRepresentation;
	if (fInstanceControl.fTempOperatorSpace)
		delete fInstanceControl.fTempOperatorSpace;
}

// FUNCTION: STARFLEETOP 0x00623600
void tString::mReserve(int32 size)
{
	if (size > fInstanceControl.fMemLimit)
	{
		fInstanceControl.fMemSpace.reserve(size);
		fInstanceControl.fMemLimit = size;
	}
}

// FUNCTION: STARFLEETOP 0x006236b0
int32 tString::mExpansionRoom(int32 size)
{
	if (size < 50)
		return size * 2 + 1;
	if (size < 1000)
		return size * 20 / 100;
	return size * 5 / 100;
}

// FUNCTION: STARFLEETOP 0x00623700
iBasicStringElement *tString::mWideStr(void)
{
	if (fInstanceControl.fTempExternalCharRepresentation)
		delete [] fInstanceControl.fTempExternalCharRepresentation;
	int32 size = fInstanceControl.fDataCount * sizeof(iBasicStringElement) + sizeof(iBasicStringElement);
	fInstanceControl.fTempExternalCharRepresentation = new char[size];
	fInstanceControl.fSizeOfExternalCharAllocation = fInstanceControl.fDataCount * sizeof(iBasicStringElement) + sizeof(iBasicStringElement);
	if (fInstanceControl.fTempExternalCharRepresentation)
	{
		iBasicStringElement *wide = (iBasicStringElement *)memcpy(fInstanceControl.fTempExternalCharRepresentation, fInstanceControl.fMemSpace.begin(), fInstanceControl.fDataCount * sizeof(iBasicStringElement));
		wide[fInstanceControl.fDataCount] = 0;
	}
	return (iBasicStringElement *)fInstanceControl.fTempExternalCharRepresentation;
}

// FUNCTION: STARFLEETOP 0x00623760
char* tString::mCharStr( char* myMemory )
{
	if (myMemory)
	{
		char *p = myMemory;
		for (int32 i = 0; i < fInstanceControl.fDataCount; i++)
			*p++ = (char)fInstanceControl.fMemSpace[i];
		*p = 0;
		return myMemory;
	}
	if (fInstanceControl.fTempExternalCharRepresentation)
		delete [] fInstanceControl.fTempExternalCharRepresentation;
	int32 size = fInstanceControl.fDataCount + 1;
	fInstanceControl.fTempExternalCharRepresentation = new char[size];
	fInstanceControl.fSizeOfExternalCharAllocation = fInstanceControl.fDataCount + 1;
	if (fInstanceControl.fTempExternalCharRepresentation)
	{
		char *p = fInstanceControl.fTempExternalCharRepresentation;
		for (int32 i = 0; i < fInstanceControl.fDataCount; i++)
			*p++ = (char)fInstanceControl.fMemSpace[i];
		*p = 0;
	}
	return fInstanceControl.fTempExternalCharRepresentation;
}

// FUNCTION: STARFLEETOP 0x006237f0
int tString::mCopyCharStr( char *str, int max_size )
{
	int32 count = 0;
	if (max_size > 0)
	{
		char *p = str;
		iBasicStringElement *src = fInstanceControl.fMemSpace.begin();
		count = (max_size - 1 < (int32)fInstanceControl.fMemSpace.size()) ? max_size - 1 : (int32)fInstanceControl.fMemSpace.size();
		for (int32u i = 0; i < (int32u)count; i++)
			*p++ = (char)*src++;
		str[count] = 0;
	}
	return count;
}

// FUNCTION: STARFLEETOP 0x00623850
int tString::mCopyWideStr( iWideChar *str, int max_size )
{
	int32 count = 0;
	if (max_size > 0)
	{
		iBasicStringElement *src = fInstanceControl.fMemSpace.begin();
		count = (max_size - 1 < (int32)fInstanceControl.fMemSpace.size()) ? max_size - 1 : (int32)fInstanceControl.fMemSpace.size();
		clib::memcpy(str, src, count * sizeof(iWideChar));
		str[count] = 0;
	}
	return count;
}

// FUNCTION: STARFLEETOP 0x006238b0
iTruth tString::mIncorporateCharList(const iBasicStringElement *s, int32 lengthToCopy)
{
	if (s != NULL && lengthToCopy < 50000)
	{
		fInstanceControl.fMemSpace.erase(fInstanceControl.fMemSpace.begin(), fInstanceControl.fMemSpace.end());
		if (fInstanceControl.fMemLimit < lengthToCopy)
		{
			int32 newSize = lengthToCopy + fn_ExpansionRoomInline(lengthToCopy);
			fInstanceControl.fMemSpace.reserve(newSize);
			fInstanceControl.fMemLimit = newSize;
		}
		fInstanceControl.fDataCount = lengthToCopy;
		for (int32 i = 0; i < lengthToCopy; i++)
		{
			fInstanceControl.fMemSpace.push_back(*s);
			s++;
		}
	}
	return kFalse;
}

// FUNCTION: STARFLEETOP 0x00623a10
iTruth tString::mIncorporateCharList(const char *s, int32 lengthToCopy)
{
	if (s != NULL && lengthToCopy < 50000)
	{
		fInstanceControl.fMemSpace.erase(fInstanceControl.fMemSpace.begin(), fInstanceControl.fMemSpace.end());
		if (fInstanceControl.fMemLimit < lengthToCopy)
		{
			int32 newSize = lengthToCopy + fn_ExpansionRoomInline(lengthToCopy);
			fInstanceControl.fMemSpace.reserve(newSize);
			fInstanceControl.fMemLimit = newSize;
		}
		fInstanceControl.fDataCount = lengthToCopy;
		for (int32 i = 0; i < lengthToCopy; i++)
		{
			fInstanceControl.fMemSpace.push_back((unsigned char)*s);
			s++;
		}
	}
	return kFalse;
}

// FUNCTION: STARFLEETOP 0x00623b80
void tString::mEndStrAt(iterator strPosition)
{
	if (this != strPosition.fString)
		throw "You can't use someone else's iterator to terminate yourself!";
	mEndStrAt(strPosition.fIndex);
}

// FUNCTION: STARFLEETOP 0x00623bb0
void tString::mEndStrAt(int32 strPosition)
{
	if (strPosition < mGetDataCount())
	{
		((fn_tStringInline *)this)->fn_AssignGrow((const fn_tStringInline &)substr(0, strPosition));
	}
}

// FUNCTION: STARFLEETOP 0x00623d30
tString tString::substr(int32 start)
{
	return substr(start, mGetDataCount() - start);
}

// MATCH-ONLY: the inline twin of tString() (0x006230d0); see the header.
inline tString::tString(fn_eInlineTwin)
{
	mInitInstanceControl();
}

// MATCH-ONLY: the inline twins of mInitInstanceControl(), operator=(const tString &) and
// tString(const tString &) (0x00623390); see the header. Where substr inlines them, the
// original calls mExpansionRoom out of line.
inline tString::tString(const tString &s, fn_eInlineTwin)
{
	mInitInstanceControl(fn_kInlineTwin);
	((fn_tStringInline *)this)->fn_Assign((const fn_tStringInline &)s);
}

inline tString& fn_tStringInline::fn_Assign(const fn_tStringInline &s)
{
	if (fInstanceControl.fMemLimit < s.fInstanceControl.fDataCount)
	{
		int32 newSize = s.fInstanceControl.fDataCount + mExpansionRoom(s.fInstanceControl.fDataCount);
		fInstanceControl.fMemSpace.reserve(newSize);
		fInstanceControl.fMemLimit = newSize;
	}
	if (fInstanceControl.fMemSpace.capacity() != 0)
	{
		fInstanceControl.fDataCount = s.fInstanceControl.fDataCount;
		fInstanceControl.fMemSpace = s.fInstanceControl.fMemSpace;
	}
	return *this;
}

// MATCH-ONLY: the original inlines this (built with /Ob2).
inline iBasicStringElement *tString::mDataStr(void)
{
	return fInstanceControl.fMemSpace.begin();
}

// FUNCTION: STARFLEETOP 0x00623d60
tString tString::substr(int32 start, int32 length)
{
	// MATCH-ONLY: the original (/Ob2) inlines tString() and tString(const tString &) here; the twins stand for them.
	tString result(fn_kInlineTwin);
	if (length == -1)
		length = mGetDataCount();
	if (start < 0)
		start = 0;
	if (length < 0)
		length = 0;
	if (start + length > size())
		length = size() - start;
	result.mIncorporateCharList(mDataStr() + start, length);
	return tString(result, fn_kInlineTwin);
}

// FUNCTION: STARFLEETOP 0x00623ed0
iBasicStringElement& tString::operator[](int32 n)
{
	if (n < 0)
		throw "Invalid index for dereference of tString";
	if (n > fInstanceControl.fDataCount)
		throw "Invalid index for dereference of tString";
	return fInstanceControl.fMemSpace[n];
}

// FUNCTION: STARFLEETOP 0x00623f20
int32 tString::find(char c)
{
	char s[2];
	s[0] = c;
	s[1] = 0;
	return find(s);
}

// MATCH-ONLY: the inline twin of tString(const char *) (0x00623120); see the header.
inline tString::tString(const char *s, fn_eInlineTwin)
{
	fInstanceControl.fTempExternalCharRepresentation = NULL;
	fInstanceControl.fSizeOfExternalCharAllocation = 0;
	fInstanceControl.fTempOperatorSpace = NULL;
	fInstanceControl.fMemLimit = 0;
	fInstanceControl.fDataCount = 0;

	mIncorporateCharList(s);
}

// FUNCTION: STARFLEETOP 0x00623f40
int32 tString::find(const char *s, int32 startPos)
{
	tString str(s, fn_kInlineTwin);
	return find(str, startPos);
}

// MATCH-ONLY: the original (/Ob2) inlines end() into rfind and mStrICmp and keeps its
// out-of-line copy after begin(); under /Ob1 its body is written out at those uses.


// FUNCTION: STARFLEETOP 0x00625400
iBasicStringElement& tString::iterator::operator*()
{
	if (!fString)
		throw "Access to uninitialized iterator";
	return fString->fInstanceControl.fMemSpace[fIndex];
}

// MATCH-ONLY: the inline twin of iterator(const iterator &) (0x00625380); see the header.
inline tString::iterator::iterator(const iterator &i, fn_eInlineTwin)
{
	fIndex = i.fIndex;
	fString = i.fString;
}

// MATCH-ONLY: the inline twin of operator* (0x00625400); see the header.
inline iBasicStringElement& tString::iterator::fn_Deref(fn_eInlineTwin)
{
	if (!fString)
		throw "Access to uninitialized iterator";
	return fString->fInstanceControl.fMemSpace[fIndex];
}

// MATCH-ONLY: stands for operator++(int) (0x006254f0) where the original (/Ob2) inlines it; there
// the copy it returns stays a call.
inline tString::iterator tString::iterator::operator++()
{
	if (fIndex + 1 > fString->fInstanceControl.fDataCount)
		throw "Access past bounds of tString";
	iterator old(*this, fn_kInlineTwin);
	fIndex++;
	return old;
}

// MATCH-ONLY: the inline twin of operator+ (0x00625430); see the header. The copy it returns stays a call.
inline tString::iterator tString::iterator::fn_Add(int32 n, fn_eInlineTwin)
{
	if (!fString)
		throw "Access to uninitialized iterator";
	if (fIndex + n < 0 || fIndex + n > fString->fInstanceControl.fDataCount)
		throw "Access past bounds of tString";
	iterator temp(*this, fn_kInlineTwin);
	temp.fIndex += n;
	return temp;
}

// MATCH-ONLY: these stand for begin() (0x00625b80) and end() (0x00625bd0) where the original (/Ob2)
// inlines them; there iterator(int32u, tString *) stays a call.
inline tString::iterator fn_BeginInline(tString &s)
{
	tString::iterator i(0, &s);
	return tString::iterator(i, fn_kInlineTwin);
}

inline tString::iterator fn_EndInline(tString &s)
{
	tString::iterator i(s.size(), &s);
	return tString::iterator(i, fn_kInlineTwin);
}

// FUNCTION: STARFLEETOP 0x00624020
int32 tString::find(tString &s, int32 startPos)
{
	if (startPos < 0)
		startPos = 0;
	int32 pos = startPos;
	int32 count = size() - s.size() - pos + 1;
	if (count <= 0)
		return -1;
	iterator base = fn_BeginInline(*this).fn_Add(pos, fn_kInlineTwin);
	for (;;)
	{
		iTruth match = true;
		iterator i(base, fn_kInlineTwin);
		iterator j = fn_BeginInline(s);
		while (match && j != fn_EndInline(s))
		{
			match = (i.fn_Deref(fn_kInlineTwin) == j.fn_Deref(fn_kInlineTwin));
			++j;
			++i;
		}
		if (match)
			return pos;
		pos++;
		if (--count == 0)
			break;
		base++;
	}
	return -1;
}

// FUNCTION: STARFLEETOP 0x00624260
int32 tString::rfind(const char *s, int32 startPos)
{
	tString str(s, fn_kInlineTwin);
	return rfind(str, startPos);
}

// FUNCTION: STARFLEETOP 0x00624340
int32 tString::rfind(const char *s)
{
	tString str(s, fn_kInlineTwin);
	return rfind(str, size());
}

// FUNCTION: STARFLEETOP 0x00624420
int32 tString::rfind(tString &s, int32 startPos)
{
	if (size() - startPos < s.size())
		startPos = size() - s.size();
	int32 pos = startPos;
	int32 count = pos + 1;
	if (count <= 0)
		return -1;
	iterator base = fn_BeginInline(*this).fn_Add(pos, fn_kInlineTwin);
	for (;;)
	{
		iTruth match = true;
		iterator i(base, fn_kInlineTwin);
		iterator j = fn_BeginInline(s);
		while (match && j != fn_EndInline(s))
		{
			match = (i.fn_Deref(fn_kInlineTwin) == j.fn_Deref(fn_kInlineTwin));
			++j;
			++i;
		}
		if (match)
			return pos;
		pos--;
		if (--count == 0)
			break;
		base--;
	}
	return -1;
}

// FUNCTION: STARFLEETOP 0x00624660
void tString::operator=(const char* s)
{
	mIncorporateCharList(s);
}

// FUNCTION: STARFLEETOP 0x00624690
tString& tString::operator=(const tString &s)
{
	if (fInstanceControl.fMemLimit < s.fInstanceControl.fDataCount)
	{
		int32 newSize = s.fInstanceControl.fDataCount + fn_ExpansionRoomInline(s.fInstanceControl.fDataCount);
		fInstanceControl.fMemSpace.reserve(newSize);
		fInstanceControl.fMemLimit = newSize;
	}
	if (fInstanceControl.fMemSpace.capacity() != 0)
	{
		fInstanceControl.fDataCount = s.fInstanceControl.fDataCount;
		fInstanceControl.fMemSpace = s.fInstanceControl.fMemSpace;
	}
	return *this;
}

// MATCH-ONLY: the last two steps of tString::mExpansionRoom. The original (/Ob2) inlines the whole member into
// operator+ below; here the full inline copy leaves VC6 too little inlining budget for vector::size() in
// reserve(), so the first step is written out at the call. s.size() there is part of the same balance.
inline int32 fn_ExpansionRoomLarge(int32 size)
{
	if (size < 1000)
		return size * 20 / 100;
	return size * 5 / 100;
}

// MATCH-ONLY: the original (/Ob2) inlines tString() here; the twin stands for it.
// FUNCTION: STARFLEETOP 0x006248b0
tString& tString::operator+(const tString &s)
{
	// The original returns a null reference when the sum is too long or the memory is missing.
	tString *result = NULL;
	if (fInstanceControl.fDataCount + s.fInstanceControl.fDataCount < 50000)
	{
		if (fInstanceControl.fTempOperatorSpace)
			delete fInstanceControl.fTempOperatorSpace;
		fInstanceControl.fTempOperatorSpace = new tString(fn_kInlineTwin);
		tString *temp = fInstanceControl.fTempOperatorSpace;
		if (temp)
		{
			int32 newSize = fInstanceControl.fDataCount + s.fInstanceControl.fDataCount;
			newSize += (newSize < 50) ? newSize * 2 + 1 : fn_ExpansionRoomLarge(newSize);
			temp->fInstanceControl.fMemSpace.reserve(newSize);
			temp->fInstanceControl.fMemLimit = newSize;
			if (temp->mGetMemSize() != 0)
			{
				temp->fInstanceControl.fMemLimit = newSize;
				temp->fInstanceControl.fDataCount = fInstanceControl.fDataCount + s.size();
				temp->fInstanceControl.fMemSpace = fInstanceControl.fMemSpace;
				temp->fInstanceControl.fMemSpace.insert(temp->fInstanceControl.fMemSpace.end(), s.fInstanceControl.fMemSpace.begin(), s.fInstanceControl.fMemSpace.end());
				result = temp;
			}
		}
	}
	return *result;
}

// MATCH-ONLY: the insert of operator+= below, one inlining level down. The original (/Ob2) has too little
// inlining budget left there for the first vector::size() of insert and calls it; with the insert written
// in operator+= itself, this build expands it. The getters in operator+= are part of the same balance.
inline void fn_tStringInline::fn_Append(const iBasicStringElement *first, const iBasicStringElement *last)
{
	fInstanceControl.fMemSpace.insert(fInstanceControl.fMemSpace.end(), first, last);
}

// FUNCTION: STARFLEETOP 0x00624b60
tString& tString::operator+=(const tString &s)
{
	if (mGetDataCount() + s.size() < 50000)
	{
		int32 newCount = mGetDataCount() + s.size();
		if (newCount > fInstanceControl.fMemLimit)
		{
			newCount += fn_ExpansionRoomInline(newCount);
			fInstanceControl.fMemLimit = newCount;
			fInstanceControl.fMemSpace.reserve(newCount);
		}
		fInstanceControl.fDataCount = mGetDataCount() + s.size();
		if (mGetMemSize() != 0)
			((fn_tStringInline *)this)->fn_Append(s.fInstanceControl.fMemSpace.begin(), s.fInstanceControl.fMemSpace.end());
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x00624df0
tString& tString::operator+=(const iBasicStringElement &c)
{
	if (fInstanceControl.fDataCount + 1 < 50000)
	{
		if (fInstanceControl.fDataCount + 1 > fInstanceControl.fMemLimit)
		{
			int32 newCount = fInstanceControl.fDataCount + 1;
			newCount += fn_ExpansionRoomInline(newCount);
			fInstanceControl.fMemSpace.reserve(newCount);
			fInstanceControl.fMemLimit = newCount;
		}
		fInstanceControl.fDataCount++;
		if (mGetMemSize() != 0)
			// HYPOTHESIS: the original's insert stays out of line (0x0071b990); here VC6 inlines it.
		{
			// MATCH-ONLY: keeps vector::insert out of line, as the original calls it
			typedef std::vector<iBasicStringElement> tVec;
			void (tVec::*pInsert)(tVec::iterator, tVec::size_type, const iBasicStringElement &) = &tVec::insert;
			tVec &v = fInstanceControl.fMemSpace;
			(v.*pInsert)(v.end(), 1, c);
		}
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x00624f20
iTruth operator== (const tString &s1,const tString &s2)
{
	if (s1.fInstanceControl.fDataCount != s2.fInstanceControl.fDataCount)
		return false;
	return memcmp(s1.fInstanceControl.fMemSpace.begin(), s2.fInstanceControl.fMemSpace.begin(), s1.fInstanceControl.fDataCount * sizeof(iBasicStringElement)) == 0;
}

// FUNCTION: STARFLEETOP 0x00624f50
iTruth operator<  (const tString &s1,const tString &s2)
{
	int n = s1.fInstanceControl.fDataCount < s2.fInstanceControl.fDataCount ? s1.fInstanceControl.fDataCount : s2.fInstanceControl.fDataCount;
	int c = memcmp(s1.fInstanceControl.fMemSpace.begin(), s2.fInstanceControl.fMemSpace.begin(), n * sizeof(iBasicStringElement));
	if (c == 0 && s1.fInstanceControl.fDataCount < s2.fInstanceControl.fDataCount)
		return true;
	return c < 0 ? true : false;
}

// FUNCTION: STARFLEETOP 0x00624fa0
// MATCH-ONLY: the original (/Ob2) inlines tString(const char *) here; the twin stands for it.
tString& tString::operator+(const char *s)
{
	return *this + tString(s, fn_kInlineTwin);
}

// FUNCTION: STARFLEETOP 0x00625080
// MATCH-ONLY: the original (/Ob2) inlines tString(const char *) here; the twin stands for it.
tString& tString::operator+=(const char *s)
{
	return *this += tString(s, fn_kInlineTwin);
}

// FUNCTION: STARFLEETOP 0x00625160
void tString::operator=(const iBasicStringElement* s)
{
	mIncorporateCharList(s);
}

// HYPOTHESIS: no out-of-line copy is known in the exe; the original inlines it into the
// comparison operators below.
inline int16 mCStrCompare(const tString &s1, const char* s2)
{
	const iBasicStringElement *p = s1.fInstanceControl.fMemSpace.begin();
	const char *c = s2;
	int16 r = 0;
	int i = 0;
	while (r == 0 && *c && i < s1.fInstanceControl.fDataCount)
	{
		r = *p++ - (unsigned char)*c++;
		i++;
	}
	if (r == 0)
	{
		if (i == s1.fInstanceControl.fDataCount && *c)
			r = -1;
		else if (i < s1.fInstanceControl.fDataCount && !*c)
			r = 1;
	}
	return r;
}

// FUNCTION: STARFLEETOP 0x00625190
iTruth operator== (const tString &s1,const char *s2)
{
	return 0 == mCStrCompare(s1, s2);
}

// FUNCTION: STARFLEETOP 0x00625210
iTruth operator!= (const tString &s1,const char *s2)
{
	return 0 != mCStrCompare(s1, s2);
}

// FUNCTION: STARFLEETOP 0x00625290
tString& tString::mAppendInt32s(int32s val,int32s minDigits)
{
	tString temp(fn_kInlineTwin);
	NumToString(temp, val, minDigits);
	*this += temp;
	return *this;
}

// FUNCTION: STARFLEETOP 0x00625360
int32s tString::mGetInt32s(void)
{
	return StringToNum(mCharStr());
}

// MATCH-ONLY: the original (/Ob2) inlines the default constructor at every use.
inline tString::iterator::iterator()
{
	fIndex = 0;
	fString = NULL;
}

// FUNCTION: STARFLEETOP 0x00625380
tString::iterator::iterator(const iterator &i)
{
	fIndex = i.fIndex;
	fString = i.fString;
}

// FUNCTION: STARFLEETOP 0x006253a0
tString::iterator::iterator(int32u index, tString *s)
{
	fIndex = index;
	fString = s;
	if (!fString)
		throw "Access to uninitialized iterator";
	if (fIndex < 0 || fIndex > fString->fInstanceControl.fDataCount)
		throw "Access past bounds of tString";
}

// FUNCTION: STARFLEETOP 0x00625430
tString::iterator tString::iterator::operator+(int32 n)
{
	if (!fString)
		throw "Access to uninitialized iterator";
	// MATCH-ONLY: the original (/Ob2) inlines fString->mStrLen() and iterator(const iterator &) here.
	if (fIndex + n < 0 || fIndex + n > fString->fInstanceControl.fDataCount)
		throw "Access past bounds of tString";
	iterator temp(*this, fn_kInlineTwin);
	temp.fIndex += n;
	return iterator(temp, fn_kInlineTwin);
}

// FUNCTION: STARFLEETOP 0x00625490
tString::iterator tString::iterator::operator-(int32 n)
{
	if (!fString)
		throw "Access to uninitialized iterator";
	// MATCH-ONLY: the original (/Ob2) inlines fString->mStrLen() and iterator(const iterator &) here.
	if (fIndex - n < 0 || fIndex - n > fString->fInstanceControl.fDataCount)
		throw "Access past bounds of tString";
	iterator temp(*this, fn_kInlineTwin);
	temp.fIndex -= n;
	return iterator(temp, fn_kInlineTwin);
}

// FUNCTION: STARFLEETOP 0x006254f0
tString::iterator tString::iterator::operator++(int)
{
	if (!fString)
		throw "Access to uninitialized iterator";
	// MATCH-ONLY: the original (/Ob2) inlines iterator(const iterator &) here.
	iterator old(*this, fn_kInlineTwin);
	if (fIndex + 1 > fString->fInstanceControl.fDataCount)
		throw "Access past bounds of tString";
	fIndex++;
	return iterator(old, fn_kInlineTwin);
}

// FUNCTION: STARFLEETOP 0x00625550
tString::iterator tString::iterator::operator--(int)
{
	if (!fString)
		throw "Access to uninitialized iterator";
	// MATCH-ONLY: the original (/Ob2) inlines iterator(const iterator &) here.
	iterator old(*this, fn_kInlineTwin);
	if (fIndex - 1 < 0)
		throw "Access past bounds of tString";
	fIndex--;
	return iterator(old, fn_kInlineTwin);
}

// FUNCTION: STARFLEETOP 0x006255a0
iTruth tString::iterator::operator==(const iterator i)
{
	return fIndex == i.fIndex && fString == i.fString;
}

// FUNCTION: STARFLEETOP 0x006255d0
iTruth tString::iterator::operator!=(const iterator i)
{
	return fIndex != i.fIndex || fString != i.fString;
}

// FUNCTION: STARFLEETOP 0x00625600
iTruth tString::iterator::operator<(const iterator i)
{
	return fIndex < i.fIndex && fString == i.fString;
}

// MATCH-ONLY: the inline twins mStrChr uses; see the header.
inline tString::iterator::iterator(int32 index, tString *s, fn_eInlineTwin)
{
	fIndex = index;
	fString = s;
	if (!fString)
		throw "Access to uninitialized iterator";
	if (fIndex < 0 || fIndex > fString->fInstanceControl.fDataCount)
		throw "Access past bounds of tString";
}

inline void tString::iterator::fn_PostIncrement(fn_eInlineTwin)
{
	if (fIndex + 1 > fString->fInstanceControl.fDataCount)
		throw "Access past bounds of tString";
	fIndex++;
}

inline tString::iterator tString::begin(fn_eInlineTwin)
{
	iterator i(0, this, fn_kInlineTwin);
	return iterator(i, fn_kInlineTwin);
}

inline tString::iterator tString::end(fn_eInlineTwin)
{
	iterator i(fInstanceControl.fDataCount, this, fn_kInlineTwin);
	return iterator(i, fn_kInlineTwin);
}

// FUNCTION: STARFLEETOP 0x00625630
tString::iterator tString::mStrChr(iBasicStringElement c)
{
	// MATCH-ONLY: the original (/Ob2) inlines begin(), end(), operator*, operator++ and the copy
	// constructor here.
	iterator i = begin(fn_kInlineTwin);
	while (i != end(fn_kInlineTwin))
	{
		if (c == i.fn_Deref(fn_kInlineTwin))
			break;
		i.fn_PostIncrement(fn_kInlineTwin);
	}
	return iterator(i, fn_kInlineTwin);
}

// FUNCTION: STARFLEETOP 0x00625730
tString::iterator tString::mStrRChr(iBasicStringElement c)
{
	// MATCH-ONLY: the original (/Ob2) inlines iterator(int32u, tString *) and end() here.
	iBasicStringElement *p = fInstanceControl.fMemSpace.begin();
	int32 count = fInstanceControl.fDataCount;
	int32 n = count;
	for (p += n - 1; n != 0; p--, n--)
	{
		if (*p == c)
		{
			iterator i(n - 1, this, fn_kInlineTwin);
			return iterator(i, fn_kInlineTwin);
		}
	}
	return end(fn_kInlineTwin);
}

// MATCH-ONLY: stands for end() (0x00625bd0) where the original (/Ob2) inlines it and the copy it
// returns stays a call.
inline tString::iterator fn_EndCopied(tString &s)
{
	tString::iterator i(s.size(), &s, fn_kInlineTwin);
	return i;
}

// FUNCTION: STARFLEETOP 0x006257f0
void tString::mToUpper(void)
{
	// MATCH-ONLY: the original (/Ob2) inlines begin(), end(), operator* and operator++(int) here.
	iterator i = begin(fn_kInlineTwin);
	while (i != fn_EndCopied(*this))
	{
		if (i.fn_Deref(fn_kInlineTwin) >= 'a' && i.fn_Deref(fn_kInlineTwin) <= 'z')
			i.fn_Deref(fn_kInlineTwin) -= 0x20;
		if (!i.fString)
			throw "Access to uninitialized iterator";
		i.fn_PostIncrement(fn_kInlineTwin);
	}
}

// FUNCTION: STARFLEETOP 0x00625920
int32s tString::mStrCmp(const tString &s) const
{
	int n = fInstanceControl.fDataCount < s.fInstanceControl.fDataCount ? fInstanceControl.fDataCount : s.fInstanceControl.fDataCount;
	int32s c = memcmp(fInstanceControl.fMemSpace.begin(), s.fInstanceControl.fMemSpace.begin(), n * sizeof(iBasicStringElement));
	if (c == 0)
	{
		if (fInstanceControl.fDataCount < s.fInstanceControl.fDataCount)
			return -1;
		if (fInstanceControl.fDataCount > s.fInstanceControl.fDataCount)
			c = 1;
	}
	return c;
}

// MATCH-ONLY: the inline twin of tString(const tString &) (0x00623390) whose operator= stays a call; see the header.
// The stores written out and the assignment one level down balance VC6's inlining budget: the vector's
// constructor stays a call, as in the original.
inline void fn_AssignCalled(tString &to, const tString &from)
{
	to = from;
}

inline tString::tString(fn_eInlineTwin, const tString &s)
{
	fInstanceControl.fTempExternalCharRepresentation = NULL;
	fInstanceControl.fSizeOfExternalCharAllocation = 0;
	fInstanceControl.fTempOperatorSpace = NULL;
	fInstanceControl.fMemLimit = 0;
	fInstanceControl.fDataCount = 0;
	fn_AssignCalled(*this, s);
}

// MATCH-ONLY: stands for begin() (0x00625b80) where the original (/Ob2) inlines it and both
// iterator constructors stay calls.
inline tString::iterator fn_BeginCopied(tString &s)
{
	tString::iterator i(0, &s);
	return i;
}

// MATCH-ONLY: stands for mToUpper() (0x006257f0) where the original (/Ob2) inlines it. The lower case
// branch is never taken and leaves no code; its size uses up VC6's inlining budget, so that ~tString()
// stays a call in mStrICmp, as in the original.
inline void fn_ChangeCaseInline(tString &s, iTruth upper)
{
	tString::iterator i = fn_BeginCopied(s);
	while (i != s.end())
	{
		if (upper)
		{
			if (*i >= 'a' && *i <= 'z')
				*i -= 0x20;
		}
		else
		{
			if (*i >= 'A' && *i <= 'Z')
				*i += 0x20;
		}
		i++;
	}
}

// MATCH-ONLY: the inline twin of mStrCmp() (0x00625920), which mStrICmp inlines.
inline int32s fn_tStringInline::fn_StrCmp(const fn_tStringInline &s) const
{
	int n = fInstanceControl.fDataCount < s.fInstanceControl.fDataCount ? fInstanceControl.fDataCount : s.fInstanceControl.fDataCount;
	int32s c = memcmp(fInstanceControl.fMemSpace.begin(), s.fInstanceControl.fMemSpace.begin(), n * sizeof(iBasicStringElement));
	if (c == 0)
	{
		if (fInstanceControl.fDataCount < s.fInstanceControl.fDataCount)
			c = -1;
		else if (fInstanceControl.fDataCount > s.fInstanceControl.fDataCount)
			c = 1;
	}
	return c;
}

// FUNCTION: STARFLEETOP 0x00625970
int32s tString::mStrICmp(const tString &s) const
{
	// MATCH-ONLY: the original (/Ob2) inlines tString(const tString &), mToUpper() and mStrCmp() here.
	tString s1(fn_kInlineTwin, *this);
	tString s2(fn_kInlineTwin, s);
	fn_ChangeCaseInline(s1, kTrue);
	fn_ChangeCaseInline(s2, kTrue);
	return ((const fn_tStringInline &)s1).fn_StrCmp((const fn_tStringInline &)s2);
}

// FUNCTION: STARFLEETOP 0x00625b80
tString::iterator tString::begin()
{
	// MATCH-ONLY: the original (/Ob2) inlines iterator(0, this) and the copy constructor here.
	iterator i(0, this, fn_kInlineTwin);
	return iterator(i, fn_kInlineTwin);
}

// FUNCTION: STARFLEETOP 0x00625bd0
tString::iterator tString::end()
{
	// MATCH-ONLY: the original (/Ob2) inlines iterator(mStrLen(), this) and the copy constructor here.
	iterator i(fInstanceControl.fDataCount, this, fn_kInlineTwin);
	return iterator(i, fn_kInlineTwin);
}

// HYPOTHESIS: tstring.h does not declare it yet; the definition is below.
int StrLen(const unsigned short *s);

// MATCH-ONLY: the inline twin of tString(const iBasicStringElement) (0x006232f0); see the header. StrLen stays a call.
inline tString::tString(const iBasicStringElement c, fn_eInlineTwin)
{
	mInitInstanceControl();

	iBasicStringElement s[2];
	s[0] = c;
	s[1] = 0;
	mIncorporateCharList(s, StrLen(s));
}

// MATCH-ONLY: stands for end() (0x00625bd0) where the original (/Ob2) inlines it and both
// iterator constructors stay calls.
inline tString::iterator fn_EndCalled(tString &s)
{
	tString::iterator i(s.size(), &s);
	return i;
}

// MATCH-ONLY: the inline twin of operator++(int) (0x006254f0); see the header. Both copies stay calls.
inline tString::iterator tString::iterator::fn_PostIncrementCopied()
{
	if (!fString)
		throw "Access to uninitialized iterator";
	if (fIndex + 1 > fString->fInstanceControl.fDataCount)
		throw "Access past bounds of tString";
	iterator old(*this);
	fIndex++;
	return old;
}

// FUNCTION: STARFLEETOP 0x00625c20
int32 StringToNum(char *str)
{
	// MATCH-ONLY: the original (/Ob2) inlines tString(), tString(const iBasicStringElement),
	// operator=(const tString &), begin(), end(), operator* and operator++(int) here.
	int32 result = 0;
	iTruth isNeg = false;
	tString reversed(fn_kInlineTwin);
	int8s start = 0;
	if (*str == '-')
	{
		start = 1;
		isNeg = true;
	}
	for (int32 n = start; str[n]; n++)
	{
		tString c(str[n], fn_kInlineTwin);
		((fn_tStringInline *)&reversed)->fn_Assign((const fn_tStringInline &)(c + reversed));
	}
	int32 scale = 1;
	tString::iterator i;
	for (i = fn_BeginInline(reversed); i < fn_EndCalled(reversed); i.fn_PostIncrementCopied())
	{
		tString c(i.fn_Deref(fn_kInlineTwin));
		result += (*c.mCharStr() - '0') * scale;
		scale *= 10;
	}
	return isNeg ? -result : result;
}

// FUNCTION: STARFLEETOP 0x00625f30
int StrLen(const unsigned short *s)
{
	int n = 0;
	if (s)
		while (*s)
		{
			s++;
			n++;
		}
	return n;
}

// HYPOTHESIS: no header declares it yet; it is defined with the functions of page 0x00626000.
int StrLen(const char *s);

// MATCH-ONLY: the inline twin of tString(const char *) (0x00623120) whose StrLen stays a call; see the header.
inline tString::tString(fn_eInlineTwin, const char *s)
{
	mInitInstanceControl();
	mIncorporateCharList(s, StrLen(s));
}

// MATCH-ONLY: stands for operator+=(const char *) (0x00625080) where the original (/Ob2) inlines it.
inline void fn_tStringInline::fn_AppendChars(const char *s)
{
	*this += tString(fn_kInlineTwin, s);
}

// FUNCTION: STARFLEETOP 0x00625f50
void NumToString(tString &destStr, int32 data, int32s minDigits)
{
	// MATCH-ONLY: the original (/Ob2) inlines operator=(const char *), operator+=(const char *),
	// tString(const iBasicStringElement) and, in the loop, operator=(const tString &) here.
	destStr.mIncorporateCharList("");
	iTruth isNeg = false;
	if (data < 0)
	{
		data = -data;
		isNeg = true;
	}
	if (data == 0)
	{
		for (int32s i = 0; i < minDigits; i++)
			((fn_tStringInline *)&destStr)->fn_AppendChars("0");
	}
	else
	{
		int32s digits = 0;
		while (data > 0 || digits < minDigits)
		{
			char digit = data % 10;
			tString c((char)(digit + '0'), fn_kInlineTwin);
			((fn_tStringInline *)&destStr)->fn_AssignGrow((const fn_tStringInline &)(c + destStr));
			data /= 10;
			digits++;
		}
	}
	if (isNeg)
	{
		tString c('-', fn_kInlineTwin);
		destStr = c + destStr;
	}
}

// Compiler-generated: NumToString calls this unit's out-of-line copy.
// FUNCTION: STARFLEETOP 0x00626260 ??0tInstanceStringControl@@QAE@XZ

// FUNCTION: STARFLEETOP 0x00716950
int tString::mStrLen(void) const
{
	return fInstanceControl.fDataCount;
}
