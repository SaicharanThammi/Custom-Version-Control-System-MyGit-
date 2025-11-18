// src/ls_tree.cpp

#include "ls_tree.hpp"
#include "utils.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <filesystem>
#include <stdexcept>
using namespace std;
namespace fs =  filesystem;

void listTree(const  string& treeSha, bool nameOnly) {
    try {
        // Prepare the path to the tree object
        fs::path treePath = ".mygit/objects/" + treeSha;

        if (!fs::exists(treePath)) {
            throw  ios_base::failure("Tree object not found: " + treeSha);
        }

        // Read the tree object
         ifstream treeFile(treePath,  ios::binary);
        if (!treeFile) {
            throw  ios_base::failure("Unable to open tree object file: " + treePath.string());
        }

        // Decompress the tree object content
         ostringstream oss;
        oss << treeFile.rdbuf();
         string compressedContent = oss.str();
         string treeContent = decompressData(compressedContent);

        // Process the tree content line by line
         istringstream contentStream(treeContent);
         string line;
        while ( getline(contentStream, line)) {
             istringstream lineStream(line);
             string mode, type, hash, name;

            // The tree entry format is: mode type sha name
            lineStream >> mode >> type >> hash >> name;

             if (nameOnly) {
                  cout << name << "\n";
            } else {
                cout << mode << " " << type << " " << hash << " " << name << "\n";
                }

        }

    } catch (const  exception& e) {
         cerr << "Error: " << e.what() << "\n";
    }
}
