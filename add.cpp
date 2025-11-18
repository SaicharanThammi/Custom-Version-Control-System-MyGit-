// src/add.cpp

#include "add.hpp"
#include "utils.hpp"
#include <fstream>
#include <sstream>
#include <filesystem>
#include <iostream>
#include <bits/stdc++.h>
namespace fs =  filesystem;
using namespace std;

void addFile(const  string& path) {
    try {
         vector< string> filesToAdd;

        if (path == ".") {
            // Add all files in the current directory recursively
            for (const auto& entry : fs::recursive_directory_iterator(fs::current_path())) {
                if (entry.is_regular_file() && entry.path().string().find("/.mygit") ==  string::npos && entry.path().string().find("/.vscode") ==  string::npos && entry.path().string() != ".mygit/index") {
                    filesToAdd.push_back(entry.path().string());
                }
            }
        } else {
            // Add specific file or directory
            fs::path filePath = path;
            if (fs::exists(filePath)) {
                if (fs::is_regular_file(filePath) && filePath.string().find("/.mygit") ==  string::npos && filePath.string().find("/.vscode") ==  string::npos) {
                    filesToAdd.push_back(filePath.string());
                } else if (fs::is_directory(filePath)) {
                    for (const auto& entry : fs::recursive_directory_iterator(filePath)) {
                        if (entry.is_regular_file() && entry.path().string().find("/.mygit") ==  string::npos && entry.path().string().find("/.vscode") ==  string::npos) {
                            filesToAdd.push_back(entry.path().string());
                        }
                    }
                }
            } else {
                throw  ios_base::failure("Path not found: " + path);
            }
        }

        // Open or create the index file
         ofstream indexFile(".mygit/index",  ios::app);
        if (!indexFile) {
            throw  ios_base::failure("Unable to open or create index file");
        }

        // Hash files and add them to the index
        for (const auto& file : filesToAdd) {
             ifstream fileStream(file,  ios::binary);
            if (!fileStream) {
                throw  ios_base::failure("Unable to open file: " + file);
            }

             ostringstream oss;
            oss << fileStream.rdbuf();
             string fileContent = oss.str();
             string fileHash = calculateSHA1(fileContent);

            // Write the file details to the index file in the format similar to Git
            indexFile << "100644 blob " << fileHash << "\t" << file << "\n";
             cout << "Added to staging: " << file << " (" << fileHash << ")\n";
        }

    } catch (const  exception& e) {
         cerr << "Error: " << e.what() << "\n";
    }
}