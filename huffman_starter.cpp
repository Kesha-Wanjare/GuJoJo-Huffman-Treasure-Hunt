// ============================================================================
//  THE HUFFMAN TREASURE HUNT - starter file (C++17)
//  Pair: ______________________  &  ______________________
//
//  Rule: decode every clue with YOUR OWN program. No AI, no online tools,
//        no other pair's code. The final message is opened live.
//
//  Build:  g++ -std=c++17 huffman_starter.cpp -o huff
//  Run:    ./huff 1 
//
//  Log who was DRIVER (typing) for each function, e.g.  // driver: Aline
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ---------------------------------------------------------------- given ----
// Stage key: run this on your answer and show the number to your teacher.
const ll MOD = 1000000007LL;
ll checksum(const string& s) {
    ll h = 0;
    for (unsigned char b : s) h = (h * 131 + b) % MOD;
    return h;
}

// Reads a whole file (text or binary) into a string of bytes.
string readFile(const string& path) {
    ifstream in(path, ios::binary);
    if (!in) { cerr << "Cannot open " << path << "\n"; exit(1); }
    return string((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
}

// Splits a clue .txt file into its parts. A line starting with "# Part" starts
// a new part; other "#" lines are skipped. parts[0] = Part A, parts[1] = Part B ...
vector<string> partsOf(const string& path) {
    istringstream in(readFile(path)); string line; vector<string> parts;
    while (getline(in, line)) {
        if (!line.empty() && line[0] == '#') {
            if (line.find("Part") != string::npos) parts.push_back("");
            continue;
        }
        if (parts.empty()) parts.push_back("");
        parts.back() += line + "\n";
    }
    return parts;
}

// Keeps only the '0' and '1' characters (removes line breaks).
string onlyBits(const string& s) { string b; for (char c : s) if (c == '0' || c == '1') b += c; return b; }

// ------------------------------------------------------------ your code ----
// Design is YOUR decision. For each step, decide which data structures and
// helper functions you need, write them above, and return the step's answer
// (see "Your answer" in the handout). Reuse your earlier helpers - later steps
// are built from earlier ones. Be ready to explain WHY you chose each structure.

string solveStep1()  {
     /* s1_text.txt            */ return ""; }


string solveStep2()  {
    int i,j,k,l;  
    string file  = readFile("s2_table.txt");
    string s = file;
    for(i = 0; i < file.size(); i++){
        if(s[i] == '\n'){
            break;
        }
    }string first = "";
    string second = "";
    string message = "";
    char lastseen = '\n';
    unordered_map<string, int> v;
    for(j = i + 1; j < file.size(); j++){
        if(s[j] == '\n'){
            lastseen = '\n';
            v.emplace(second, stoi(first));
            first = "";
            second = "";
            if(j + 1 < file.size()){
                if(s[j + 1] == '#'){
                    break;
                }
            }
        }else if(s[j] == ' '){
            lastseen = ' ';
        }else if(lastseen == '\n'){
            first += s[j];
        }else if(lastseen == ' '){
            second += s[j];
        }
    }for(k = j + 1; k < file.size(); k++){
        if(s[k] == '\n'){
            break;
        }
    }for( l = k + 1; l < s.size(); l++){
        if(s[l] != '\n'){
            message += s[l];
        }else{
            break;
        }
    }
    string temp = "";
    string output = "";
    for(int y = 0; y < message.size(); y++){
        temp += message[y];
        if(v.find(temp) != v.end()){
            output += char(v[temp]);
            temp = "";
        }
    }return output;
}



string solveStep3()  {
    string file = readFile("clue1_codebook.txt");
    string s = file;
    int i, j, k, l, qr;
    for(qr = 0; qr < file.size(); qr++){
        if(s[qr] == '\n'){
            break;
        }
    }int enters = 0;
    for(i = qr + 1; i < file.size(); i++){
        if(s[i] == '\n'){
            enters += 1;
        }if(enters == 1){
            break;
        }
    }char lastseen = '\n';
    string first = "";
    string second = "";
    string message = "";
    unordered_map<string, int> v;
    for(j = i + 1; j < file.size(); j++){
        if(s[j] == '\n'){
            lastseen = '\n';
            v.emplace(second, stoi(first));
            first = "";
            second = "";
            if(j + 1 < file.size()){
                if(s[j + 1] == '#'){
                    break;
                }
            }
        }else if(s[j] == ' '){
            lastseen = ' ';
        }else if(lastseen == '\n'){
            first += s[j];
        }else if(lastseen == ' '){
            second += s[j];
        }
    }for(k = j + 1; k < file.size(); k++){
        if(s[k] == '\n'){
            break;
        }
    }
    for( l = k + 1; l < s.size(); l++){
        if(s[l] != '\n' && s[l] != ' '){
            message += s[l];
        }else if(s[l] == '\n'){
            continue;
        }else if(s[l] == ' '){
            break;
        }
    }
    string temp = "";
    string output = "";
    for(int y = 0; y < message.size(); y++){
        temp += message[y];
        if(v.find(temp) != v.end()){
            output += char(v[temp]);
            temp = "";
        }
    }return output; 
}
string solveStep4()  { 
    priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> min_child;
    string s = readFile("s4_queue.txt");
    int i, j;
    for(i = 0; i < s.size(); i++){
        if(s[i] == '\n'){
            break;
        }
    }char lastsaw = '\n';
    string first =  "", second = "";
    for(int j = i + 1; j < s.size(); j++){
        if(s[j] == '\n'){
            lastsaw = '\n';
            min_child.push({stoi(first), second});
            first = "";
            second = "";
        }else if(s[j] == ' '){
            lastsaw = ' ';
        }else{
            if(lastsaw == ' '){
                second += s[j];
            }else{
                first += s[j];
            }
        }
    }string message = "";
    while(!min_child.empty()){
        message += min_child.top().second;
        min_child.pop();
    }return message;
}
string solveStep5()  { return ""; }
string solveStep6()  { 
    string s = readFile("/home/kesha/Desktop/kesha/GuJoJo-Huffman-Treasure-Hunt/clue2/clue2_frequency_scroll.txt");
    int enters = 0;
    int i = 0, j, k, l;
    while(enters < 2){
        if(s[i] == '\n'){
            enters += 1;
        }i += 1;
    }vector<pair<int, int>> vec;
    char lastseen = '\n';
    string code = "", frequency = "";
    for(j = i; j < s.size(); j++){
        if(s[j] == ' '){
            lastseen = ' ';
        }else if(s[j] == '\n'){
            vec.emplace_back(stoi(frequency), stoi(code));
            code = "";
            frequency = "";
            lastseen = '\n';
        }else if(s[j] == '#'){
            break;
        }else{
            if(lastseen == ' '){
                frequency += s[j];
            }else{
                code += s[j];
            }
        }
    }k = j;
    while(enters < 3 && k < s.size()){
        if(s[k] == '\n'){
            enters += 1;
        }k += 1;
    }string message = "";
    for(l = k; l < s.size(); l++){
        if(s[l] != ' '){
            if(s[l] == '\n'){
                continue;
            }else{
                message += s[l];
            }
        }else{
            break;
        }
    }string curr = "";
    for(int y = 0; y < vec.size() - 1; y++){
        curr += '1';
    }
    unordered_map<string, int> v;
    sort(vec.begin(), vec.end());
    v[curr] = vec.front().second;
    vec.erase(vec.begin());
    curr.pop_back();
    curr += '0';
    v[curr] = vec.front().second;
    vec.erase(vec.begin());
    int q = vec.size();
    for(int i = 0; i < q; i++){
        curr.pop_back();
        curr.pop_back();
        curr += '0';
        v[curr] = vec[i].second;
    }string temp ="";
    string output ="";
    for (auto m : v){
        cout << m.first << " " << m.second << '\n';
    }
    for(int z = 0; z < message.size(); z++){
        temp += message[z];
        if(v.find(temp) != v.end()){
            output += char(v[temp]);
            temp = "";
        }
    }
    return "";
}
string solveStep7()  { /* s7_freq.txt            */ return ""; }
string solveStep8()  { /* clue3_tree_map.txt     (in clue3.zip) */ return ""; }
string solveStep9()  { /* s9_bits.txt            */ return ""; }
string solveStep10() { /* clue4_sealed_box.huff  (in clue4.zip) */ return ""; }
string solveStep11() { /* clue5_last_lock.huff   (in clue5.zip) */ return ""; }
string solveStep12() { /* s12_input.txt -> also save your file as s12.huff */ return ""; }

// ----------------------------------------------------------------- main ----
// Run:  ./huff 3     -> prints step 3's answer and its stage key
int main(int argc, char** argv) {
    if (argc < 2) { cout << "Usage: ./huff <step 1-12>\n"; return 0; }
    int step = atoi(argv[1]);
    string answer;
    switch (step) {
        case 1: answer = solveStep1(); break;   case 2: answer = solveStep2(); break;
        case 3: answer = solveStep3(); break;   case 4: answer = solveStep4(); break;
        case 5: answer = solveStep5(); break;   case 6: answer = solveStep6(); break;
        case 7: answer = solveStep7(); break;   case 8: answer = solveStep8(); break;
        case 9: answer = solveStep9(); break;   case 10: answer = solveStep10(); break;
        case 11: answer = solveStep11(); break; case 12: answer = solveStep12(); break;
        default: cout << "Steps are 1-12\n"; return 0;
    }
    cout << "Step " << step << " answer:\n" << answer << "\n";
    cout << "Stage key: " << checksum(answer) << "  (last two digits: " << checksum(answer) % 100 << ")\n";
    return 0;
}
