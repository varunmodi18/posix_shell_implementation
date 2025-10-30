#include "basic.h"
#include <iostream>
#include <unistd.h>
#include <limits.h>
#include <vector>
#include <cerrno>
#include <cstring>
#include <fcntl.h>      
#include <sys/stat.h>   
#include <sys/types.h>
using namespace std;

/* void update_prev_loc() {

    char cwd[PATH_MAX];
    getcwd(cwd, sizeof(cwd));
    const char* filename = "prev_loc.txt";
    int prev_loc_file = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    size_t len = strnlen(cwd, sizeof(cwd));
    write(prev_loc_file, cwd, len);
    close(prev_loc_file);
    return;

}*/


void cd(string homepath, vector<string> command) {

    if (command.size() > 2) {
        cout << "Invalid arguments for error handling";
        return;
    }

    char cwd[PATH_MAX];
    getcwd(cwd, sizeof(cwd));
    
    if (command.size() == 1 || command[1] == "~") {
        //update_prev_loc();
        chdir(homepath.c_str());
        return;
    }
    else if (command[1] == ".") {
        return;
    }
    else if (command[1] == "..") {
        //update_prev_loc();
        for (int i = sizeof(cwd); i >= 0; i--) {
            if (cwd[i] == '/') {
                cwd[i] = '\0';
                break;
            }
        }
        chdir(cwd);
    }
    else if (command[1] == "-") {

        /*char path[PATH_MAX];
        int prev_loc_file = open("prev_loc.txt", O_RDONLY, 0644);
        ssize_t n = read(prev_loc_file, path, sizeof(path) - 1);
        path[n] = '\0';
        close(prev_loc_file);
        cout << path << endl;
        update_prev_loc();
        chdir(path);*/

    }
    else {
        //update_prev_loc();
        if (chdir((string(cwd) + "/" + command[1]).c_str()) == -1) {
            cerr << "cd: " << command[1] << ": " << strerror(errno) << endl;
        }

    }

}

void echo(vector<string> command) {

    string print_string;
    for (int i = 1; i < command.size(); i++) {
        print_string = print_string + command[i] + " ";
    }
    cout << print_string << endl;

}

void pwd() {

    char cwd[PATH_MAX];
    getcwd(cwd, sizeof(cwd));
    cout << cwd << endl;

}