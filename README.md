# Custom POSIX-Style Shell

## 📌 Overview
This project is a modular implementation of a custom POSIX-style shell in C++.
The shell supports both **user-defined commands** (implemented within the project) and **system commands** (executed as foreground or background processes), plus **I/O redirection** with `<`, `>`, and `>>`.

---

## ⚙️ Features
- **Command Parsing**
  - Reads user input using `getline`.
  - Handles extra spaces/tabs.
  - Tokenizes input into a `vector<string>`.

- **Built-in Commands**
  - `cd`, `echo`, `pwd` → implemented in [`basic.h`](basic.h) / [`basic.cpp`](basic.cpp)  
  - `ls` → implemented in [`directory.h`](directory.h) / [`directory.cpp`](directory.cpp)  
  - `pinfo` → implemented in [`pinfo_handler.h`](pinfo_handler.h) / [`pinfo_handler.cpp`](pinfo_handler.cpp)  
  - `search` → implemented in [`search.h`](search.h) / [`search.cpp`](search.cpp)  
  - `history` → implemented in [`history.h`](history.h) / [`history.cpp`](history.cpp)  

- **System Commands**
  - Any command not defined in the project is executed as a system command using `execvp`.
  - Supports:
    - **Foreground execution** (default).
    - **Background execution** (append `&` to the command).

- **I/O Redirection (`<`, `>`, `>>`)**
  - Implemented via a dedicated module: [`io_redirection.h`](io_redirection.h) / [`io_redirection.cpp`](io_redirection.cpp).
  - Supports input (`<`), output overwrite (`>`), and output append (`>>`), and **simultaneous** input+output redirection.
  - Behavior:
    - Shows an error if the input file does **not** exist.
    - Creates output files with permissions `0644` if they don’t exist.
    - **Overwrites** output for `>` and **appends** for `>>`.

---

## 🏗️ Project Structure
```
.
├── main.cpp
├── basic.h
├── basic.cpp
├── directory.h
├── directory.cpp
├── pinfo_handler.h
├── pinfo_handler.cpp
├── search.h
├── search.cpp
├── history.h
├── history.cpp
├── io_redirection.h
├── io_redirection.cpp
└── README.md
```

---

## 🧪 Examples
```bash
# output redirection (overwrite)
echo "hello" > output.txt

# input redirection
cat < example.txt

# input + output redirection
sort < file1.txt > lines_sorted.txt

# append
echo "more" >> output.txt
```

---

## 🔧 Build & Run
Compile (add the new module files):
```bash
g++ main.cpp basic.cpp directory.cpp pinfo_handler.cpp search.cpp display_history.cpp io_redirection.cpp -o shell
```
Run:
```bash
gnome-terminal -- ./shell
```

---

## 📖 Notes
- Background processes are indicated by appending `&` (handled in your system-commands path).
- Foreground processes wait for completion before returning to the shell prompt.
- `popen()` is **not used** for process handling.

---

## 👨‍💻 Author
Developed as part of an **Advanced Operating Systems / POSIX Shell Assignment** project.
