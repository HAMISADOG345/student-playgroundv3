//
// Created by rowan on 11/8/2026.
//

#ifndef UNTITLED8_LOCALHOST_H
#define UNTITLED8_LOCALHOST_H
#include <string>

using namespace std;

class __declspec(dllexport) localhost {
    public:
        localhost();
        void host(int port);
        void cmdPrintln(string txt);
};


#endif //UNTITLED8_LOCALHOST_H
