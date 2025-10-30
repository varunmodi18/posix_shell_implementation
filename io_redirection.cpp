#include "io_redirection.h"

#include <iostream>
#include <unistd.h>      // fork, dup2, execvp
#include <sys/wait.h>    // waitpid
#include <fcntl.h>       // open flags
#include <sys/stat.h>    // mode constants
#include <cstring>       // strerror
#include <cerrno>        // errno

using namespace std;

static bool is_redir_token(const string &s) {
    return (s == "<" || s == ">" || s == ">>");
}

void io_redirection(vector<string> command) {
    // Parse for redirection tokens and build the clean argv list
    string infile, outfile;
    bool have_in = false, have_out = false, append = false;

    vector<string> argv_tokens;
    argv_tokens.reserve(command.size());

    for (size_t i = 0; i < command.size(); ++i) {
        const string &tok = command[i];

        if (tok == "<" || tok == ">" || tok == ">>") {
            // Validate that a filename follows
            if (i + 1 >= command.size() || is_redir_token(command[i + 1])) {
                cerr << "Error: missing filename for redirection near '" << tok << "'\n";
                return;
            }

            if (tok == "<") {
                have_in = true;
                infile = command[i + 1];
            } else {
                have_out = true;
                append = (tok == ">>");
                outfile = command[i + 1];
            }
            ++i; // skip the filename
        } else {
            argv_tokens.push_back(tok);
        }
    }

    if (argv_tokens.empty()) {
        cerr << "Error: no command to execute after processing redirection.\n";
        return;
    }

    // Open files as needed
    int in_fd = -1, out_fd = -1;

    if (have_in) {
        in_fd = open(infile.c_str(), O_RDONLY);
        if (in_fd < 0) {
            cerr << "Error: cannot open input file '" << infile << "': " << strerror(errno) << "\n";
            return;
        }
    }

    if (have_out) {
        int flags = O_WRONLY | O_CREAT | (append ? O_APPEND : O_TRUNC);
        out_fd = open(outfile.c_str(), flags, 0644);
        if (out_fd < 0) {
            if (in_fd >= 0) close(in_fd);
            cerr << "Error: cannot open output file '" << outfile << "': " << strerror(errno) << "\n";
            return;
        }
    }

    pid_t pid = fork();
    if (pid < 0) {
        if (in_fd >= 0) close(in_fd);
        if (out_fd >= 0) close(out_fd);
        perror("fork");
        return;
    }

    if (pid == 0) {
        // Child: wire up redirections
        if (in_fd >= 0) {
            if (dup2(in_fd, STDIN_FILENO) < 0) {
                perror("dup2 (stdin)");
                _exit(1);
            }
            close(in_fd);
        }
        if (out_fd >= 0) {
            if (dup2(out_fd, STDOUT_FILENO) < 0) {
                perror("dup2 (stdout)");
                _exit(1);
            }
            close(out_fd);
        }

        // Build argv
        // Note: const_cast is OK here because execvp doesn't modify strings.
        vector<char*> argv;
        argv.reserve(argv_tokens.size() + 1);
        for (size_t i = 0; i < argv_tokens.size(); ++i) {
            argv.push_back(const_cast<char*>(argv_tokens[i].c_str()));
        }
        argv.push_back(nullptr);

        execvp(argv[0], argv.data());
        // If execvp returns, it's an error
        perror("execvp");
        _exit(127);
    } else {
        // Parent: close fds we opened, then wait for the child (foreground)
        if (in_fd >= 0) close(in_fd);
        if (out_fd >= 0) close(out_fd);

        int status = 0;
        if (waitpid(pid, &status, 0) < 0) {
            perror("waitpid");
            return;
        }
        // Optional: print/handle status; keeping quiet to mimic typical shell behavior
        (void)status;
    }
}
