// src/checkout.hpp

#ifndef CHECKOUT_HPP
#define CHECKOUT_HPP

#include <string>
using namespace std;
namespace gitCheckout {
    void checkoutCommit(const  string& commitSha);
    void restoreTree(const  string& treeSha, const  string& targetPath);
}
using namespace std;
#endif // CHECKOUT_HPP
    