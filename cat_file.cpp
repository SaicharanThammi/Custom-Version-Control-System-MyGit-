// src/cat_file.cpp

#include <iostream>
#include <fstream>
#include <filesystem>
#include <sstream>
#include "cat_file.hpp"
#include "utils.hpp"  // Include utility functions
#include <zlib.h>
using namespace std;
namespace fs =  filesystem;

// Function to handle cat-file command
void catFile(const  string& flag, const  string& fileSha) {
    try {
        // Read the object from the .mygit directory
        fs::path objectPath = ".mygit/objects/" + fileSha;

        if (!fs::exists(objectPath)) {
            throw  ios_base::failure("Object not found: " + fileSha);
        }

         ifstream file(objectPath,  ios::binary);
        if (!file) {
            throw  ios_base::failure("Unable to open object file: " + objectPath.string());
        }

         ostringstream oss;
        oss << file.rdbuf();
         string compressedContent = oss.str();

        // Decompress the content
         string decompressedContent;
        const size_t bufferSize = 16384;
        char buffer[bufferSize];

        z_stream zs;
        zs.zalloc = Z_NULL;
        zs.zfree = Z_NULL;
        zs.opaque = Z_NULL;
        zs.avail_in = compressedContent.size();
        zs.next_in = reinterpret_cast<Bytef*>(const_cast<char*>(compressedContent.data()));

        if (inflateInit(&zs) != Z_OK) {
            throw  runtime_error("inflateInit failed");
        }

        int ret;
        do {
            zs.next_out = reinterpret_cast<Bytef*>(buffer);
            zs.avail_out = bufferSize;

            ret = inflate(&zs, 0);
            if (ret == Z_STREAM_ERROR || ret == Z_DATA_ERROR || ret == Z_MEM_ERROR) {
                inflateEnd(&zs);
                throw  runtime_error("inflate failed: " +  to_string(ret));
            }

            decompressedContent.append(buffer, bufferSize - zs.avail_out);
        } while (ret != Z_STREAM_END);

        inflateEnd(&zs);

        if (ret != Z_STREAM_END) {
            throw  runtime_error("Failed to decompress data");
        }

        // Extract the type information from the decompressed content
         istringstream iss(decompressedContent);
         string type, content;

        // The first part should be the type
        iss >> type;
         getline(iss, content);  // Move to the rest of the content

        if (flag == "-p") {
            // Print the actual content of the file (excluding type)
             cout << decompressedContent << "\n";
        } else if (flag == "-s") {
            // Print the size of the file in bytes (excluding the type metadata)
            iss.seekg(0,  ios::end);
             cout << "Size: " << iss.tellg() << " bytes\n";
        } else if (flag == "-t") {
            // Print the type of the object
             string k=type;
             cout << "Type: Blob" << "\n";
        } else {
             cerr << "Unknown flag: " << flag << "\n";
             cerr << "Usage: ./mygit cat-file <flag> <file_sha>\n";
        }
    } catch (const  exception& e) {
         cerr << "Error: " << e.what() << "\n";
    }
}
void catFile1(const  string& flag, const  string& fileSha) {
    try {
        // Read the object from the .mygit directory
        fs::path objectPath = ".mygit/objects/" + fileSha;

        if (!fs::exists(objectPath)) {
            throw  ios_base::failure("Object not found: " + fileSha);
        }

         ifstream file(objectPath,  ios::binary);
        if (!file) {
            throw  ios_base::failure("Unable to open object file: " + objectPath.string());
        }

         ostringstream oss;
        oss << file.rdbuf();
         string compressedContent = oss.str();

        // Decompress the content
         string decompressedContent;
        const size_t bufferSize = 16384;
        char buffer[bufferSize];

        z_stream zs;
        zs.zalloc = Z_NULL;
        zs.zfree = Z_NULL;
        zs.opaque = Z_NULL;
        zs.avail_in = compressedContent.size();
        zs.next_in = reinterpret_cast<Bytef*>(const_cast<char*>(compressedContent.data()));

        if (inflateInit(&zs) != Z_OK) {
            throw  runtime_error("inflateInit failed");
        }

        int ret;
        do {
            zs.next_out = reinterpret_cast<Bytef*>(buffer);
            zs.avail_out = bufferSize;

            ret = inflate(&zs, 0);
            if (ret == Z_STREAM_ERROR || ret == Z_DATA_ERROR || ret == Z_MEM_ERROR) {
                inflateEnd(&zs);
                throw  runtime_error("inflate failed: " +  to_string(ret));
            }

            decompressedContent.append(buffer, bufferSize - zs.avail_out);
        } while (ret != Z_STREAM_END);

        inflateEnd(&zs);

        if (ret != Z_STREAM_END) {
            throw  runtime_error("Failed to decompress data");
        }

        if (flag == "-p") {
            // Print the actual content of the file
             cout << decompressedContent << "\n";
        } else if (flag == "-s") {
            // Print the size of the file in bytes
             cout << "Size: " << decompressedContent.size() << " bytes\n";
        } else if (flag == "-t") {
            // Determine the type of the object
             istringstream iss(decompressedContent);
             string type;
            iss >> type;
             cout << "Type: " << type << "\n";
        } else {
             cerr << "Unknown flag: " << flag << "\n";
             cerr << "Usage: ./mygit cat-file <flag> <file_sha>\n";
        }
    } catch (const  exception& e) {
         cerr << "Error: " << e.what() << "\n";
    }
}
