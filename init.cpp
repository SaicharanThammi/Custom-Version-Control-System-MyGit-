// src/init.cpp

#include <iostream>
#include <filesystem>
#include <fstream>
#include "init.hpp"
using namespace std;
namespace fs =  filesystem;

void initializeRepository() {
    // Root directory for the repository
     string rootDir = ".mygit";

    try {
        // Check if the directory already exists
        if (fs::exists(rootDir)) {
             cout << "Repository already exists in this directory.\n";
        } else {
            // Create the .mygit directory and subdirectories
            fs::create_directory(rootDir);
            fs::create_directory(rootDir + "/objects");
            fs::create_directory(rootDir + "/refs");
            fs::create_directory(rootDir + "/refs/heads");
            fs::create_directory(rootDir + "/refs/tags");

            // Create the HEAD file
             ofstream headFile(rootDir + "/HEAD");
            headFile << "ref: refs/heads/master\n";
            headFile.close();

            // Create the config file (optional, placeholder for now)
             ofstream configFile(rootDir + "/config");
            configFile << "[core]\nrepositoryformatversion = 0\nfilemode = true\nbare = false\n";
            configFile.close();

            // Create the description file (optional, placeholder for now)
             ofstream descriptionFile(rootDir + "/description");
            descriptionFile << "Unnamed repository; edit this file 'description' to name the repository.\n";
            descriptionFile.close();

             cout << "Initialized empty MyGit repository in " << fs::absolute(rootDir) << "\n";
        }
    } catch (const fs::filesystem_error& e) {
         cerr << "Filesystem error: " << e.what() << '\n';
    } catch (const  exception& e) {
         cerr << "Error: " << e.what() << '\n';
    }
}
