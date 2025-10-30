#include "directory.h"
#include <iostream>
#include <dirent.h>   
#include <unistd.h>   
#include <limits.h>   
#include <sys/stat.h> 
#include <vector>
#include <string>
#include <pwd.h>  
#include <grp.h>   
#include <ctime>  
#include <iomanip>
#include <cstring>
using namespace std;

void directory_handler(string homepath, vector<string> command) {
    // Get current working directory
    char cwd[PATH_MAX];
    getcwd(cwd, sizeof(cwd));

    if (command.size() == 1 || command[1] == ".") {
        // Open directory
        DIR *dir = opendir(cwd);
        struct dirent *entry;
        struct stat fileStat;
        // Read entries
        while ((entry = readdir(dir)) != nullptr) {
            string name = entry->d_name;
            // Skip ".", ".." and hidden files
            if (name[0] != '.') {
                cout << name << endl;
            }
        }
        closedir(dir);
    }

    else {

        bool all_files    = false, 
             long_form    = false, 
             go_to_parent = false, 
             go_to_home   = false;
        for (int i = 1; i < command.size(); i++) {
            if (command[i] == "-l" || 
                command[i] == "-al" || 
                command[i] == "-la")        long_form    = true;
            if (command[i] == "-a" || 
                command[i] == "-al" || 
                command[i] == "-la")        all_files    = true;
            if (command[i] == "..")         go_to_parent = true;
            if (command[i] == "~" )         go_to_home   = true;
        }

        // Get current working directory
        char cwd[PATH_MAX];
        getcwd(cwd, sizeof(cwd));
        char new_path[PATH_MAX];

        int last = command.size()-1;
        if (command[last].size() > 3) {   
            snprintf(new_path, sizeof(new_path), "%s%s", cwd, command[last].c_str());
            strncpy(cwd, new_path, sizeof(cwd));
            cwd[sizeof(cwd)-1] = '\0';
        }

        if (go_to_parent) {
            for (int i = sizeof(cwd); i >= 0; i--) {
                if (cwd[i] == '/') {
                    cwd[i] = '\0';
                    break;
                }
            }
        }

        if (go_to_home) {
            snprintf(cwd, sizeof(cwd), "%s", homepath.c_str());
        }

        // Open directory
        DIR *dir = opendir(cwd);
        struct dirent *entry;
        struct stat fileStat;

        // Read entries
        while ((entry = readdir(dir)) != nullptr) {

            string name = entry->d_name;

            if (all_files == false && name[0] == '.') continue;
            
            if (long_form) {

                auto permissions = [](mode_t mode) {
                string perms;
                perms += (S_ISDIR(mode)) ? "d" :
                        (S_ISLNK(mode)) ? "l" :
                        (S_ISCHR(mode)) ? "c" :
                        (S_ISBLK(mode)) ? "b" :
                        (S_ISFIFO(mode)) ? "p" :
                        (S_ISSOCK(mode)) ? "s" : "-";

                perms += (mode & S_IRUSR) ? "r" : "-";
                perms += (mode & S_IWUSR) ? "w" : "-";
                perms += (mode & S_IXUSR) ? "x" : "-";

                perms += (mode & S_IRGRP) ? "r" : "-";
                perms += (mode & S_IWGRP) ? "w" : "-";
                perms += (mode & S_IXGRP) ? "x" : "-";

                perms += (mode & S_IROTH) ? "r" : "-";
                perms += (mode & S_IWOTH) ? "w" : "-";
                perms += (mode & S_IXOTH) ? "x" : "-";
                return perms;
            };

                string fullPath = string(cwd) + "/" + name;
                if (stat(fullPath.c_str(), &fileStat) == 0) {
                    // Permissions
                    cout << permissions(fileStat.st_mode) << " ";

                    // Hard links
                    cout << fileStat.st_nlink << " ";

                    // Owner
                    struct passwd *pw = getpwuid(fileStat.st_uid);
                    cout << (pw ? pw->pw_name : to_string(fileStat.st_uid)) << " ";

                    // Group
                    struct group *gr = getgrgid(fileStat.st_gid);
                    cout << (gr ? gr->gr_name : to_string(fileStat.st_gid)) << " ";

                    // Size
                    cout << setw(8) << fileStat.st_size << " ";

                    // Modification time
                    char timebuf[80];
                    struct tm *timeinfo = localtime(&fileStat.st_mtime);
                    strftime(timebuf, sizeof(timebuf), "%b %d %H:%M", timeinfo);
                    cout << timebuf << " ";

                }
            }
            cout << name << endl;
        }
        closedir(dir);
    }

   


    return;
}

