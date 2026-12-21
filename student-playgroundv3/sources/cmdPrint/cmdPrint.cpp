//
// Created by rowan on 12/18/2026.
//

#include "cmdPrint.h"

#include <iostream>
#include <windows.h>

using namespace std;

PRINT::PRINT() {

}

void PRINT::CMDPRINT(string txt) {
    if (!AttachConsole(ATTACH_PARENT_PROCESS)) {
        AllocConsole();
    }

    FILE* fp;
    freopen("CONOUT$", "r", stderr);
    freopen("CONOUT$", "w", stdout);

    cout << txt << endl;
}

void PRINT::MSG_BOX(string txt) {
    MessageBoxA(NULL, txt.c_str(), txt.c_str(), MB_OK);
}