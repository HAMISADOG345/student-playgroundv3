//
// Created by rowan on 12/18/2026.
//
#include "tools.h"
#include "../cmdPrint/cmdPrint.h"
#include <filesystem>
#include <fstream>
#include <urlmon.h>
#include <windows.h>
#include <regex>

using namespace std;
using namespace filesystem;

PRINT P;

TOOLS::TOOLS() {

}

void TOOLS::CREATFILE(string PATH, string FILEC) {
    ofstream file(PATH);
    if (file.is_open()) {
        P.CMDPRINT("CRT at:" + PATH + " " + "CON:" + FILEC);
        file << FILEC;
    } else {
        P.CMDPRINT("not found:" + PATH);
    }
}

void TOOLS::GET(string URL, string TAR_FOLDER = "site") {
    string CMDB = R"("tar -xf temp.zip -C \"")" + TAR_FOLDER + R"("\"")";

    if (URL.ends_with(".zip")) {
        system(("curl -sL \"" + URL + "\" -o temp.zip").c_str());
        system((CMDB).c_str());
        remove("temp.zip");
    } else if (URL.ends_with(".html")) {
        string filename = path(URL).filename().string();
        string savePathB = TAR_FOLDER + "/" + filename;
        path savePath = path(savePathB);
        system(("curl -sL \"" + URL + "\" -o \"" + savePath.string() + "\"").c_str());

        ofstream file("site/add.txt");
        if (!file.is_open()) {
            cout << "cant open file" << endl;
        } else {
            string addB = R"(<a href=")" + filename + R"("><h1>)" + filename + R"(</h1></a>)";
            file << addB;
        }
        file.close();
    } else {
        string filename = path(URL).filename().string();
        string savePathB = TAR_FOLDER + "/" + filename;
        path savePath = path(savePathB);
        system(("curl -sL \"" + URL + "\" -o \"" + savePath.string() + "\"").c_str());
    }

    P.CMDPRINT("downloaded stuff");
}

extern "C" __declspec(dllexport) void SETUP_LH() {
    TOOLS S;
    if (create_directory("site")) {
        P.CMDPRINT("setting up LH");
        S.CREATFILE("site/add.txt", "ADDED LINKS:");
        S.CREATFILE("site/student-playgroundv3.html", R"(<!DOCTYPE html><html lang="en"><head><meta charset="UTF-8"><title>Title</title></head><body><h1>HI HELLO llllloooocccaaaalllhhhoooossssttttt</h1><a href="time-shooter-3-main/tms3.html"><h1>time shooter 3</h1></a><a href="BasketRandom-gh-pages/index.html"><h1>basket random</h1></a><div id="add"><img src="Screenshot%202026-12-30%20191354.png"><img src="Screenshot%202026-12-01%20170954.png"><img src="Screenshot%202026-10-28%20151901.png"></div></body></html>)");
        S.GET("https://github.com/HAMISADOG345/student-playgroundv3/blob/main/Screenshot%202026-10-28%20151901.png");
        S.GET("https://github.com/HAMISADOG345/student-playgroundv3/blob/main/Screenshot%202026-12-01%20170954.png");
        S.GET("https://github.com/HAMISADOG345/student-playgroundv3/blob/main/Screenshot%202026-12-30%20191354.png");
    } else {
        P.CMDPRINT("LETS GOOOOO");
        P.CMDPRINT("if u delete add.txt i'll cook u in more ways than 1");
    }
}

extern "C" __declspec(dllexport) void DOWNLOAD(string URL, string TAR_FOLDER = "site") {
    string CMDB = R"("tar -xf temp.zip -C \"")" + TAR_FOLDER + R"("\"")";

    if (URL.ends_with(".zip")) {
        system(("curl -sL \"" + URL + "\" -o temp.zip").c_str());
        system((CMDB).c_str());
        remove("temp.zip");
    } else if (URL.ends_with(".html")) {
        string filename = path(URL).filename().string();
        string savePathB = TAR_FOLDER + "/" + filename;
        path savePath = path(savePathB);
        system(("curl -sL \"" + URL + "\" -o \"" + savePath.string() + "\"").c_str());

        ofstream file("site/add.txt");
        if (!file.is_open()) {
            cout << "cant open file" << endl;
        } else {
            string addB = R"(<a href=")" + filename + R"("><h1>)" + filename + R"(</h1></a>)";
            file << addB;
        }
        file.close();
    } else {
        string filename = path(URL).filename().string();
        string savePathB = TAR_FOLDER + "/" + filename;
        path savePath = path(savePathB);
        system(("curl -sL \"" + URL + "\" -o \"" + savePath.string() + "\"").c_str());
    }

    P.CMDPRINT("downloaded stuff");
}

extern "C" __declspec(dllexport) void DOWNLOADLOCAL(string TAR_FILE, string TAR_DEST = R"(Users\rowan\CLionProjects\untitled17\site)") {
    if (TAR_FILE.ends_with(".zip")) {
        string CMDB = R"(tar -xf ")" + TAR_FILE + R"(" -C C:\)" + TAR_DEST;
        system(CMDB.c_str());

        string directoryName = path(TAR_FILE).stem().string();
        string directory = regex_replace(directoryName, regex(R"(\s*\(\d+\)$)"), "");

        ofstream file("site/add.txt");
        if (!file.is_open()) {
            cout << "cant open file" << endl;
        } else {
            string addB = R"(<a href=")" + directory + R"(/index.html)" + R"("><h1>)" + directory + R"(</h1></a>)";
            file << addB;
        }
        file.close();

        P.CMDPRINT("downloaded stuff");
    } else if (TAR_FILE.ends_with(".html")) {
        string CMDB = "copy " + TAR_FILE + " " + R"(C:\)" + TAR_DEST;
        system(CMDB.c_str());

        string filename = path(TAR_FILE).filename().string();

        ofstream file("site/add.txt");
        if (!file.is_open()) {
            cout << "cant open file" << endl;
        } else {
            string addB = R"(<a href=")" + filename + R"("><h1>)" + filename + R"("</h1></a>)";
            file << addB;
        }
        file.close();

        P.CMDPRINT("downloaded stuff");
    } else {
        P.CMDPRINT("not valid");
    }
}

extern "C" __declspec(dllexport) void PRNT(string txt) {
    P.CMDPRINT(txt);
}