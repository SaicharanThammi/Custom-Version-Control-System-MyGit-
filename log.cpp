
// src/log.cpp

#include "log.hpp"
#include "utils.hpp"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <sstream>
#include <vector>
using namespace std;
namespace fs =  filesystem;

// Function to read commit log and display details from latest to oldest
void displayLog() {
    try {
        fs::path headPath = ".mygit/HEAD";
        if (!fs::exists(headPath)) {
             cerr << "Error: No HEAD found. Repository might not be initialized.\n";
            return;
        }

        // Read the HEAD to get the latest commit SHA
         ifstream headFile(headPath);
         string ref;
         getline(headFile, ref);
        if (ref.find("ref: ") != 0) {
             cerr << "Error: HEAD does not point to a valid reference.\n";
            return;
        }
         string refPath = ref.substr(5);
        fs::path commitPath = ".mygit/" + refPath;

        if (!fs::exists(commitPath)) {
             cerr << "Error: No commit found.\n";
            return;
        }

        // Follow the commit chain to display all commits in reverse chronological order
         string currentCommitSha;
         getline( ifstream(commitPath), currentCommitSha);
        while (!currentCommitSha.empty()) {
            fs::path commitObjectPath = ".mygit/objects/" + currentCommitSha;
            if (!fs::exists(commitObjectPath)) {
                 cerr << "Error: Commit object not found: " << currentCommitSha << "\n";
                return;
            }

            // Read the commit object
             ifstream commitFile(commitObjectPath,  ios::binary);
            if (!commitFile) {
                 cerr << "Error: Unable to open commit file for reading: " << commitObjectPath.string() << "\n";
                return;
            }

             ostringstream oss;
            oss << commitFile.rdbuf();
             string commitContent = decompressData(oss.str());

            // Parse commit content
             istringstream commitStream(commitContent);
             string line;
             string parentSha;
             string author;
             string committer;
             string timestamp;
             string message;
            bool isMessage = false;

            while ( getline(commitStream, line)) {
                if (line.find("parent ") == 0) {
                    parentSha = line.substr(7);
                } else if (line.find("author ") == 0) {
                    author = line;
                } else if (line.find("committer ") == 0) {
                    committer = line;
                    size_t pos = line.find_last_of(' ');
                    if (pos !=  string::npos) {
                        timestamp = line.substr(pos + 1);
                    }
                } else if (line.empty()) {
                    isMessage = true; // The commit message follows the empty line
                } else if (isMessage) {
                    message += line + "\n";
                }
            }

            // Display commit details
             cout << "Commit: " << currentCommitSha << "\n";
            if (!parentSha.empty()) {
                 cout << "Parent: " << parentSha << "\n";
            }
            if (!author.empty()) {
                 cout << author << "\n";
            }
            if (!committer.empty()) {
                 cout << committer << "\n";
            }
            if (!timestamp.empty()) {
                 cout << "Date: " << timestamp << "\n";
            }
            if (!message.empty()) {
                 cout << "\n    " << message << "\n";
            }
             cout << "-------------------------\n";

            // Move to the parent commit
            currentCommitSha = parentSha;
        }

    } catch (const  exception& e) {
         cerr << "Error: " << e.what() << "\n";
    }
}
