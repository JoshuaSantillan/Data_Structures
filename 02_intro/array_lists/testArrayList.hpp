#ifndef TESTARRAYLIST_H
#define TESTARRAYLIST_H

#include <iostream>
#include <string>
#include <optional>
#include <sstream>
#include <map>
#include <vector>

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
            return kList.count(aName) ? (this->*kList[aName])(std::cout) : false;
        }
        
        // ArrayList Test Below //
        bool doSizeTest(std::ostream& anOutput){
            ArrayList<int> theTestList(0);
                for(int i = 0; i < 5; ++i){
                    theTestList.push(i);
                }
            return theTestList.size() == 5;
        }

        bool doInsertAtZeroTest(std::ostream& anOutput){
            ArrayList<int> theTestList;
                for(int i = 0; i < 5; ++i){
                    theTestList.push(i);
                }

            return theTestList.insert(1,0) == true;
        }
        
        bool doPopBackNoneTest(std::ostream& anOutput){
            ArrayList<int> theTestList;
            theTestList.pop_back();
            theTestList.pop_back();

            return theTestList.empty();
        }

        bool doRemovePosZeroTest(std::ostream& anOutput){
            ArrayList<int> theTestList;
                for(int i = 0; i < 5; ++i){
                    theTestList.push(i);
                }

            theTestList.remove(0);
            return theTestList[0] == 1; // removed 0
        }

       bool doRemoveLastEleTest(std::ostream& anOutput){
            ArrayList<int> theTestList;
                for(int i = 0; i < 5; ++i){
                    theTestList.push(i);
                }

            theTestList.remove(theTestList.size()-1);
            return theTestList[theTestList.size()-1] == 3; // removed 4
        }

       bool doArrayCharTest(std::ostream& anOutput){
            ArrayList<char> theTestList;
                for(int i = 65; i < 70; ++i){
                    theTestList.push(static_cast<char>(i));
                }

            return theTestList[0] = 'A' && theTestList[4] == 'E';
        }

       bool doArrayStringTest(std::ostream& anOutput){
            ArrayList<char> theTestList;
                for(int i = 65; i < 70; ++i){
                    theTestList.push(static_cast<char>(i));
                }

            return theTestList[0] = 'A' && theTestList[4] == 'E';
        }

        bool doMatchVectorTest(std::ostream& anOutput){
            ArrayList<string> theTestList;
            vector<string> theVec;
            int theResult = 1;
            for(int i = 0; i < 4; ++i){
                theTestList.push(to_string(i));
                theVec.push_back(to_string(i));
            }
            theTestList.size() == theVec.size() ? theResult *=1 : theResult--;

            theTestList.pop_back();
            theVec.pop_back();
            theTestList.size() == theVec.size() ? theResult *=1 : theResult--;
            theTestList[0] == theVec[0] ? theResult *=1 : theResult--;

            while(!theTestList.empty() && !theVec.empty()){
                theTestList.pop_back();
                theVec.pop_back();
            }

            theTestList.size() == theVec.size() ? theResult *=1 : theResult--;
            return theResult == 1;
        }
        // Func Map
        using Callable = bool(TestArrayList::*)(std::ostream&);
        std::map<std::string, Callable> kList{
            {"doSizeTest", &TestArrayList::doSizeTest},
            {"doInsertTest", &TestArrayList::doInsertAtZeroTest},
            {"doPopBackNoneTest", &TestArrayList::doPopBackNoneTest},
            {"doRemovePosZeroTest", &TestArrayList::doRemovePosZeroTest},
            {"doRemoveLastEleTest", &TestArrayList::doRemoveLastEleTest},
            {"doArrayCharTest", &TestArrayList::doArrayCharTest},
            {"doMatchVectorTest", &TestArrayList::doMatchVectorTest},

        };
};
#endif /* TESTARRAYLIST_H */
