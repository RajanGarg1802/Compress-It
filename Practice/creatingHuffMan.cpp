#include<iostream>
#include<vector>
#include<queue>
#include<utility>
#include<unordered_map>
using namespace std;

class Node{
public:
    int freq;
    char data;
    Node* left;
    Node* right;
    Node(int val, char ch){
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
        Node* newNode = new Node(myArr[i], i + 'A');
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

void createHuffman(Node* root, string &curr, unordered_map<char, string>& hashMap){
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

int main() {
    // Sample String
    string s = "TOBEORNOTTOBEORTOBEORNOT";
    // 26 UpperCase Alphabets
    constexpr int alphabetSize = 26;
    vector<int> hashArr(alphabetSize, 0);
    // A->0, B->1 ..... Z->25;
    for(char ch : s) hashArr[ch - 'A']++;

    unordered_map<char, string> hashMap;
    
    Node* root = createTree(hashArr);
    string curr = "";
    createHuffman(root, curr, hashMap);
    
    for(const auto& temp : hashMap){
        cout << temp.first << " : " << temp.second << endl;
    }
    return 0;
}
