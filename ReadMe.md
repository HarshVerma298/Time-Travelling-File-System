# Time-Travelling File System
This project implements a simple in-memory version control system, or a "Time-Travelling File System". It allows users to create files, manage their content through different versions, create snapshots, and roll back to previous states. The system also provides analytics to identify files with the most versions and those that were most recently modified.

### Submission
Name- Harsh Verma
Entry No- 2024CS10499

## Project Structure
main.cpp is the top file.
```
.
├── Analytics.cpp
├── Analytics.hpp
├── compile.sh
├── File.cpp
├── File.hpp
├── HashMap.hpp
├── Heap.hpp
├── main.cpp
└── TreeNode.hpp
```


## How to Compile and Run

You can compile the project using the provided shell script or a C++ compiler like g++.

### Using the compile script:
The [compile.sh](compile.sh) script will compile the necessary files.
```sh
./compile.sh
```

### Manual Compilation:
```sh
g++ main.cpp File.cpp Analytics.cpp -std=c++11 -o tfs
```

### Running the Program:
Execute the compiled binary:
```sh
./tfs
```
The program will then enter an interactive command loop.

### Using MinGW compiler
Execute the following code
chmod +x compile.sh
./compile.sh
./tfs



## Features

*   **File Versioning**: Manages multiple versions of files in a tree-like structure.
*   **Content Management**: Supports inserting, updating, and reading file content.
*   **Snapshots**: Allows creating named snapshots of file versions, similar to commits in Git.
*   **History**: View the history of all snapshots from the current version back to the root.
*   **Rollback**: Revert a file to a previous version, either its parent or a specific version ID.
*   **Analytics**:
    *   `BIGGEST_TREES`: Lists files with the highest number of versions.
    *   `RECENT_FILES`: Lists the most recently modified files.


## Core Data Structures

The project is built upon several key data structures, implemented in the header files:

*   **[`TreeNode.hpp`](TreeNode.hpp)**: Defines the `TreeNode` class, which represents a single version of a file. Versions are linked together in a tree, with each node pointing to its parent.

*   **[`File.hpp`](File.hpp)**: Contains the `File` class, which encapsulates the version tree for a single file. It manages the active version, total versions, and provides the main interface for file operations. It also has attributes corresponding to the indexes of the files in the heap as well as name of the file object.

*   **[`HashMap.hpp`](HashMap.hpp)**: A custom hash map implementation used for:
    1.  Storing `File` objects, mapped by their filenames in [`main.cpp`](main.cpp).
    2.  Mapping version IDs to `TreeNode` pointers within each `File` object for quick access.
The hash function is based on polynomial rolling hash to minimize collisions. The keys are converted to strings for uniform handling, allowing both integer and string keys. Alternate method would have been to use different hash functions for different datatype. For collision resolution, separate chaining is done. Alternate method could have involved resizing and computuing the hash again.

*   **[`Heap.hpp`](Heap.hpp)**: A custom max-heap implementation used for analytics. Two global heaps are maintained:
    1.  `Heap_version`: A heap that prioritizes files by the total number of versions.
    2.  `Heap_modification`: A heap that prioritizes files by their last modification timestamp.
The above heaps are modified with respect to the assignement as paramters related to the File system are included in their functioning. 

*   **[`Analytics.hpp`](Analytics.hpp)**: Declares the functions for performing analytics, which are implemented in [`Analytics.cpp`](Analytics.cpp). 



## Commands

The following commands are supported(in uppercase only) according to the assignement. Assumptions, if any, are stated alongside :

*   `CREATE <filename>`: Creates a new file. File names are unique.
*   `READ <filename>`: Prints the content of the file's active version. Root has no content, so reading it will give nothing.
*   `INSERT <filename> <content>`: Appends content to the active version. Creates a new version if the active one is a snapshot. Assumed that content is not empty, that is, it is necessarily provided.
*   `UPDATE <filename> <content>`: Overwrites the content of the active version. Creates a new version if the active one is a snapshot.Assumed that content is not empty, that is, it is necessarily provided.
*   `SNAPSHOT <filename> <message>`: Creates a snapshot of the current version with a descriptive message. Root is snapshot by default with appropriate message. Assumed that message is not empty.
*   `ROLLBACK <filename> [versionID]`: Rolls back to a previous version. If `versionID` is provided, it rolls back to that specific version. Otherwise, it rolls back to the parent of the active version.
*   `HISTORY <filename>`: Displays the history of snapshots from the root to the active version(if it's snapshoted).
*   `RECENT_FILES [num]`: Lists the `num` most recently modified files. Defaults to 1. Assumed that number given must be positive. If number provided is larger than the file count, then error message is declared but no output(file information) is given.
*   `BIGGEST_TREES [num]`: Lists the `num` files with the most versions. Defaults to 1. Assumed that number given must be positive.If number provided is larger than the file count, then error message is declared but no output(file information) is given.
*   `EXIT`: Exits the program.


## Example Usage
Here is a sample session demonstrating some of the commands. Output is given only for read command and errors. Else the code is working correctly:
```
>> CREATE my_file
>> INSERT my_file Hello World
>> READ my_file
Hello World

>> SNAPSHOT my_file Initial content
>> UPDATE my_file Hello Universe
>> READ my_file
Hello Universe

>> HISTORY my_file
Version 0 
Thu Sep 11 17:49:35 2025
Message: Root created and snapshot by default.

Version 1 
Thu Sep 11 17:50:35 2025
Message: Intial content

>> ROLLBACK my_file 1
>> READ my_file
Hello World

>> BIGGEST_TREES 1
3 my_file

>> RECENT_FILES 1
Thu Sep 11 17:51:35 2025
my_file

>> EXIT
```


### Error Handling
If the above code is not in the given format, then errors are handled and appropriate error message is given. 

### Improvements
* Messages after every command coudl make the program more user friendly.
* All class functions are declared public here. They could be made private keeping in principles on encapsulation
* Resizing Hash Maps can be a better method to avoid collisions. 
* Heaps uses key(a variable of file class). Better method would have been to use hash maps to store indices.  