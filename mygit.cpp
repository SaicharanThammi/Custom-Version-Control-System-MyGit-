// src/mygit.cpp

#include <iostream>
#include <string>
#include "init.hpp"
#include "hash_object.hpp"
#include "cat_file.hpp"
#include "write_tree.hpp"
#include "add.hpp"
#include "ls_tree.hpp"
#include "commit.hpp"
#include "log.hpp"
#include "checkout.hpp"
using namespace std;
// ...


// ...

int main(int argc, char* argv[]) {
    if (argc > 1) {
         string command = argv[1];
        
        if (command == "init") {
            initializeRepository();
        } else if (command == "log") {
            displayLog();
        }else if (command == "checkout") {
            if (argc < 3) {
                   cout << "Usage: ./mygit checkout <commit_sha>\n";
             } else {
                 string commitSha = argv[2];
                  gitCheckout::checkoutCommit(commitSha);
             }
}
  
        else if (command == "hash-object") {
            if (argc < 3) {
                 cout << "Usage: ./mygit hash-object [-w] <file>\n";
            } else {
                bool writeBlob = false;
                 string filePath;
                
                if ( string(argv[2]) == "-w") {
                    if (argc < 4) {
                         cout << "Usage: ./mygit hash-object [-w] <file>\n";
                        return 1;
                    }
                    writeBlob = true;
                    filePath = argv[3];
                } else {
                    filePath = argv[2];
                }

                hashObject(filePath, writeBlob);
            }
        } else if (command == "cat-file") {
            if (argc < 4) {
                 cout << "Usage: ./mygit cat-file <flag> <file_sha>\n";
            } else {
                 string flag = argv[2];
                 string fileSha = argv[3];
                catFile(flag, fileSha);
            }
        } else if (command == "commit") {
            if (argc >= 3 &&  string(argv[2]) == "-m" && argc >= 4) {
                 string commitMessage = argv[3];
                gitCommit::commitChanges(commitMessage);
            } else if (argc == 2) {
                gitCommit::commitChanges("Default commit message");
            } else {
                 cout << "Usage: ./mygit commit [-m \"Commit message\"]\n";
            }
        } else if (command == "write-tree") {
            writeTree();
        } else if (command == "add") {
            if (argc < 3) {
                 cout << "Usage: ./mygit add <file>\n";
            } else {
                 string filePath = argv[2];
                addFile(filePath);
            }
        } else if (command == "ls-tree") {
            if (argc < 3) {
                 cout << "Usage: ./mygit ls-tree [--name-only] <tree_sha>\n";
            } else {
                bool nameOnly = false;
                 string treeSha;

                if ( string(argv[2]) == "--name-only") {
                    if (argc < 4) {
                         cout << "Usage: ./mygit ls-tree [--name-only] <tree_sha>\n";
                        return 1;
                    }
                    nameOnly = true;
                    treeSha = argv[3];
                } else {
                    treeSha = argv[2];
                }

                listTree(treeSha, nameOnly);
            }
        } else {
             cout << "Unknown command: " << command << "\n";
             cout << "Available commands: init, hash-object, cat-file, write-tree, add, ls-tree, commit, log\n";
        }
    } else {
         cout << "Usage: ./mygit <command>\n";
    }
    
    return 0;
}
