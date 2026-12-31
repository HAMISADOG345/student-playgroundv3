//
// Created by rowan on 12/18/2026.
//

#include "localhost.h"
#include "httplib.h"
#include "../cmdPrint/cmdPrint.h"
#include <thread>

using namespace httplib;
using namespace std;

Server* FRVR = nullptr;

LOCALHOST::LOCALHOST() {

}

string HTML(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) return "Error: Could not open " + filename;
    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

extern "C" __declspec(dllexport) void LH(int PORT = 8000, string TAR_FOLDER = "site") {

    if (FRVR != nullptr) {return;}

    PRINT P;

    thread([PORT, TAR_FOLDER]() {
        FRVR = new Server();

        FRVR->Get("/", [](const Request&, Response& res) {
            string html = HTML("site/student-playgroundv3.html");
            string links = HTML("site/add.txt");

            string target = "id=\"content-box\">";
            size_t pos = html.find(target);
            if (pos != string::npos) {
                html.insert(pos + target.length(), links);
            }

            res.set_content(html, "text/html");
        });

        FRVR->set_mount_point("/", TAR_FOLDER);

        FRVR->listen("0.0.0.0", PORT);
    }).detach();
}
