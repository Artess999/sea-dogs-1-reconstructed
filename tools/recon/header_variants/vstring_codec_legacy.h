#ifndef _VSTRING_CODEC_H_
#define _VSTRING_CODEC_H_

// SEA_OPERATOR (Debug, 2007-03-30) predates the attribute factory: its
// VSTRING_CODEC has the six 2004 virtuals only (no CreateAttribute /
// ReleaseAttribute slots).  Header-variant swap for SEA_OPERATOR only; the
// canonical file carries the eight-slot interface.

class ATTRIBUTES;

class VSTRING_CODEC
{
public:
	VSTRING_CODEC(){};
	virtual ~VSTRING_CODEC(){};
	virtual DWORD GetNum(){return 0;};
	virtual DWORD Convert(const char * pString){return 0;};
	virtual DWORD Convert(const char * pString, long iLen) {return 0;};
	virtual char * Convert(DWORD code){return 0;};
	virtual void VariableChanged() {};
};

#endif
