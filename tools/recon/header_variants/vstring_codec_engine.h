#ifndef _VSTRING_CODEC_H_
#define _VSTRING_CODEC_H_

// ENGINE's STRING_CODEC is the only VSTRING_CODEC subclass, so ENGINE is the
// only module whose build emits this class's vtable.  The reference vtable
// (0x453EE0) has _purecall in the CreateAttribute / ReleaseAttribute slots:
// the original declares them pure and STRING_CODEC implements them.  The
// canonical file keeps the stub bodies for the other modules, whose objects do
// not emit the table; applying the pure form there flips an unrelated prologue
// encoding (XINTERFACE SFLB_DoSaveFileData, measured), so it is scoped here.
// VSTRING_CODEC::ReleaseAttribute keeps an out-of-line empty body in
// compiler.cpp: the reference has it at 0x41FAA0.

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
	virtual ATTRIBUTES * CreateAttribute() = 0;
	virtual void ReleaseAttribute(ATTRIBUTES * pAttribute) = 0;
	virtual void VariableChanged() {};
};

#endif
