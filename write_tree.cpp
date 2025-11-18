// src/write_tree.cpp

#include <iostream>
#include <filesystem>
#include <fstream>
#include <sstream>
#include "write_tree.hpp"
#include "utils.hpp"  // Include utility functions
using namespace std;
namespace fs =  filesystem;

// Function to write the current directory structure as a tree object
void writeTree() {
    try {
         ostringstream treeContent;

        for (const auto& entry : fs::recursive_directory_iterator(".")) {
            if (entry.path().string().find(".mygit") !=  string::npos) {
                continue; // Skip .mygit directory
            }

             string entryPath = entry.path().string();
             string relativePath = fs::relative(entryPath, ".");

            if (fs::is_regular_file(entry)) {
                // Read file content
                 ifstream file(entry.path(),  ios::binary);
                if (!file) {
                    throw  ios_base::failure("Unable to open file: " + entryPath);
                }

                 ostringstream oss;
                oss << file.rdbuf();
                 string fileContent = oss.str();

                // Compute hash and store as blob
                 string fileSha = calculateSHA1(fileContent);
                fs::path blobPath = ".mygit/objects/" + fileSha;

                if (!fs::exists(blobPath)) {
                     ofstream outFile(blobPath,  ios::binary);
                    if (!outFile) {
                        throw  ios_base::failure("Unable to write blob: " + blobPath.string());
                    }

                     string compressedContent = compressData(fileContent);
                    outFile << compressedContent;
                }

                // Add entry to tree content
                treeContent <<"100644 blob " << fileSha << " " << relativePath << "\n";
            } else if (fs::is_directory(entry)) {
                treeContent << "040000 tree " << relativePath << "\n";
            }
        }

         string treeObjectContent = treeContent.str();
         string treeSha = calculateSHA1(treeObjectContent);

        fs::path treePath = ".mygit/objects/" + treeSha;
        if (!fs::exists(treePath)) {
             ofstream outFile(treePath,  ios::binary);
            if (!outFile) {
                throw  ios_base::failure("Unable to write tree object: " + treePath.string());
            }

             string compressedTree = compressData(treeObjectContent);
            outFile << compressedTree;
        }

         cout << "Tree SHA-1: " << treeSha << "\n";

    } catch (const  exception& e) {
         cerr << "Error: " << e.what() << "\n";
    }
}
