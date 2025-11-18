#ifndef COMMIT_HPP
#define COMMIT_HPP

#include <string>
using namespace std;
namespace gitCommit {
    void commitChanges(const  string& message);
     string generateTreeObject();
}

#endif // COMMIT_HPP

/*
// src/commit.hpp

#ifndef COMMIT_HPP
#define COMMIT_HPP

#include <string>

namespace gitCommit {
    void commitChanges(const  string& message);
}

#endif // COMMIT_HPP
    */