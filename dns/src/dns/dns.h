//
//  dns.h
//  dns
//
//  Created by Corey Ferguson on 9/14/25.
//

#ifndef dns_h
#define dns_h

#include "url.h"
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/types.h>

namespace dns {
    // Typedef

    class error: public std::exception {
        // Member Fields

        std::string _what;

        // Constructors

        error(const std::string what);
    public:
        // Member Fields

        const char* what() const throw();

        // Non-Member Functions

        friend std::string resolve(const class url url);
    };

    // Non-Member Functions

    std::string resolve(const class url url);
}

#endif /* dns_h */
