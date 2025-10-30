#include "display_history.h"
#include <iostream>
#include <vector>
#include <string>
#include <fcntl.h>
#include <unistd.h> 
using namespace std;

void display_history(vector<string> command) {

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
    
    if (command.size() == 1) {

        int size = history.size();
        int start, end;
        if (size > 10) {
            start = size - 10;
        }
        else {
            start = 0;
        }
        end = size;

        for (int i = start; i < end; i++) {
            cout << history[i] << endl;
        }

    }

    else if (command.size() == 2) {

        int length = stoi(command[1]);
        int size = history.size();
        int start, end;
        if (size > length) {
            start = size - length;
        }
        else {
            start = 0;
        }
        end = size;

        for (int i = start; i < end; i++) {
            cout << history[i] << endl;
        }


    }

    else {

        cout << "Invalid arguments" << endl;

    }

}