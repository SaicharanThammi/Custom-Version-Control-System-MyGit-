    // src/commit.cpp

    #include <iostream>
    #include <fstream>
    #include <filesystem>
    #include <sstream>
    #include <chrono>
    #include <iomanip> // For  put_time
    #include "commit.hpp"
    #include "write_tree.hpp"
    #include "utils.hpp"
    #include <zlib.h>
using namespace std;
    namespace fs =  filesystem;


    using namespace std;
    namespace gitCommit {
using namespace std;
    // Forward declaration of generateTreeObject function
    std:: string generateTreeObject();

    void commitChanges(const  string& message) {
        try {
            // Step 1: Write the current tree structure and get the tree SHA
             string treeSha = generateTreeObject();

            // Step 2: Get parent commit SHA if exists
             string parentSha;
            fs::path headPath = ".mygit/HEAD";
            if (fs::exists(headPath)) {
                 ifstream headFile(headPath);
                 string ref;
                 getline(headFile, ref);
                if (ref.find("ref: ") == 0) {
                     string refPath = ref.substr(5);
                    fs::path commitPath = ".mygit/" + refPath;
                    if (fs::exists(commitPath)) {
                         ifstream commitFile(commitPath);
                         getline(commitFile, parentSha);
                    }
                }
            }

            // Step 3: Create the commit content
             ostringstream commitContent;
            commitContent << "tree " << treeSha << "\n";
            if (!parentSha.empty()) {
                commitContent << "parent " << parentSha << "\n";
            }

            // Get the current timestamp as a formatted string
            auto now =  chrono::system_clock::now();
             time_t now_c =  chrono::system_clock::to_time_t(now);
             tm now_tm = * localtime(&now_c);

             ostringstream timestampStream;
            timestampStream <<  put_time(&now_tm, "%Y-%m-%d %H:%M:%S %z");
             string formattedTimestamp = timestampStream.str();

            commitContent << "author MyGitUser <saicharan.thammi@students.iiit.ac.in> " << formattedTimestamp << "\n";
            commitContent << "committer MyGitUser <saicharan.thammi@students.iiit.ac.incd srccdcd> " << formattedTimestamp << "\n";
            commitContent << "\n" << message << "\n";

            // Step 4: Compress the commit content using zlib to generate the commit object
             string commitContentStr = commitContent.str();
            uLongf compressedSize = compressBound(commitContentStr.size());
             string compressedContent(compressedSize, '\0');

            if (compress(reinterpret_cast<Bytef*>(&compressedContent[0]), &compressedSize,
                        reinterpret_cast<const Bytef*>(commitContentStr.data()), commitContentStr.size()) != Z_OK) {
                throw  runtime_error("Failed to compress commit content");
            }
            compressedContent.resize(compressedSize);

            // Step 5: Hash the commit content to generate the commit SHA
             string commitSha = calculateSHA1(commitContentStr);

            // Step 6: Write the compressed commit object to the objects directory
            fs::path commitPath = ".mygit/objects/" + commitSha;
             ofstream commitFile(commitPath,  ios::binary);
            if (!commitFile) {
                throw  ios_base::failure("Unable to create commit object file");
            }
            commitFile << compressedContent;

            // Step 7: Update the HEAD to point to the new commit
            fs::path refPath = ".mygit/refs/heads/main";
            fs::create_directories(refPath.parent_path());

            // Write the commit SHA to the branch reference file
             ofstream refFile(refPath);
            if (!refFile) {
                throw  ios_base::failure("Unable to create or update ref file");
            }
            refFile << commitSha;

            // Update HEAD to point to the branch reference
             ofstream headFile(headPath);
            if (!headFile) {
                throw  ios_base::failure("Unable to update HEAD file");
            }
            headFile << "ref: refs/heads/main";

            // Output the commit SHA
             cout << "[MyGit] Commit successful: " << commitSha << "\n";
        } catch (const  exception& e) {
             cerr << "Error: " << e.what() << "\n";
        }
    }

     string generateTreeObject() {
        try {
             ostringstream treeContent;

            for (const auto& entry : fs::recursive_directory_iterator(".")) {
                if (entry.path().string().find(".mygit") !=  string::npos) {
                    continue; // Skip .mygit directory
                }
                if (entry.path().string().find(".mygit") !=  string::npos || entry.path().string().find(".vscode") !=  string::npos) {
                    continue; // Skip .mygit and .vscode directories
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
                    treeContent << "100644 blob " << fileSha << " " << relativePath << "\n";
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
            return treeSha;

        } catch (const  exception& e) {
             cerr << "Error: " << e.what() << "\n";
            return "";
        }
    }

    } // namespace gitCommit

    /*
    // src/commit.cpp

    #include <iostream>
    #include <fstream>
    #include <filesystem>
    #include <sstream>
    #include <chrono>
    #include "commit.hpp"
    #include "write_tree.hpp"
    #include "utils.hpp"
    #include <zlib.h>

    namespace fs =  filesystem;

    namespace gitCommit {

    // Forward declaration of generateTreeObject function
     string generateTreeObject();

    void commitChanges(const  string& message) {
        try {
            // Step 1: Write the current tree structure and get the tree SHA
             string treeSha = generateTreeObject();

            // Step 2: Get parent commit SHA if exists
             string parentSha;
            fs::path headPath = ".mygit/HEAD";
            if (fs::exists(headPath)) {
                 ifstream headFile(headPath);
                 string ref;
                 getline(headFile, ref);
                if (ref.find("ref: ") == 0) {
                     string refPath = ref.substr(5);
                    fs::path commitPath = ".mygit/" + refPath;
                    if (fs::exists(commitPath)) {
                         ifstream commitFile(commitPath);
                         getline(commitFile, parentSha);
                    }
                }
            }

            // Step 3: Create the commit content
             ostringstream commitContent;
            commitContent << "tree " << treeSha << "\n";
            if (!parentSha.empty()) {
                commitContent << "parent " << parentSha << "\n";
            }

            // Get the current timestamp
            auto now =  chrono::system_clock::now();
            auto now_c =  chrono::system_clock::to_time_t(now);
            commitContent << "author MyGitUser <mygituser@example.com> " << now_c << " +0000\n";
            commitContent << "committer MyGitUser <mygituser@example.com> " << now_c << " +0000\n";
            commitContent << "\n" << message << "\n";

            // Step 4: Compress the commit content using zlib to generate the commit object
             string commitContentStr = commitContent.str();
            uLongf compressedSize = compressBound(commitContentStr.size());
             string compressedContent(compressedSize, '\0');

            if (compress(reinterpret_cast<Bytef*>(&compressedContent[0]), &compressedSize,
                        reinterpret_cast<const Bytef*>(commitContentStr.data()), commitContentStr.size()) != Z_OK) {
                throw  runtime_error("Failed to compress commit content");
            }
            compressedContent.resize(compressedSize);

            // Step 5: Hash the commit content to generate the commit SHA
             string commitSha = calculateSHA1(commitContentStr);

            // Step 6: Write the compressed commit object to the objects directory
            fs::path commitPath = ".mygit/objects/" + commitSha;
             ofstream commitFile(commitPath,  ios::binary);
            if (!commitFile) {
                throw  ios_base::failure("Unable to create commit object file");
            }
            commitFile << compressedContent;

            // Step 7: Update the HEAD to point to the new commit
            fs::path refPath = ".mygit/refs/heads/main";
            fs::create_directories(refPath.parent_path());

            // Write the commit SHA to the branch reference file
             ofstream refFile(refPath);
            if (!refFile) {
                throw  ios_base::failure("Unable to create or update ref file");
            }
            refFile << commitSha;

            // Update HEAD to point to the branch reference
             ofstream headFile(headPath);
            if (!headFile) {
                throw  ios_base::failure("Unable to update HEAD file");
            }
            headFile << "ref: refs/heads/main";

            // Output the commit SHA
             cout << "[MyGit] Commit successful: " << commitSha << "\n";
        } catch (const  exception& e) {
             cerr << "Error: " << e.what() << "\n";
        }
    }

     string generateTreeObject() {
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
                    treeContent << "100644 blob " << fileSha << " " << relativePath << "\n";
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
            return treeSha;

        } catch (const  exception& e) {
             cerr << "Error: " << e.what() << "\n";
            return "";
        }
    }

    } // namespace gitCommit
    */