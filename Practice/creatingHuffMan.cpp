#include<iostream>
#include<vector>
#include<queue>
#include<utility>
#include<unordered_map>
using namespace std;

class Node{
public:
    int freq;
    unsigned char data;
    Node* left;
    Node* right;
    Node(int val, unsigned char ch){
        freq = val;
        data = ch;
        left = right = nullptr;
    }
    Node(Node* l, Node* r){
        freq = l->freq + r->freq;
        data = '\0';
        left = l;
        right = r;
    }
};
class Compare{
public:
    bool operator()(Node* a, Node* b){
        return a->freq > b->freq;
    }
};

Node* createTree(const vector<int>& myArr){
    priority_queue<Node*, vector<Node*>, Compare> minHeap;
    for(size_t i = 0; i<myArr.size(); i++){
        if(myArr[i] == 0) continue;
        Node* newNode = new Node(myArr[i], static_cast<unsigned char>(i));
        minHeap.push(newNode);
    }
    while(minHeap.size() > 1){
        Node* first = minHeap.top();
        minHeap.pop();
        Node* second = minHeap.top();
        minHeap.pop();
        Node* newNode = new Node(first, second);
        minHeap.push(newNode);
    }
    Node* rootNode = nullptr;
    if(!minHeap.empty()) rootNode = minHeap.top();
    return rootNode;
}

void createHuffman(Node* root, string &curr, unordered_map<unsigned char, string>& hashMap){
    if(root == nullptr) return;
    if(root->left == nullptr && root->right == nullptr){
        hashMap[root->data] = (curr.empty())? "0" : curr;
        return;
    }
    curr.push_back('0');
    createHuffman(root->left, curr, hashMap);
    curr.pop_back();

    curr.push_back('1');
    createHuffman(root->right, curr, hashMap);
    curr.pop_back();
}

string encode(const string& input, const unordered_map<unsigned char, string>& hashMap){
    string output = "";
    output.reserve(input.size());
    for(const unsigned char &ch : input){
        output += hashMap.at(ch);
    }
    return output;
}

string decode(const string& encoded, Node* root){
    string output = "";
    Node* traversalNode = root;
    for(int i = 0; i<encoded.size(); i++){
        if(encoded[i] == '0') traversalNode = traversalNode->left;
        else if(encoded[i] == '1') traversalNode = traversalNode->right;
        if(traversalNode->data != '\0'){
            output += traversalNode->data;
            traversalNode = root; 
        }
    }
    return output;
}

int main() {
    // Sample String
    string inputString = "TOBEORNOTTOBEORTOBEORNOTTOBE";
    // For every byte we have 8 bits and 2 bit values : 0 or 1. Possible values of a byte : 2^8 = 256
    constexpr int uniqueBytes = 256;
    vector<int> freqArr(uniqueBytes, 0);
    for(unsigned char ch : inputString)
        freqArr[ch]++;

    unordered_map<unsigned char, string> hashMap;
    
    Node* root = createTree(freqArr);
    string curr = "";
    createHuffman(root, curr, hashMap);
    
    string encodedString = encode(inputString, hashMap);
    string decodedString = decode(encodedString, root);
    cout << (inputString == decodedString);
    return 0;
}
