#include "heap.hpp"

class File_system
{
    public:
    HashMap<string,File*> files;
    
    void addfile(string filename)
    {
        File* f = new File(filename);
        files.put(filename,f);
    }

    void recent_files(int n)
    {
        Heap hp("created_timestamp");

        files.traverse([&hp](const string&,auto &value)
        {
            hp.insert(value);
        } );

        int j = 0;
        while(j<n and !hp.is_empty())
        {
            File* f = hp.get_root();
            hp.delete_root();
            cout<<f->filename<<'\n';
            j++;
        }
        return;
    }

    void biggest_files(int n)
    {
        Heap hp("total_versions");

        files.traverse([&hp](const string&,auto &value)
        {
            hp.insert(value);
        } );

        int j = 0;
        while(j<n and !hp.is_empty())
        {
            File* f = hp.get_root();
            hp.delete_root();
            cout<<f->filename<<'\n';
            j++;
        }
        return;
    }
};