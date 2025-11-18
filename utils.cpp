// src/utils.cpp

#include "utils.hpp"
#include <openssl/sha.h> // For SHA-1 hash
#include <zlib.h>        // For compression
#include <sstream>
#include <iomanip>
using namespace std;
// Definition of SHA-1 hash calculation function
 string calculateSHA1(const  string& data) {
    unsigned char hash[SHA_DIGEST_LENGTH];
    SHA1(reinterpret_cast<const unsigned char*>(data.c_str()), data.size(), hash);

     ostringstream oss;
    for (int i = 0; i < SHA_DIGEST_LENGTH; ++i) {
        oss <<  hex <<  setw(2) <<  setfill('0') << (int)hash[i];
    }
    return oss.str();
}

// Definition of data compression function
 string compressData(const  string& data) {
    uLongf compressedSize = compressBound(data.size());
     string compressedData(compressedSize, '\0');

    if (compress(reinterpret_cast<Bytef*>(&compressedData[0]), &compressedSize, 
                 reinterpret_cast<const Bytef*>(data.c_str()), data.size()) != Z_OK) {
        throw  runtime_error("Failed to compress data.");
    }
    compressedData.resize(compressedSize);
    return compressedData;
}

// Definition of data decompression function
 string decompressData(const  string& compressedData) {
    z_stream zs;
    zs.zalloc = Z_NULL;
    zs.zfree = Z_NULL;
    zs.opaque = Z_NULL;
    zs.avail_in = compressedData.size();
    zs.next_in = reinterpret_cast<Bytef*>(const_cast<char*>(compressedData.data()));

    if (inflateInit(&zs) != Z_OK) {
        throw  runtime_error("Failed to initialize decompression.");
    }

     string decompressedData;
    char buffer[16384]; // Use a 16 KB buffer for decompression
    int ret;

    do {
        zs.next_out = reinterpret_cast<Bytef*>(buffer);
        zs.avail_out = sizeof(buffer);

        ret = inflate(&zs, 0);
        if (ret == Z_STREAM_ERROR || ret == Z_DATA_ERROR || ret == Z_MEM_ERROR) {
            inflateEnd(&zs);
            throw  runtime_error("Decompression failed: " +  to_string(ret));
        }

        decompressedData.append(buffer, sizeof(buffer) - zs.avail_out);
    } while (ret != Z_STREAM_END);

    inflateEnd(&zs);

    if (ret != Z_STREAM_END) {
        throw  runtime_error("Failed to decompress data completely.");
    }

    return decompressedData;
}
