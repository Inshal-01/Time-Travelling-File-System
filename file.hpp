#include "tree.hpp"
#include "hashmap.hpp"
using namespace std;


class File
{
    public:
    string filename;
    TreeNode* root;
    TreeNode* active_version;
    int total_versions;
    HashMap<int, TreeNode*> version_map;



    File(string filename)
    {
        root = new TreeNode();
        active_version = root;
        total_versions = 1;
        version_map.put(root->version_id,root);
        root->snapshot_timestamp = time(NULL);
        root->message = "Initial snapshot";
        this->filename = filename;


    }

    string read(string filename)
    {
        
        return active_version->content;
    }

    void insert(string content)
    {
        TreeNode* version = active_version;
        if(version->snapshot_timestamp==-1)
        {
            version->content = version->content + content + ' ';
        }
        else
        {
            TreeNode* new_node = new TreeNode();
            new_node->parent = version;
            version->children.push_back(new_node);
            new_node->version_id = total_versions;
            new_node->created_timestamp = time(NULL);

            new_node->content = version->content+content + ' ';
            active_version = new_node;
            total_versions++;
            version_map.put(new_node->version_id,new_node);

        }
        return;
    
    }


    void update(string content)
    {
        TreeNode* version = active_version;
        if(version->snapshot_timestamp==-1)
        {
            version->content = content + ' ';
        }
        else
        {
            TreeNode* new_node = new TreeNode();
            new_node->parent = version;
            version->children.push_back(new_node);
            new_node->created_timestamp = time(NULL);

            new_node->version_id = total_versions;
            new_node->content = content + ' ';
            active_version = new_node; 
            total_versions++;
            version_map.put(new_node->version_id,new_node);
        }
        return;
    }


    void snapshot(string message)
    {
        TreeNode* version = active_version;
        version->snapshot_timestamp = time(NULL);
        version->message = message;
        return ;
    }

    void rollback(int version_id=-1)
    {
        TreeNode* version = active_version;
        if(version_id==-1)
        {
            version = version->parent;
            active_version = version;
            return;
        }
        else
        {
            active_version = version_map.get(version_id);
        }

        return;
    }

    void history()
    {
        TreeNode* version = active_version;
        if(version->snapshot_timestamp==-1) version = version->parent;
        while(version!=NULL)
        {
            if( version->snapshot_timestamp!=-1){
            cout<<"Version_ID: "<<version->version_id<<endl;
            cout<<"Snapshot_Time: "<<ctime(&(version->snapshot_timestamp));
            cout<<"Snapshot_Message: "<<version->message<<endl;
            version = version->parent; 
            cout<<endl;
            }
        }
        return;
    }
    
};