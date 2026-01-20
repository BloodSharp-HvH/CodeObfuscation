#include <Windows.h>
#include "codeobfuscation.h"

void MBOX()
{
	MessageBox(0,0,0,0);
}

#pragma optimize("",off)
extern "C" __declspec(dllexport)INT WINAPI restar(INT a,INT b)
{
	int iRetval;
	CodeObfuscation cdProtection;
	cdProtection.dwPassWord=0xDEADBAFF;
	cdProtection.biOptions=OBFUSCATION_PAGE_PROTECTIONS|OBFUSCATION_CLEAR_CODE;
	iRetval=a;
	BeginEncryption(&cdProtection);
	MBOX();
	iRetval-=b;
	EndEncryption(&cdProtection);
	return iRetval;
}
#pragma optimize("",on)

BOOL WINAPI DllMain(HINSTANCE hinstDLL,DWORD fdwReason,LPVOID lpvReserved)
{
	if(fdwReason==DLL_PROCESS_ATTACH)
		DisableThreadLibraryCalls(hinstDLL);
	return TRUE;

}