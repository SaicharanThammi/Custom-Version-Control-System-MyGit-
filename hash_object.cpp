// src/hash_object.cpp

#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include "hash_object.hpp"
#include "utils.hpp"  // Include utility functions
#include <zlib.h> // For more efficient compression
using namespace std;
namespace fs =  filesystem;

// Function to hash the object and optionally write it to the repository
void hashObject(const  string& filePath, bool writeBlob) {
    try {
        // Read file content
         ifstream file(filePath,  ios::binary);
        if (!file) {
            throw  ios_base::failure("Unable to open file: " + filePath);
        }

         ostringstream oss;
        oss << file.rdbuf();
         string content = oss.str();

        // Calculate SHA-1 hash of the file content
         string sha1Hash = calculateSHA1(content);

        // Print SHA-1 hash
         cout << "SHA-1 Hash: " << sha1Hash << "\n";

        // If -w flag is set, compress and store the file as a blob in .mygit/objects
        if (writeBlob) {
            fs::path objectsDir = ".mygit/objects";
            if (!fs::exists(objectsDir)) {
                 cerr << "Error: Repository not initialized.\n";
                return;
            }

            // Use a more efficient zlib compression level
            uLongf compressedSize = compressBound(content.size());
             string compressedContent(compressedSize, '\0');

            int ret = compress2(reinterpret_cast<Bytef*>(&compressedContent[0]), &compressedSize, 
                                reinterpret_cast<const Bytef*>(content.c_str()), content.size(), Z_BEST_COMPRESSION);
            if (ret != Z_OK) {
                throw  runtime_error("Failed to compress data.");
            }

            compressedContent.resize(compressedSize);

            // Write the compressed content to the blob
            fs::path blobPath = objectsDir / sha1Hash;
            if (!fs::exists(blobPath)) {
                 ofstream outFile(blobPath,  ios::binary);
                if (!outFile) {
                    throw  ios_base::failure("Unable to write blob: " + blobPath.string());
                }
                outFile << compressedContent;
                 cout << "Blob stored in: " << blobPath << "\n";
            }
        }
    } catch (const  exception& e) {
         cerr << "Error: " << e.what() << "\n";
    }
}
