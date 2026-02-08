#ifndef ARRAYLIST_H
#define ARRAYLIST_H

#include<cstddef>
#include<iostream>
#include<string>
using namespace std;

template<typename T>
class ArrayList{
    private:
        T* data;
        size_t capacity, maxCapacity;
        double threshold = .75;

        void expandCapacity(){
          maxCapacity *=2;
          T* newData = new T[maxCapacity];
          for(size_t i = 0; i < capacity; ++i){
            newData[i] = data[i];
          }

          delete[] data;
          data = newData;
        }

    public:
        ArrayList() : maxCapacity(4), capacity (0){ 
            data = new T[maxCapacity];
        }

        ArrayList(size_t length) : maxCapacity(4), capacity(length){
            data = new T[maxCapacity];
        }

        ~ArrayList(){
            delete[] data;
        }

        // add copy constructor
        
        bool insert(const T& element,const int index){
            if(index > capacity)
                return false; 
           
            if(static_cast<double>(capacity)/static_cast<double>(maxCapacity) >= threshold){
                expandCapacity();
            }
            
            if(index == capacity)
                data[index] = element;
            else{
                for(int i = capacity; i >= index; i--){
                    data[i+1] = data[i]; // shift making room for insert at index
                }
                data[index] = element;
            }
            capacity++;
            return true;
        }

        void push(const T& element){
            if(static_cast<double>(capacity)/static_cast<double>(maxCapacity) >= threshold){
                expandCapacity();
            }
            data[capacity++] = element;  
                
        }

        bool remove(const int index) {
            if(index < 0 or index >= capacity)
                return false; // out of bounds
        
            for(std::size_t i = index; i + 1 < capacity; ++i){
                data[i] = data[i+1]; // shift all elements
            }
            capacity--; 
            return true;
        }
        void pop_back(){
            if(capacity == 0) return;
            capacity--;
        }
        bool find(const T& data){
            for(const auto& ele : *this){
                if(ele == data) return true;
            }
            return false;
        }
        
        size_t size() const{
            return capacity;
        }

        bool empty() const{
            return size() == 0;
        }
        
    // overload operators
        T& operator[](size_t index){
            return data[index];
        }

         const T& operator[](size_t index) const{
            return data[index];
        }

    // TODO
    // Add front(), top(), prefixSum(), clear etc
    
    void print() const{
        for(const auto &ele : *this){
            cout << ele << " ";
        }
        cout << endl;
    }

    // iterators
    T* begin() { return data;}
    T* end() { return data + capacity; }
    const T* begin() const { return data;}
    const T* end() const { return data + capacity; }
};

#endif