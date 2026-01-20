#ifndef CODE_OBFUSCATION_H
#define CODE_OBFUSCATION_H

#define OBFUSCATION_PAGE_PROTECTIONS 1
#define OBFUSCATION_CLEAR_CODE (1<<1)

typedef struct CodeObfuscation_s
{
	unsigned char *dwCodeBegin;
	unsigned char *dwCodeBeginClear;
	unsigned long dwSizeOfCode;
	unsigned long dwSizeOfCodeClear;
	unsigned long dwPassWord;
	unsigned long dwOldPageProtection;
	unsigned char biOptions;
}CodeObfuscation;

void _stdcall BeginEncryptCode(unsigned long dwPassWord,CodeObfuscation *lpEncryptStruct);
void _stdcall EndEncryptCode(CodeObfuscation *lpEncryptStruct,unsigned long dwDeadBuffer);

#define BeginEncryption(AddressOfCodeObfuscationStruct) \
	BeginEncryptCode(0xDEADBAFF,AddressOfCodeObfuscationStruct)
	/*__asm push AddressOfCodeObfuscationStruct;\
	__asm push 0xDEADBAFF;\
	__asm call BeginEncryptCode;*/

#define EndEncryption(AddressOfCodeObfuscationStruct) \
	EndEncryptCode(AddressOfCodeObfuscationStruct,0xDEADBAFF)
	/*__asm push 0xDEADBAFF;\
	__asm push AddressOfCodeObfuscationStruct;\
	__asm call EndEncryptCode;*/

#endif //CODE_OBFUSCATION_H