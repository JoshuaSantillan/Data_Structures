#ifndef TESTARRAYLIST_H
#define TESTARRAYLIST_H

#include <iostream>
#include <string>
#include <optional>
#include <sstream>
#include <variant>

#include "arraylist.h"
#include "testable.hpp"
class TestArrayList : public Testable {
    public: 
        TestArrayList() : Testable(){
            count = kList.size(); 
        }
        ~TestArrayList() {}

        OptString getTestName(size_t anIndex) const override {
            size_t thePos{0};
            for(auto thePair : kList){
                if(anIndex == thePos++){
                    return thePair.first; // function name
                }
            }
            return std::nullopt; // optional with unitinalized state
        }

        bool operator()(const std::string& aName) override {
            // dereferences "this" talking to Fake Class. 
            // kList[aName] returns address to the function; deference and call it
            return kList.count(aName) ? (this->*kList[aName])(std::cout)) : false;
        }

        // ArrayList Test Below //
        bool doSizeTest(std::ostream& anOutput){
            return false; 
        }
        bool doInsertTest(std::ostream& anOutput){
            return false; 
        }
        

        // Func Map
        using Callable = bool(TestArrayList::*)(std::ostream&);
        std::map<std::string, Callable> kList{
            {"doSizeTest", &TestArrayList::doSizeTest},
            {"doInsertTest", &TestArrayList::doInsertTest}
        }
};
#endif /* TESTARRAYLIST_H */
