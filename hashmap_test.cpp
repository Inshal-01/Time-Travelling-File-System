#include <iostream>
#include "hashmap.hpp"
using namespace std;


int main()
{
    HashMap<string,int> mp;
    mp.put("inshal",1);
    
    cout<<mp.get("inshal")<<endl;
    mp.put("inshal",2);
    cout<<mp.get("inshal")<<endl;
    mp.put("mashta",5);
    cout<<mp.get("mashta",-1)<<endl;
    return 0;
}  