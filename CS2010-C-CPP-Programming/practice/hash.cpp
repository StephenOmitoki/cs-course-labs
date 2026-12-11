#define _XOPEN_SOURCE
#include <unistd.h>     // crypt
#include <stdio.h>
#include <string.h>
#include <string>
#include <iostream>

using std::string;

// Minimal demo: in production, generate a strong random salt.
int main(void) {

    string s = string("<") + string("franco") + string("><") + string("francoc") + string(">");

    // SHA-512 identifier is "$6$". Salt chars should be [A-Za-z0-9./], 8–16+ chars is common.
    const char *salt = "$6$myS4ltStr1ng$";  // demo only — replace with random!

    char *hash = crypt(s.c_str(), salt);
    if (!hash) { perror("crypt"); return 1; }
	
    string h = hash;
    std::cout << "Hash: " << h << '\n';

    // Verify
    string candidate = string("<") + string("franco") + string("><") + string("francoc") + string(">");

    char *verify = crypt(candidate.c_str(), salt);
    if (!verify) { perror("crypt"); return 1; }

    string v = verify;
    std::cout << "Hash: " << v << '\n';

    std::cout << ((v == h)?  "yes" : "no");
    return 0;
}
