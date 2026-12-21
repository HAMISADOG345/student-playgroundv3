//
// Created by rowan on 12/18/2026.
//

#include "localhost.h"
#include "httplib.h"
#include "../cmdPrint/cmdPrint.h"

using namespace httplib;
PRINT P;

LOCALHOST::LOCALHOST() {

}

extern "C" __declspec(dllexport) void LH(int PORT = 8000, std::string TAR_FOLDER = "./site") {
    Server SERVER;
    SERVER.set_mount_point("/", TAR_FOLDER);
    SERVER.listen("0.0.0.0", PORT);
}
