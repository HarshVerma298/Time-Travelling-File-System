#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <stdexcept>
#include "File.hpp"
#include "Analytics.hpp"

using namespace std;

/* This is the main driver program for the version control system.
   It reads commands from standard input, processes them, and interacts with the File class
   to perform operations like creating files, reading content, inserting/updating content,
   creating snapshots, rolling back to previous versions, viewing history, and performing analytics.
   The program continues to read commands until the "EXIT" command is encountered.
   Error handling is included for invalid commands or parameters.
*/

Heap<std::pair<int, File*>> Heap_version(HeapType::VERSION);
Heap<std::pair<time_t, File*>> Heap_modification(HeapType::MODIFICATION);

struct ParsedInput {
    string command;
    string filename;
    string content;
};

// Function to parse input line into command, filename, and content. Increases code clarity.
ParsedInput parse_input(const string& input_line) {
    ParsedInput res;
    istringstream ss(input_line);
    //Efficeint parsing of input line
    if (!(ss >> res.command)) { 
        return res;
    }
    ss >> res.filename;
    // Get the rest of the line as content (could be empty)
    getline(ss, res.content);
    if (!res.content.empty() && res.content.front() == ' ')
        res.content.erase(0, 1);
    return res;
}

int main() {
    HashMap<string,File*> files; // store files by name. This is effecient way to store and access files using their names.
    string input_line;

    // Continuously read commands until EXIT
    while (true) {
        if (!getline(cin, input_line)) break; // EOF or error
        if (input_line.empty()) continue;

        ParsedInput in = parse_input(input_line);
        // Extract command, filename, and content
        string cmd = in.command;
        string name = in.filename;
        string content = in.content;

        if (cmd == "EXIT") {
            //Breaking the loop and exiting the program
            break;
        }
        if (cmd.empty()) {
            // Ignore empty command
            continue;
        }

        // Process commands. Error handling for invalid inputs included. 
        //Input method is provided in the assignment document and the Readme file as well.
        // All commands and their parameters are case-sensitive(uppercase).

        //Reason of error is also mentioned in the error messages for better user experience.
        
        if (cmd == "CREATE") {
            if (name.empty()) {
                cout << "Error: CREATE command requires a filename"<<endl;
            } 
            else if (files.get(name)!=nullptr){
                cout << "Error: File \"" << name << "\" already exists"<<endl;//File already exists
            } 
            else {
                File* f = new File(name);
                files.Insert_to_map(name,f); // Insert new file into the hash map
            }
        }
        else if (cmd == "READ") {
            //Note that root file has no content. So reading root file will give blank output.
            if(name.empty()){
                cout << "Error: READ command requires a filename"<<endl;
            } 
            else if(files.get(name)==nullptr){
                cout << "Error: File \"" << name << "\" not found"<<endl;//File not found
            } 
            else {
                File* f=files.get(name);
                cout<<f->Read()<<endl;
            }
        }
        else if(cmd == "INSERT"){
            if(name.empty()){
                cout << "Error: INSERT command requires a filename"<<endl;
            } 
            else if (content.empty()){
                //Assumed that content is mandatory for INSERT command. Cant give blank content.
                cout << "Error: INSERT command requires content to insert"<<endl;
            } 
            else if(files.get(name)==nullptr){
                cout << "Error: File \"" << name << "\" not found"<<endl;
            } 
            else{
                files.get(name)->Insert(content);
            }
        }
        else if(cmd == "UPDATE") {
            if (name.empty()){
                cout << "Error: UPDATE command requires a filename"<<endl;
            } 
            else if (content.empty()) {
                //Assumed that content is mandatory for UPDATE command. Cant give blank content.
                cout << "Error: UPDATE command requires new content"<<endl;
            } 
            else if(files.get(name)==nullptr){
                cout << "Error: File \"" << name << "\" not found"<<endl;
            } 
            else{
                files.get(name)->Update(content);
            }
        }
        else if (cmd == "SNAPSHOT") {
            if (name.empty()){
                cout << "Error: SNAPSHOT command requires a filename"<<endl;
            } 
            else if (content.empty()) {
                //Message is mandatory for SNAPSHOT command
                cout << "Error: SNAPSHOT command requires a message"<<endl;
            } 
            else if(files.get(name)==nullptr){
                cout<<"Error: File \"" << name << "\" not found"<<endl;
            } 
            else {
                files.get(name)->Snapshot(content);
            }
        }
        else if (cmd == "ROLLBACK") {
            if (name.empty()) {
                cout << "Error: ROLLBACK command requires a filename"<<endl;
            } 
            else if (files.get(name)==nullptr){
                cout << "Error: File \"" << name << "\" not found"<<endl;
            } 
            else {
                File* f = files.get(name);
                if (content.empty()) {
                    f->Rollback();  // rollback to parent version since no version ID provided
                } else {
                    try {
                        int vid = stoi(content);  // Convert content to integer version ID
                        f->Rollback(vid);
                    } catch (invalid_argument&) {
                        cout << "Error: Invalid version ID"<<endl;  // Non-integer version ID
                    } catch (out_of_range&) {
                        cout << "Error: Version ID out of range"<<endl;   // Integer out of range
                    }
                }
            }
        }

        else if (cmd == "HISTORY") {
            //Note that history only shows the snapshotted versions.
            // The semantics of the File class is such that children can only exist for snapshotted versions.
            // So every node except from root is a snapshotted version. Except for the active version which was manually checked in the funti.
            if (name.empty()) {
                cout << "Error: HISTORY command requires a filename"<<endl;
            } 
            else if (files.get(name)==nullptr){
                cout << "Error: File \"" << name << "\" not found"<<endl;
            } 
            else {
                files.get(name)->History();
            }
        }
        else if (cmd == "RECENT_FILES") {
            int num = 1;  // Default to 1 if no number specified
            if (!name.empty()) {
                try {
                    num = stoi(name);  //Retrieveing number of recent files to display. Has to be integer
                } catch (invalid_argument&){
                    cout << "Error: Invalid number for RECENT command"<<endl;
                    continue;
                }
            }
            Most_Recently_Modified(num);
        }
        else if (cmd == "BIGGEST_TREES") {
            int num = 1;  // Default to 1 if no number specified
            if (!name.empty()) {
                try {
                    num = stoi(name);  //Retrieveing number of biggest trees to display
                } catch (invalid_argument&) {
                    cout << "Error: Invalid number for BIGGEST command"<<endl;
                    continue;
                }
            }
            Biggest_Trees(num);
        }

        else {
            cout << "Error: Unknown command \"" << cmd << "\"."<<endl;// Unknown command error message
        }
    }

    // Clean up dynamically allocated File objects before exiting
    for (auto& bucket : files.hash_table) {
        for (auto& pair : bucket) {
            delete pair.second; // This calls the ~File() destructor we added
        }
    }
    return 0;
}