#include "file.hpp"

void create(string name)
{
    File* f = new File("Initial_file");
    
}

string read(File* file)
{
    TreeNode* version = file->active_version;
    return version->content;
}

void insert(File* file , string content)
{
    TreeNode* version = file->active_version;
    if(version->snapshot_timestamp==0)
    {
        version->content = content;
    }
    else
    {
        TreeNode* child = new TreeNode("snapshot_message");
        child->parent = version;
        version->children.push_back(child);
        child->content = content;
    }
}