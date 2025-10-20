#include "file_system.hpp"
#include <ctime>
#include <sstream>

int main()
{
    File_system fs;
    
    string s, cmd, filename, content;  

    while (getline(cin, s)) 
    {   
        // read full line
        cmd = filename = content = ""; // reset

        // Use stringstream for easier parsing
        stringstream ss(s);
        ss >> cmd >> filename;
        getline(ss, content); // get remaining part as content
        if (!content.empty() && content[0] == ' ') content.erase(0, 1); // trim space

        if(cmd == "EXIT") break;
        
        if(cmd=="CREATE")
        {
            fs.addfile(filename);
        }

        else if(cmd=="READ")
        {
            File* file = fs.files.get(filename);
            cout<<file->active_version->content<<'\n';
        }

        else if(cmd == "UPDATE")
        {
            File* file = fs.files.get(filename);
            file->update(content);
            
        }

        else if(cmd == "INSERT")
        {
            File* file = fs.files.get(filename);
            file->insert(content);
        }

        else if(cmd == "SNAPSHOT")
        {
            File* file = fs.files.get(filename);
            file->snapshot(content);
        }

        else if(cmd == "ROLLBACK")
        {
            File* file = fs.files.get(filename);
            if(content!="") file->rollback(stoi(content));
            else file->rollback();
        }
        else if(cmd == "HISTORY")
        {
            File* file = fs.files.get(filename);
            file->history();
        }

        else if(cmd == "RECENT_FILES")
        {
            fs.recent_files(stoi(filename));
        }

        else if (cmd== "BIGGEST_TREES")
        {
            fs.biggest_files(stoi(filename));
        }
        else 
        {
            cout<<"PLEASE ENTER A VALID COMMAND!";
        }
    }



    return 0;
}