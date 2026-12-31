//	TranslatorGuardRN.h: the record _CallSETranslator (0x00735fbb) builds and
//	TranslatorGuardHandler (0x00736071) reads.
// Evidence:  symbols (the name is in the parameters of both in the compiler library; file unknown)

#ifndef TranslatorGuardRN_h
#define TranslatorGuardRN_h 1

// HYPOTHESIS: the record put on the exception chain around a call of the exception translator. The
// name is from the library's symbols, the members are not.
struct TranslatorGuardRN
{
	void *next;
	void *handler;
	void *funcInfo;
	void *registration;
	int catchDepth;
	void *marker;
	void *continuation;
	void *stackPointer;
	void *framePointer;
	int didUnwind;
};

#endif
