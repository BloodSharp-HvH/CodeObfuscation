#include <stdio.h>
#include "codeencryption.h"

#pragma optimize("",off)
_declspec(noinline)int sumar(int a,int b)
{
	int iRetval;
	CodeEncryption cdProtection;
	cdProtection.dwPassWord=0xDEADBAFF;
	cdProtection.biOptions=ENCRYPTION_PAGE_PROTECTIONS|ENCRYPTION_CLEAR_CODE;
	iRetval=a;
	BeginEncryption(&cdProtection);
	iRetval+=b;
	EndEncryption(&cdProtection);
	return iRetval;
}
#pragma optimize("",on)

int main()
{
	int a=5,b=11;
	printf("%i+%i=%i\n",a,b,sumar(a,b));
	printf("%i+%i=%i\n",a,b,sumar(a,b));
	getchar();
	return 0;
}