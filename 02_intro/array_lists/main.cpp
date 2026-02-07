#include "arraylist.h"
#include <string>
using namespace std;


int main(){
    ArrayList<string> names(2);
    names[0] = "Bob";
    names[1] = "Alice";
    
    names.push("A");
    names.push("B");
    names.push("C");
    names.insert("E",0);
    names.insert("josh",0);
    names.insert("sam",0);
    names.insert("endUser",names.size());
    names.print();

    cout << "Now Removing first 3 and last 3 elements\n";
    names.remove(0); 
    names.remove(0); 
    names.remove(0); 
    names.remove(names.size()-1); 
    names.pop_back();
    names.pop_back();
    names.pop_back();
    names.print();
    return 0;
}
