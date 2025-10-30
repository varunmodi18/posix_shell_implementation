#include "search.h"
#include <iostream>
#include <dirent.h>      
#include <vector>
#include <string>  
#include <sys/stat.h>
#include <limits.h>
#include <unistd.h>
#include <cstring>
using namespace std;

bool search(string path, string searching_for) {

    DIR *dir = opendir(path.c_str());
    struct dirent *entry;
    struct stat fileStat;
    bool found = false;
    // Read entries
    while ((entry = readdir(dir)) != nullptr) {
        string name = entry->d_name;
        if (name == "." || name == "..") continue;
        if (name == searching_for){
            closedir(dir);
            return true;
        }
        string fullPath = path + "/" + name;
        if (stat(fullPath.c_str(), &fileStat) == 0) {
            if (S_ISDIR(fileStat.st_mode)) {
                found = search(fullPath, searching_for);
                if (found) break;
            }
        } 
    }
    closedir(dir);
    return found;
}

void search_handler(vector<string> command) {
    if (command.size() != 2) {
        cerr << "Error: missing or extra search argument\n";
        return;
    }
    char cwd[PATH_MAX];
    getcwd(cwd, sizeof(cwd));
    bool found = search(string(cwd), command[1]);
    if (found) {
        cout << "True" << endl;
    }
    else {
        cout << "False" << endl;
    }
}