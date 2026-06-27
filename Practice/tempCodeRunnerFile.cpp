tring encode(const string& input, const unordered_map<unsigned char, string>& hashMap){
    string output = "";
    for(char ch : input){
        output += hashMap[ch];
    }
    return output;
}
