#include <vector>
#include "file.hpp"
using namespace std;


class Heap
{
    vector<File*> v;
    string compareBy;

    bool compare(File* a,File* b)
    {
        if(compareBy=="created_timestamp")
        {
            return a->active_version->created_timestamp < b->active_version->created_timestamp;
        }
        else if(compareBy== "total_versions")
        {
            return a->total_versions < b->total_versions;
        }
        return false;
    }

    public:
    Heap(string mode = "total_versions") : compareBy(mode){}

    void insert(File* n)
    {
        v.push_back(n);
        int size = v.size();

        if(size==1) return ;

        int i = size-1;
        while(i>=0 and compare(v[(i-1)/2],v[i]))
        {
            swap(v[(i-1)/2],v[i]);
            i = (i-1)/2;
        }
        return ;
    }


    void delete_root()
    {
        if(v.empty()) return;

        swap(v[0], v.back());
        v.pop_back();

        int i = 0;
        int n = v.size();

        while(true)
        {
            int left = 2*i + 1;
            int right = 2*i + 2;
            int largest = i;

            if(left < n && compare(v[largest],v[left]))
                largest = left;

            if(right < n && compare(v[largest],v[right]))
                largest = right;

            if(largest != i)
            {
                swap(v[i], v[largest]);
                i = largest;
            }
            else
            {
                break;
            }
        }
        }


    File* get_root()
    {
        if(v.size()==0) return NULL;
        return v[0];
    }

    bool is_empty()
    {
        if(v.size()==0) return true;
        return false;
    }


};
