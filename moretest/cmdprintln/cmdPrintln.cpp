//
// Created by rowan on 11/8/2026.
//

// 1. Force Windows configurations to load first safely
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>
#include "cmdPrintln.h"
#include <iostream>

using namespace std;

cmdPrintln::cmdPrintln() {

}

void cmdPrintln::CMDPrintln(string txt) {
    if (!AttachConsole(ATTACH_PARENT_PROCESS)) {
        AllocConsole();
    }

    FILE* fp;
    freopen("CONOUT$", "r", stderr);
    freopen("CONOUT$", "w", stdout);

    cout << txt << endl;
}

extern "C" __declspec(dllexport) void cmdprintln(
    const char* txt
){
    cmdPrintln cmdp;

    cmdp.CMDPrintln(txt);
}
