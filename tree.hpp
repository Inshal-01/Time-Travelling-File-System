#include <iostream>
#include <vector>
#include <ctime>
using namespace std;

class TreeNode
{
    public:
        int version_id;
        string content;
        string message; // Empty if not a snapshot
        time_t created_timestamp;
        time_t snapshot_timestamp; // Null if not a snapshot
        TreeNode* parent;
        vector<TreeNode*> children; 


    TreeNode(int version_id,string message)
    {
        this->version_id = version_id;
        this->content = "";
        this->message = message;
        this->created_timestamp = time(NULL);
        this->snapshot_timestamp = 0;
        this->parent = NULL;
        this->children = {};

    }


    string read()
    {
        
    }
};