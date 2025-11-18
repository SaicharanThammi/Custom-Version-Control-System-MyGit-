# 📦 Custom Version Control System – MyGit

**MyGit** is a simplified, educational version control system inspired by Git.  
It implements core version-control operations such as `init`, `add`, `commit`, `log`, `checkout`, `hash-object`, `write-tree`, and `ls-tree`.

This project demonstrates how version control works internally by manually managing file snapshots, object hashing, commit trees, and workspace restoration.

---

## 🚀 Features

### ✔️ `mygit init`
Initializes a new MyGit repository by creating:

.mygit/
objects/
refs/
HEAD

yaml
Copy code

---

### ✔️ `mygit add <file>`
- Hashes file contents using SHA-1  
- Stores the blob object inside `.mygit/objects/`  
- Marks the file as *staged* for commit

---

### ✔️ `mygit commit -m "<message>"`
Creates a commit object that includes:
- Commit message  
- Timestamp  
- Parent commit (if exists)  
- Reference to a tree object for the project snapshot  

Updates `HEAD` to the new commit.

---

### ✔️ `mygit log`
Displays commit history by reading commit objects recursively via parent links.

---

### ✔️ `mygit checkout <commit-hash>`
Restores all files in the working directory to the state stored in the given commit.

---

### ✔️ `mygit hash-object <file>`
- Computes SHA-1 of the file  
- Stores it as a blob in `.mygit/objects/`  
- Returns the hash

---

### ✔️ `mygit write-tree`
Constructs a tree object that represents the directory structure and points to file blobs.

---

### ✔️ `mygit ls-tree <tree-hash>`
Lists the contents of a tree object (files + subtrees).

---

## 📁 Project Structure

├── add.cpp / add.hpp
├── cat_file.cpp / cat_file.hpp
├── checkout.cpp / checkout.hpp
├── commit.cpp / commit.hpp
├── hash_object.cpp / hash_object.hpp
├── init.cpp / init.hpp
├── log.cpp / log.hpp
├── ls_tree.cpp / ls_tree.hpp
├── write_tree.cpp / write_tree.hpp
├── utils.cpp / utils.hpp
├── mygit.cpp
└── Makefile

yaml
Copy code

---

## 🛠️ Build Instructions

Compile using the provided Makefile:

```bash
make
This produces an executable named:

nginx
Copy code
mygit
🧪 Example Usage
bash
Copy code
./mygit init
./mygit add file.txt
./mygit commit -m "Initial commit"
./mygit log
./mygit checkout <commit-hash>
🎯 Purpose