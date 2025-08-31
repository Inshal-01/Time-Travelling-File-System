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


    TreeNode(string message)
    {
        this->version_id = 0;
        this->content = "";
        this->message = message;
        this->created_timestamp = time(NULL);
        this->snapshot_timestamp = 0;
        this->parent = NULL;
        this->children = {};

    }

};