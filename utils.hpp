// include/utils.hpp

#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>
using namespace std;
// Declaration of SHA-1 hash calculation function
 string calculateSHA1(const  string& data);

// Declaration of data compression function
 string compressData(const  string& data);

// Declaration of data decompression function
 string decompressData(const  string& data);

#endif // UTILS_HPP
