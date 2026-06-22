#include<bits/stdc++.h>
using namespace std;

// The Compressed Structure 
struct Token{
    int distance;
    int length;
    char nextChar;
};

// Compress the string 
void compress(string &input, vector<Token> &tokensArr){
    int strLen = input.size();
    int pos = 0;
    // Searches from 0 index to current position
    while(pos < strLen){
        int bestLen = 0;
        int bestDist = 0;
        // Looks for a repeat of the character
        for(int i = 0; i<pos; i++){
            int len = 0;
            // Looks to for the length of the repeated pattern
            while(pos + len < strLen && i + len < strLen && input[pos + len] == input[i + len]){
                len++;
            }
            // Use the Pattern with greatest size
            if(len > bestLen){
                bestLen = len;
                bestDist = pos - i;
            }
        }
        // Add the token 
        if(pos + bestLen < strLen) tokensArr.push_back({bestDist, bestLen, input[pos + bestLen]});
        else tokensArr.push_back({bestDist, bestLen, '\0'});
        // Update our position
        if(pos + bestLen + 1 < strLen) pos += bestLen + 1;
        else pos = strLen;
    }
}

// Decompress using the tokens
void decompress(string &ans, vector<Token> &tokensArr){
    for(auto &temp : tokensArr){
        if(temp.length == 0){
            if(temp.nextChar != '\0'){
                ans += temp.nextChar;
            } 
        }
        else{
            //Run Time Decoding: The data decompressed during runtime is used for more decompression
            int startPointer = ans.size() - temp.distance;
            for(int i = 0; i<temp.length; i++){
                ans += ans[startPointer + i];
            }
            if(temp.nextChar != '\0') ans += temp.nextChar;
        }
    }
}

// Entry Point
int main(){
    string input = "TOBEORNOTTOBEORTOBEORNOT";
    vector<Token> tokensArr;
    compress(input, tokensArr);
    for(auto &temp : tokensArr){
        if(temp.nextChar != '\0') cout << temp.distance << " " << temp.length << " " << temp.nextChar << endl;
        else cout << temp.distance << " " << temp.length << " " << "EOL" << endl;
    }
    string ans = "";
    decompress(ans, tokensArr);
    //1: true
    cout << (input == ans);
    return 0;
}