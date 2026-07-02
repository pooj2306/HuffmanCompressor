#include <iostream>
#include <fstream>
#include <queue>
#include <unordered_map>
#include <map>
#include <string>
#include <vector>
using namespace std;

#include "fileHandler.cpp"


struct Node {
    char ch;       
    int fre;       
    Node* left;
    Node* right;

    Node(char c, int f)
    {
        ch=c;
        fre=f;
        left=nullptr;
        right=nullptr;
    }

    Node(int f, Node* l, Node* r)
    {
        ch='\0';
        fre=f;
        left=l;
        right=r;
    }
};

struct Compare {
    bool operator()(Node* a, Node* b) const {
        return a->fre > b->fre;
    }
};



bool isLeaf(Node* node);
Node* buildHuffmanTree(map<char, int>& frequencies);
void generateCodes(Node* root, string code, unordered_map<char, string>& huffmanCodes);
void deleteTree(Node* root);
bool compress(const string& inputFile, const string& outputFile);
bool decompress(const string& inputFile, const string& outputFile);
float getCompressionRatio(const string& originalFile, const string& compressedFile);


bool isLeaf(Node* node) 
{
    return node->left == nullptr && node->right == nullptr;
}

Node* buildHuffmanTree(map<char, int>& frequencies) 
{
    priority_queue<Node*, vector<Node*>, Compare> minHeap;

    for (auto& pair : frequencies) {
        minHeap.push(new Node(pair.first, pair.second));
    }

    while (minHeap.size() > 1) {
        Node* left = minHeap.top();
        minHeap.pop();
        Node* right = minHeap.top();
        minHeap.pop();

        Node* parent = new Node(left->fre + right->fre, left, right);
        minHeap.push(parent);
    }

    return minHeap.top();
}

void generateCodes(Node* root, string code, unordered_map<char, string>& huffmanCodes) 
{
    if (!root) 
      return;

    if (isLeaf(root)) 
    {
        huffmanCodes[root->ch] = code.empty() ? "0" : code;
        return;
    }

    generateCodes(root->left, code + "0", huffmanCodes);
    generateCodes(root->right, code + "1", huffmanCodes);
}

void deleteTree(Node* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}


bool compress(const string& inputFile, const string& outputFile) {
    ifstream inFile(inputFile, ios::binary);
    if (!inFile.is_open()) {
        cout << "Error: cannot open input file!" << endl;
        return false;
    }

    string text = "";
    char c;
    while (inFile.get(c)) {
        text += c;
    }
    inFile.close();

    if (text.empty()) {
        cout << "Error: input file is empty!" << endl;
        return false;
    }

    map<char, int> frequencies;
    for (char ch : text) {
        frequencies[ch]++;
    }

    Node* root = buildHuffmanTree(frequencies);

    unordered_map<char, string> huffmanCodes;
    generateCodes(root, "", huffmanCodes);

    string encodedBits = "";
    for (char ch : text) {
        encodedBits += huffmanCodes[ch];
    }

    ofstream outFile(outputFile, ios::binary);
    if (!outFile.is_open()) {
        cout << "Error: cannot create output file!" << endl;
        deleteTree(root);
        return false;
    }

    int tableSize = frequencies.size();
    outFile.write((char*)&tableSize, sizeof(tableSize));

    for (auto& pair : frequencies) {
        outFile.write((char*)&pair.first, sizeof(char));
        outFile.write((char*)&pair.second, sizeof(int));
    }

    int padding = (8 - encodedBits.length() % 8) % 8;
    encodedBits.append(padding, '0');
    outFile.write((char*)&padding, sizeof(padding));

    for (size_t i = 0; i < encodedBits.length(); i += 8) {
        unsigned char byte = 0;
        for (int j = 0; j < 8; j++) {
            if (encodedBits[i + j] == '1') {
                byte |= (1 << (7 - j));
            }
        }
        outFile.write((char*)&byte, sizeof(byte));
    }

    outFile.close();
    deleteTree(root);
    return true;
}


bool decompress(const string& inputFile, const string& outputFile) {
    ifstream inFile(inputFile, ios::binary);
    if (!inFile.is_open()) {
        cout << "Error: cannot open compressed file!" << endl;
        return false;
    }

    int tableSize;
    inFile.read((char*)&tableSize, sizeof(tableSize));

    map<char, int> frequencies;
    for (int i = 0; i < tableSize; i++) {
        char character;
        int frequency;
        inFile.read((char*)&character, sizeof(char));
        inFile.read((char*)&frequency, sizeof(int));
        frequencies[character] = frequency;
    }

    Node* root = buildHuffmanTree(frequencies);

    int padding;
    inFile.read((char*)&padding, sizeof(padding));

    string bits = "";
    unsigned char byte;
    while (inFile.read((char*)&byte, sizeof(byte))) {
        for (int i = 7; i >= 0; i--) {
            bits += ((byte & (1 << i)) ? '1' : '0');
        }
    }
    inFile.close();

    bits = bits.substr(0, bits.length() - padding);

    string decodedText = "";
    Node* current = root;

    for (char bit : bits) {
        current = (bit == '0') ? current->left : current->right;

        if (isLeaf(current)) {
            decodedText += current->ch;
            current = root;
        }
    }

    ofstream outFile(outputFile, ios::binary);
    if (!outFile.is_open()) {
        cout << "Error: cannot create output file!" << endl;
        deleteTree(root);
        return false;
    }
    outFile << decodedText;
    outFile.close();

    deleteTree(root);
    return true;
}

float getCompressionRatio(const string& originalFile, const string& compressedFile) {
    ifstream orig(originalFile, ios::binary | ios::ate); 
    ifstream comp(compressedFile, ios::binary | ios::ate);

    if (!orig.is_open() || !comp.is_open()) {
        cout << "Error: cannot open files to compare sizes!" << endl;
        return -1.0f;
    }

    long originalSize = orig.tellg();   
    long compressedSize = comp.tellg();

    orig.close();
    comp.close();

    if (originalSize == 0) return 0.0f;

    return (1.0f - (float)compressedSize / originalSize) * 100.0f;
}


int main(int argc, char* argv[]) {
    if (argc != 4) {
        cout << "Usage: " << argv[0] << " <compress|decompress> <input_file> <output_file>" << endl;
        cout << "Example: " << argv[0] << " compress test.txt test.huff" << endl;
        cout << "Example: " << argv[0] << " decompress test.huff restored.txt" << endl;
        return 1;
    }

    string command    = argv[1];
    string inputFile  = argv[2];
    string outputFile = argv[3];

    if (command == "compress") {

        if (!validateInputFile(inputFile))  return 1;
        if (!validateOutputFile(outputFile)) return 1;

        cout << "Input file:" << endl;
        printFileInfo(inputFile);

        if (compress(inputFile, outputFile)) {
            float ratio = getCompressionRatio(inputFile, outputFile);
            cout << "Output file:" << endl;
            printFileInfo(outputFile);
            cout << "Compression successful!" << endl;
            cout << "Compression ratio: " << ratio << "%" << endl;
        } else {
            cout << "Compression failed." << endl;
            return 1;
        }
    }
    else if (command == "decompress") {

        if (!validateInputFile(inputFile))   return 1;
        if (!validateOutputFile(outputFile)) return 1;

        cout << "Input file:" << endl;
        printFileInfo(inputFile);

        if (decompress(inputFile, outputFile)) {
            cout << "Output file:" << endl;
            printFileInfo(outputFile);
            cout << "Decompression successful!" << endl;
        } else {
            cout << "Decompression failed." << endl;
            return 1;
        }
    }
    else {
        cout << "Unknown command: " << command << endl;
        cout << "Use compress or decompress." << endl;
        return 1;
    }

    return 0;
}