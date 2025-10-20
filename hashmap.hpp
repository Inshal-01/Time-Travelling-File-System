#include <list>
#include <vector>
#include <functional>
using namespace std;


//This hashmap implementation works for both integer and string keys.
//Values of keys is user-defined (it can be anything specified by the user)


//  Generic HashFunction template
template <typename K>
struct HashFunction;


//  Specialization for string
template <>
struct HashFunction<string> {
    static int get(const string& key, int tableSize) {
        unsigned long hash = 0, p = 31, power = 1;  //Unsigned for large range of positive integers, p: a prime number
        for (char c : key) {
            hash = (hash + (c - 'a' + 1) * power) % tableSize;    // hash = (c0.p^0 + c1.p^1 + c2.p^2 + .... ) [Rolling Polynomial Function for hashing]
            power = (power * p) % tableSize;
        }
        return hash % tableSize;
    }
};

//  Specialization for int
template <>
struct HashFunction<int> {
    static int get(int key, int tableSize) 
    {
        return key%tableSize;  // Simple hash function for int
    }
};




template <typename k,typename v>
class HashMap
{
    vector<list<pair<k,v>>> table;  //to store key-value pair of hashmap
    int numElements;   //Total no. of elements in hashmap
    float loadFactor;  //Load factor


    //'const' in the funnction parameter ensures that the parameter is not modified inside the function
    //'&' ensures that instead of copying the data, original data is passed in the function
    //'const' outside the function parameter ensures that the class objects data members are not modified inside the function. It ensures read-only access to class data members
    int hashfunction(const k& key) const     

    {
        return HashFunction<k>::get(key,table.size());
    }


    //Rehash
    void rehash()
    {
        size_t oldSize = table.size();   //size_t ensures wider range for integers on positive side since it does not contain negative integers
        size_t newSize = oldSize*2;
        vector<list<pair<k,v>>> newTable(newSize);

        //Copying data
        for(size_t i = 0;i<oldSize;i++)
        {
            for (auto &it:table[i])
            {
                int newIndex = HashFunction<k>::get(it.first, newSize);
                newTable[newIndex].push_back(it);
            }
        }
        table.swap(newTable);  //Exchanges content of two vectors without copying (basically switching the names of the vectors)

    }



    public:
    HashMap(int initialSize = 10,double threshold = 0.75)  //Default size = 10 and threshold = 0.75 unless mentioned by the user
    {
        table.resize(initialSize);  //Size of table = initialSize
        numElements = 0;
        loadFactor = threshold;
    }

    void put(const k& key, const v&value)
    {
        int index = hashfunction(key);
        for(auto &it:table[index])
        {
            if(it.first == key)  //if key already exist, then just change its value
            {
                it.second = value;
                return;
            }
        }

        table[index].push_back({key,value});
        numElements++;

        double lf = (1.0*numElements) / table.size();
        if(lf > loadFactor){
            rehash();
        }
        
    }


    //for accessing the value of the given key
    v get(const k&key, const v&defaultValue = v()) const
    {
        int index = hashfunction(key);
        for(auto &it:table[index])
        {
            if(it.first==key)
            {
                return it.second;
            }
        }
        return defaultValue;   //If key is not found return the default value specified by the user
    } 


    int size() const
    {
        return numElements;
    }
    


    //Lambda function for traversing each element of the hashmap
    void traverse(function<void(const k&,const v&)>func) const
    {
        for(const auto& b: table)
        {
            for(const auto& it: b)
            {
                func(it.first,it.second);
            }
        }
    }
    
};