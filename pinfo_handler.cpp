#include "pinfo_handler.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unistd.h>     // getpid, readlink
#include <sys/types.h>  // pid_t
#include <limits.h>     // PATH_MAX

using namespace std;

bool parse_stat_line(string line, char& state, long& pgrp, long& tpgid, long& tty_nr) {
    size_t rparen = line.rfind(')');
    if (rparen == string::npos) return false;

    string after = (rparen + 2 < line.size()) ? line.substr(rparen + 2) : "";
    istringstream iss(after);

    state = '?';
    long ppid = 0, session = 0, flags = 0;
    iss >> state >> ppid >> pgrp >> session >> tty_nr >> tpgid >> flags;
    return !iss.fail();
}

string read_state_from_status(pid_t pid) {
    string path = "/proc/" + to_string(pid) + "/status";
    ifstream fin(path);
    if (!fin.is_open()) return "";

    string line;
    while (getline(fin, line)) {
        if (line.rfind("State:", 0) == 0) {
            size_t pos = line.find(':');
            if (pos == string::npos) return "";
            for (size_t i = pos + 1; i < line.size(); i++) {
                if (!isspace(line[i])) {
                    return string(1, line[i]);
                }
            }
        }
    }
    return "";
}

string read_vmsize_kb(pid_t pid) {
    string path = "/proc/" + to_string(pid) + "/status";
    ifstream fin(path);
    if (fin.is_open()) {
        string line;
        while (getline(fin, line)) {
            if (line.rfind("VmSize:", 0) == 0) {
                istringstream iss(line.substr(7));
                long kb = 0;
                if (iss >> kb) return to_string(kb);
            }
        }
    }

    string statm = "/proc/" + to_string(pid) + "/statm";
    ifstream fin2(statm);
    if (fin2.is_open()) {
        long pages = 0;
        if (fin2 >> pages) {
            long page_kb = sysconf(_SC_PAGESIZE) / 1024;
            return to_string(pages * page_kb);
        }
    }
    return "0";
}

string read_exe_path(pid_t pid) {
    string link = "/proc/" + to_string(pid) + "/exe";
    char buf[PATH_MAX];
    ssize_t n = readlink(link.c_str(), buf, sizeof(buf) - 1);
    if (n == -1) return "";
    buf[n] = '\0';
    return string(buf);
}

bool is_foreground_process(pid_t pid) {
    string path = "/proc/" + to_string(pid) + "/stat";
    ifstream fin(path);
    if (!fin.is_open()) return false;

    string line;
    getline(fin, line);
    if (line.empty()) return false;

    char state = '?';
    long pgrp = -1, tpgid = -2, tty_nr = 0;
    if (!parse_stat_line(line, state, pgrp, tpgid, tty_nr)) return false;
    if (tty_nr == 0) return false;
    return (pgrp == tpgid);
}

string tilde_path(string path) {
    char* home = getenv("HOME");
    if (!home) return path;
    string homeStr = home;
    if (path.rfind(homeStr, 0) == 0) {
        if (path.size() == homeStr.size()) return "~";
        if (path[homeStr.size()] == '/') return "~" + path.substr(homeStr.size());
    }
    return path;
}

char normalize_state(char s) {
    switch (s) {
        case 'R': case 'S': case 'Z': case 'T': return s;
        default: return s;
    }
}

void pinfo_handler(const vector<string>& command) {
    pid_t pid = 0;
    if (command.size() == 1) {
        pid = getpid();
    } else {
        try {
            long long x = stoll(command[1]);
            if (x <= 0) throw invalid_argument("pid non-positive");
            pid = (pid_t)x;
        } catch (...) {
            cerr << "pinfo: invalid pid \"" << command[1] << "\"\n";
            return;
        }
    }

    string s = read_state_from_status(pid);
    if (s.empty()) {
        cerr << "pinfo: cannot access /proc/" << pid << "\n";
        return;
    }
    char state = normalize_state(s[0]);

    bool fg = is_foreground_process(pid);
    string status_out(1, state);
    if (fg && (state == 'R' || state == 'S')) {
        status_out += '+';
    }

    string vm_kb = read_vmsize_kb(pid);
    string exe = tilde_path(read_exe_path(pid));
    if (exe.empty()) exe = "N/A";

    cout << "Process Status -- " << status_out << "\n";
    cout << "memory -- " << vm_kb << " {Virtual Memory}\n";
    cout << "Executable Path -- " << exe << "\n";
}
