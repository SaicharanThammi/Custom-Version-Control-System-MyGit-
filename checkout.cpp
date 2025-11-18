// src/checkout.cpp

#include "checkout.hpp"
#include "utils.hpp"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <sstream>
#include <vector>
#include <stdexcept>
using namespace std;
namespace fs =  filesystem;

namespace gitCheckout {

void checkoutCommit(const  string& commitSha) {
    try {
        // Step 1: Locate the commit object
        fs::path commitObjectPath = ".mygit/objects/" + commitSha;
        if (!fs::exists(commitObjectPath)) {
            throw  ios_base::failure("Error: Commit not found: " + commitSha);
        }

        // Step 2: Read the commit object to extract the tree SHA
         ifstream commitFile(commitObjectPath,  ios::binary);
        if (!commitFile) {
            throw  ios_base::failure("Error: Unable to open commit object file: " + commitObjectPath.string());
        }

         ostringstream oss;
        oss << commitFile.rdbuf();
         string commitContent = decompressData(oss.str());

         istringstream commitStream(commitContent);
         string line;
         string treeSha;
        while ( getline(commitStream, line)) {
            if (line.find("tree ") == 0) {
                treeSha = line.substr(5);
                break;
            }
        }

        if (treeSha.empty()) {
            throw  runtime_error("Error: Tree SHA not found in commit object.");
        }

        // Step 3: Create a checkout directory
        fs::path checkoutDir = "checkout";
        fs::remove_all(checkoutDir); // Clear any existing checkout directory
        fs::create_directory(checkoutDir);

        // Step 4: Restore the tree using DFS
        restoreTree(treeSha, checkoutDir.string());

         cout << "[MyGit] Successfully checked out commit: " << commitSha << "\n";
    } catch (const  exception& e) {
         cerr << "Error: " << e.what() << "\n";
    }
}
void restoreTree(const  string& treeSha, const  string& targetPath) {
    try {
        fs::path treeObjectPath = ".mygit/objects/" + treeSha;
        if (!fs::exists(treeObjectPath)) {
            // cerr << "Warning: Tree object not found: " << treeSha << "\n";
            return;
        }

        // Read and decompress the tree object
         ifstream treeFile(treeObjectPath,  ios::binary);
        if (!treeFile) {
             cerr << "Warning: Unable to open tree object file: " << treeObjectPath.string() << "\n";
            return;
        }

         ostringstream oss;
        oss << treeFile.rdbuf();
         string treeContent = decompressData(oss.str());

        // Parse and restore tree entries
         istringstream treeStream(treeContent);
         string line;
        while ( getline(treeStream, line)) {
             istringstream lineStream(line);
             string mode, type, sha, filePath;
            lineStream >> mode >> type >> sha >> filePath;

            fs::path fullPath = targetPath + "/" + filePath;

            if (type == "blob") {
                // Restore file from blob
                fs::path blobObjectPath = ".mygit/objects/" + sha;
                if (!fs::exists(blobObjectPath)) {
                     cerr << "Warning: Blob object not found: " << sha << "\n";
                    continue;
                }

                 ifstream blobFile(blobObjectPath,  ios::binary);
                if (!blobFile) {
                     cerr << "Warning: Unable to open blob object file: " << blobObjectPath.string() << "\n";
                    continue;
                }

                 ostringstream blobOss;
                blobOss << blobFile.rdbuf();
                 string fileContent = decompressData(blobOss.str());

                // Write the file to the target path
                fs::create_directories(fullPath.parent_path());
                 ofstream outFile(fullPath,  ios::binary);
                if (!outFile) {
                     cerr << "Warning: Unable to create file: " << fullPath.string() << "\n";
                    continue;
                }
                outFile << fileContent;
            } else if (type == "tree") {
                // Check if directory already exists, if not, create it
                if (!fs::exists(fullPath)) {
                    fs::create_directory(fullPath);
                }
                // Recursively restore sub-tree
                restoreTree(sha, fullPath);
            }
        }
    } catch (const  exception& e) {
         cerr << "Error during restoreTree: " << e.what() << "\n";
    }
}

void restoreTree1(const  string& treeSha, const  string& targetPath) {
    try {
        fs::path treeObjectPath = ".mygit/objects/" + treeSha;
        if (!fs::exists(treeObjectPath)) {
            throw  ios_base::failure("Error: Tree object not found: " + treeSha);
        }

        // Read and decompress the tree object
         ifstream treeFile(treeObjectPath,  ios::binary);
        if (!treeFile) {
            throw  ios_base::failure("Error: Unable to open tree object file: " + treeObjectPath.string());
        }

         ostringstream oss;
        oss << treeFile.rdbuf();
         string treeContent = decompressData(oss.str());

        // Parse and restore tree entries
         istringstream treeStream(treeContent);
         string line;
        while ( getline(treeStream, line)) {
             istringstream lineStream(line);
             string mode, type, sha, filePath;
            lineStream >> mode >> type >> sha >> filePath;

            fs::path fullPath = targetPath + "/" + filePath;

            if (type == "blob") {
                // Restore file from blob
                fs::path blobObjectPath = ".mygit/objects/" + sha;
                if (!fs::exists(blobObjectPath)) {
                    throw  ios_base::failure("Error: Blob object not found: " + sha);
                }

                 ifstream blobFile(blobObjectPath,  ios::binary);
                if (!blobFile) {
                    throw  ios_base::failure("Error: Unable to open blob object file: " + blobObjectPath.string());
                }

                 ostringstream blobOss;
                blobOss << blobFile.rdbuf();
                 string fileContent = decompressData(blobOss.str());

                // Write the file to the target path
                fs::create_directories(fullPath.parent_path());
                 ofstream outFile(fullPath,  ios::binary);
                if (!outFile) {
                    throw  ios_base::failure("Error: Unable to create file: " + fullPath.string());
                }
                outFile << fileContent;
            } else if (type == "tree") {
                // Recursively restore sub-tree
                restoreTree(sha, fullPath.string());
            }
        }
    } catch (const  exception& e) {
         cerr << "Error: " << e.what() << "\n";
    }
}

} // namespace gitCheckout

/*
// src/checkout.cpp

#include "checkout.hpp"
#include "utils.hpp"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <sstream>
#include <vector>
#include <stdexcept>

namespace fs =  filesystem;

namespace gitCheckout {

void checkoutCommit(const  string& commitSha) {
    try {
        // Step 1: Locate the commit object
        fs::path commitObjectPath = ".mygit/objects/" + commitSha;
        if (!fs::exists(commitObjectPath)) {
            throw  ios_base::failure("Error: Commit not found: " + commitSha);
        }

        // Step 2: Read the commit object to extract the tree SHA
         ifstream commitFile(commitObjectPath,  ios::binary);
        if (!commitFile) {
            throw  ios_base::failure("Error: Unable to open commit object file: " + commitObjectPath.string());
        }

         ostringstream oss;
        oss << commitFile.rdbuf();
         string commitContent = decompressData(oss.str());

         istringstream commitStream(commitContent);
         string line;
         string treeSha;
        while ( getline(commitStream, line)) {
            if (line.find("tree ") == 0) {
                treeSha = line.substr(5);
                break;
            }
        }

        if (treeSha.empty()) {
            throw  runtime_error("Error: Tree SHA not found in commit object.");
        }

        // Step 3: Clear the current working directory (except .mygit)
        for (const auto& entry : fs::directory_iterator(".")) {
            if (entry.path().string().find(".mygit") ==  string::npos) {
                fs::remove_all(entry);
            }
        }

        // Step 4: Restore the tree using DFS
        restoreTree(treeSha, ".");

         cout << "[MyGit] Successfully checked out commit: " << commitSha << "\n";
    } catch (const  exception& e) {
         cerr << "Error: " << e.what() << "\n";
    }
}

void restoreTree(const  string& treeSha, const  string& targetPath) {
    try {
        fs::path treeObjectPath = ".mygit/objects/" + treeSha;
        if (!fs::exists(treeObjectPath)) {
            throw  ios_base::failure("Error: Tree object not found: " + treeSha);
        }

        // Read and decompress the tree object
         ifstream treeFile(treeObjectPath,  ios::binary);
        if (!treeFile) {
            throw  ios_base::failure("Error: Unable to open tree object file: " + treeObjectPath.string());
        }

         ostringstream oss;
        oss << treeFile.rdbuf();
         string treeContent = decompressData(oss.str());

        // Parse and restore tree entries
         istringstream treeStream(treeContent);
         string line;
        while ( getline(treeStream, line)) {
             istringstream lineStream(line);
             string mode, type, sha, filePath;
            lineStream >> mode >> type >> sha >> filePath;

            fs::path fullPath = targetPath + "/" + filePath;

            if (type == "blob") {
                // Restore file from blob
                fs::path blobObjectPath = ".mygit/objects/" + sha;
                if (!fs::exists(blobObjectPath)) {
                    throw  ios_base::failure("Error: Blob object not found: " + sha);
                }

                 ifstream blobFile(blobObjectPath,  ios::binary);
                if (!blobFile) {
                    throw  ios_base::failure("Error: Unable to open blob object file: " + blobObjectPath.string());
                }

                 ostringstream blobOss;
                blobOss << blobFile.rdbuf();
                 string fileContent = decompressData(blobOss.str());

                // Write the file to the target path
                fs::create_directories(fullPath.parent_path());
                 ofstream outFile(fullPath,  ios::binary);
                if (!outFile) {
                    throw  ios_base::failure("Error: Unable to create file: " + fullPath.string());
                }
                outFile << fileContent;
            } else if (type == "tree") {
                // Recursively restore sub-tree
                restoreTree(sha, fullPath);
            }
        }
    } catch (const  exception& e) {
         cerr << "Error: " << e.what() << "\n";
    }
}

} // namespace gitCheckout
*/