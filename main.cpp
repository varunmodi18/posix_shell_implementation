#include <iostream>
#include <unistd.h>
#include <limits.h>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <pwd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <algorithm>
#include "basic.h"
#include "directory.h"
#include "search.h"
#include "pinfo_handler.h"
#include "display_history.h"
#include "io_redirection.h"
using namespace std;

string homepath;

void execute_command(vector<string> command) {

    if (find(command.begin(), command.end(), "<")  != command.end() ||
        find(command.begin(), command.end(), ">")  != command.end() ||
        find(command.begin(), command.end(), ">>") != command.end()) {
        io_redirection(command);
    }

    else if (command[0] == "cd") {
        cd(homepath, command);
    }

    else if (command[0] == "echo") {
        echo(command);
    }

    else if (command[0] == "pwd") {
        pwd();
    }

    else if (command[0] == "ls") {
        directory_handler(homepath, command);
    }

    else if (command[0] == "search") {
        search_handler(command);
    }

    else if (command[0] == "pinfo") {
        pinfo_handler(command);
    }

    else if (command[0] == "history") {
        display_history(command);
    }

    else {
        pid_t pid = fork();
        
        if (pid == 0){

            char* args[command.size()+1];
            for (size_t i = 0; i < command.size(); i++) {
                args[i] = const_cast<char*> (command[i].c_str());
            }
            args[command.size()] = nullptr;
            execvp(args[0], args);
            perror("Failed Execution: ");
            _exit(1);
        }

        else if (pid > 0) {

            int status;
            cout << pid << endl;
            if (command[1] != "&") {
                waitpid (pid, &status, 0);
                cout << "Execution completed with status: " << status << endl;
            }

        }

        else {

            perror ("Fork Failed: ");

        }
    }

    return;

}

void update_history(string command) {

    const char* filename = "history.txt";
    int history_file = open(filename, O_RDONLY | O_CREAT, 0644);
    vector<string> history;
    string buffer;
    char ch;
    ssize_t bytes;
    //lseek(history_file, 0, SEEK_SET);
    while ((bytes = read(history_file, &ch, 1)) > 0) {
        if (ch == '\n') {
            history.push_back(buffer);
            buffer.clear();
        } else {
            buffer.push_back(ch);
        }
    }
    if (!buffer.empty()) {
        history.push_back(buffer); // last line if no newline at EOF
    }
    if (history.size() == 20) {
        reverse(history.begin(), history.end());
        history.pop_back();
        reverse(history.begin(), history.end());
    }
    history.push_back(command);
    close(history_file);
    history_file = open(filename, O_WRONLY | O_TRUNC, 0644);
    for (string line : history) {
        string out = line + "\n";
        write(history_file, out.c_str(), out.size());
    }
    close(history_file);
}

string display_path(string cwd, string homepath) {

    if (cwd == homepath) {
        return "~";
    }

    if (cwd.size() > homepath.size() &&
        cwd.compare(0, homepath.size(), homepath) == 0 &&
        cwd[homepath.size()] == '/') 
    {
        return "~" + cwd.substr(homepath.size());
    }

    return cwd;
}

void launch() {

    char cwd[PATH_MAX], hostname[HOST_NAME_MAX];
    const char* username = getenv("USER");
    string command, dp;
    vector<string> command_vector;
    getcwd(cwd, sizeof(cwd));
    homepath = cwd;
    gethostname(hostname, sizeof(hostname));

    while (true) {

        command_vector.clear();

        getcwd(cwd, sizeof(cwd));

        dp = display_path(cwd, homepath);
        
        cout << username << "@" << hostname << ":" << dp << ">" << flush;

        getline(cin, command);
        update_history(command);
        char* token = strtok(&command[0], " \t");
        while (token != nullptr) {
            command_vector.push_back(token);
            token = strtok(nullptr, " \t");
        }

        if (command_vector[0] == "exit") {
            return;
        }
        else {
            execute_command(command_vector);
        }
    }
    return;
}

int main() {

    launch();

    return 0;
}
