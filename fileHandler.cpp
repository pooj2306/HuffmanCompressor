#include <iostream>
#include <fstream>
#include <string>
using namespace std;

bool fileExists(const string& filename) {
    ifstream file(filename);
    return file.is_open();   
}
 
long getFileSize(const string& filename) {
    ifstream file(filename, ios::binary | ios::ate);  
 
    if (!file.is_open()) {
        return -1;  
    }
 
    long size = file.tellg();  
    file.close();
    return size;
}
 
bool isFileEmpty(const string& filename) {
    return getFileSize(filename) == 0;
}

string getFileExtension(const string& filename) {
    size_t dotPosition = filename.find_last_of('.');  
 
    if (dotPosition == string::npos) {
        return ""; 
    }
 
    return filename.substr(dotPosition); 
}
 
string getFileName(const string& filepath) {
    size_t lastSlash = filepath.find_last_of("/\\");
 
    if (lastSlash == string::npos) {
        return filepath;   
    }
 
    return filepath.substr(lastSlash + 1);  
}

bool validateInputFile(const string& filename) {
    if (!fileExists(filename)) {
        cout << "Error: file does not exist -> " << filename << endl;
        return false;
    }
 
    if (isFileEmpty(filename)) {
        cout << "Error: file is empty -> " << filename << endl;
        return false;
    }
 
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        cout << "Error: file cannot be opened (permission denied?) -> " << filename << endl;
        return false;
    }
    file.close();
 
    return true;  
}

bool validateOutputFile(const string& filename) {
    
    if (fileExists(filename)) {
        cout << "Warning: output file already exists and will be overwritten -> " << filename << endl;
    }
 
   
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        cout << "Error: cannot write to output location -> " << filename << endl;
        return false;
    }
    file.close();
 
    return true;  
}
void printFileInfo(const string& filename) {
    if (!fileExists(filename)) {
        cout << "File not found: " << filename << endl;
        return;
    }
 
    long size = getFileSize(filename);
    string name = getFileName(filename);
    string ext  = getFileExtension(filename);
 
    cout << "------------------------------" << endl;
    cout << "File name  : " << name << endl;
    cout << "Extension  : " << (ext.empty() ? "none" : ext) << endl;
    cout << "Size       : " << size << " bytes";
 
    if (size >= 1024 * 1024) {
        cout << " (" << (size / (1024.0 * 1024)) << " MB)";
    } else if (size >= 1024) {
        cout << " (" << (size / 1024.0) << " KB)";
    }
 
    cout << endl;
    cout << "------------------------------" << endl;
}