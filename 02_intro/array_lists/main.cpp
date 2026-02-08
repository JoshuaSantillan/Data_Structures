#include "testable.hpp"
#include "testArrayList.hpp"

#include <string>
#include <iostream>
#include <sstream>
#include <cstdlib>

using namespace std;



int main(int argc, const char* argv[]){
    // Run Test Suite
    TestArrayList theTests;
    theTests.runTests();

    return 0;
}
