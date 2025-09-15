//
//  dns.cpp
//  dns
//
//  Created by Corey Ferguson on 9/14/25.
//

#include "dns.h"

// Typedef

namespace dns {
    // Constructors

    error::error(const std::string what) {
        this->_what = what;
    }

    // Member Functions

    const char* error::what() const throw() {
        return this->_what.c_str();
    }

    // Non-Member Functions

    std::string resolve(const class url url) {
        struct addrinfo hints;

        memset(&hints, 0, sizeof hints);
        
        hints.ai_family = AF_UNSPEC; // IPv4 or IPv6
        hints.ai_socktype = SOCK_STREAM; // TCP

        int              s;
        struct addrinfo* result = NULL;

        if ((s = getaddrinfo(url.host().c_str(), NULL, &hints, &result)))
            throw dns::error(gai_strerror(s));

        void* addr = NULL;

        // IPv4
        if (result->ai_family == AF_INET)
            addr = &(((struct sockaddr_in *)result->ai_addr)->sin_addr);
            // IPv6
        else
            addr = &(((struct sockaddr_in6 *)result->ai_addr)->sin6_addr);

        char ipstr[INET6_ADDRSTRLEN];

        // Convert IP to string
        inet_ntop(result->ai_family, addr, ipstr, sizeof ipstr);

        freeaddrinfo(result);

        return std::string(ipstr);
    }
}