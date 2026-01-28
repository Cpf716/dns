//
//  main.cpp
//  dns
//
//  Created by Corey Ferguson on 9/15/25.
//

#include "dns.h"

int main(int argc, const char * argv[]) {
    class url url("https://dog.ceo/api/breeds/list/all");
    
    std::cout << "host: " << dns::lookup(url)[0].ip() << std::endl;
}
