//
// Created by rowan on 11/8/2026.
//

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#endif
#include "httplib.h"
#include <windows.h>
#include "localhost.h"
#include <string>
#include <chrono>
#include <thread>
#include <shellapi.h>
#include <filesystem>

using namespace httplib;
using namespace std;

atomic<Server*> global_server_ptr(nullptr);
auto last_heartbeat = chrono::steady_clock::now();

typedef void (*func)(const char*);

localhost::localhost() {}

void localhost::cmdPrintln(string txt) {
    HMODULE printlndll = LoadLibraryA("cmdprintln.dll");
    if (!printlndll) return;

    func cmdprintln = (func)GetProcAddress(printlndll, "cmdprintln");
    if (!cmdprintln) {
        FreeLibrary(printlndll);
        return;
    }
    cmdprintln(txt.c_str());
    FreeLibrary(printlndll);
}

void localhost::host(int port) {
    Server s;
    global_server_ptr = &s;


    s.set_file_request_handler([](const Request&, Response& res) {
        res.set_header("Cross-Origin-Opener-Policy", "same-origin");
        res.set_header("Cross-Origin-Embedder-Policy", "require-corp");
        res.set_header("Cache-Control", "no-cache");
    });

    s.Get("/heartbeat", [](const Request&, Response& res) {
        last_heartbeat = chrono::steady_clock::now();
        res.status = 200;
        res.set_content("alive", "text/plain");
    });

    s.Post("/input", [](const Request&, Response& res) {
        res.status = 204;
    });

    filesystem::path current_file_path(__FILE__);
    filesystem::path site_dir = current_file_path.parent_path() / "site";
    string absoluteSitePath = site_dir.string();

    s.set_mount_point("/", absoluteSitePath.c_str());

    cmdPrintln("hearing html" + to_string(port));

    s.listen("127.0.0.1", port);

    global_server_ptr = nullptr;
}

extern "C" __declspec(dllexport) void CALLBACK LOCALHOST (
    HWND hwnd,
    HINSTANCE hinst,
    LPSTR lpszCmdLine,
    int nCmdShow
)
{
    localhost h;
    ShellExecuteA(NULL, "open", "http://127.0.0.1:8000", NULL, NULL, SW_SHOWNORMAL);

    last_heartbeat = chrono::steady_clock::now();
    auto startup_time = chrono::steady_clock::now();

    std::thread monitor_thread([&h, startup_time]() {
        bool initial_grace_period = true;

        while (true) {
            Sleep(1000);

            auto now = chrono::steady_clock::now();

            if (initial_grace_period) {
                auto time_since_startup = chrono::duration_cast<chrono::seconds>(now - startup_time).count();

                if (last_heartbeat > startup_time) {
                    initial_grace_period = false;
                }
                else if (time_since_startup > 25) {
                    h.cmdPrintln("no heartbeat in init did u close it or maybe it crashed...");
                    Server* active_svr = global_server_ptr.load();
                    if (active_svr) active_svr->stop();
                    break;
                }

                continue;
            }

            auto elapsed = chrono::duration_cast<chrono::seconds>(now - last_heartbeat).count();
            if (elapsed > 5) {
                Server* active_svr = global_server_ptr.load();
                if (active_svr) {
                    h.cmdPrintln("cant hear html");
                    active_svr->stop();
                }
                break;
            }
        }
    });
    monitor_thread.detach();

    h.host(8000);

    h.cmdPrintln("server stopped");
    ExitProcess(0);
}
