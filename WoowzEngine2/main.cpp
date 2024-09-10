#include <iostream>
#include "Info.h"
#include "CustomConsole.h"

int main(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR args, int ncmdshow) {
    CreateCustomConsole(hInst,hPrevInst,args,ncmdshow);
    std::cout << "Hi - " << VersionFirst << "." << VersionMiddle << "." << VersionEnd << std::endl;
}