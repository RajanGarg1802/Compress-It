#include<bits/stdc++.h>
using namespace std;

struct Token{
    int distance;
    int length;
    char nextChar;
};

void compress(string &input, vector<Token> &tokensArr){
    int strLen = input.size();
    int pos = 0;
    while(pos < strLen){
        int bestLen = 0;
        int bestDist = 0;
        for(int i = 0; i<pos; i++){
            int len = 0;
            while(pos + len < strLen && i + len < strLen && input[pos + len] == input[i + len]){
                len++;
            }
            if(len > bestLen){
                bestLen = len;
                bestDist = pos - i;
            }
        }
        if(pos + bestLen < strLen) tokensArr.push_back({bestDist, bestLen, input[pos + bestLen]});
        else tokensArr.push_back({bestDist, bestLen, '\0'});
        if(pos + bestLen + 1 < strLen) pos += bestLen + 1;
        else pos = strLen;
    }
}

void decompress(string &ans, vector<Token> &tokensArr){
    for(auto &temp : tokensArr){
        if(temp.length == 0){
            if(temp.nextChar != '\0'){
                ans += temp.nextChar;
            } 
        }
        else{
            int startPointer = ans.size() - temp.distance;
            for(int i = 0; i<temp.length; i++){
                ans += ans[startPointer + i];
            }
            if(temp.nextChar != '\0') ans += temp.nextChar;
        }
    }
}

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
    cout << (input == ans);
    return 0;
}