#include <bits/stdc++.h>
using namespace std;

struct Node {
    char ch;
    int freq;
    Node *left, *right;
    Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
};

struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

void generateCodes(Node* root, string code, unordered_map<char,string>& huffmanCode) {
    if (!root) return;
    if (!root->left && !root->right) {
        huffmanCode[root->ch] = code;
    }
    generateCodes(root->left, code + "0", huffmanCode);
    generateCodes(root->right, code + "1", huffmanCode);
}

Node* buildTree(unordered_map<char,int>& freq) {
    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (auto p : freq) pq.push(new Node(p.first, p.second));
    while (pq.size() > 1) {
        Node *l = pq.top(); pq.pop();
        Node *r = pq.top(); pq.pop();
        Node *parent = new Node('\0', l->freq + r->freq);
        parent->left = l; parent->right = r;
        pq.push(parent);
    }
    return pq.top();
}

string encode(const string& text, unordered_map<char,string>& huffmanCode) {
    string encoded = "";
    for (char c : text) encoded += huffmanCode[c];
    return encoded;
}

string decode(Node* root, const string& encoded) {
    string decoded = "";
    Node* curr = root;
    for (char bit : encoded) {
        curr = (bit == '0') ? curr->left : curr->right;
        if (!curr->left && !curr->right) {
            decoded += curr->ch;
            curr = root;
        }
    }
    return decoded;
}

int main() {
    // Step 1: Read input file
    ifstream inFile("input.txt");
    string text((istreambuf_iterator<char>(inFile)), istreambuf_iterator<char>());
    inFile.close();

    // Step 2: Frequency map
    unordered_map<char,int> freq;
    for (char c : text) freq[c]++;

    // Step 3: Build Huffman Tree
    Node* root = buildTree(freq);

    // Step 4: Generate codes
    unordered_map<char,string> huffmanCode;
    generateCodes(root, "", huffmanCode);

    cout << "Huffman Codes:\n";
    for (auto p : huffmanCode) cout << p.first << " : " << p.second << "\n";

    // Step 5: Encode
    string encoded = encode(text, huffmanCode);

    // Save encoded to file (binary-like)
    ofstream outFile("compressed.txt");
    outFile << encoded;
    outFile.close();

    cout << "\nEncoded saved to compressed.txt\n";

    // Step 6: Decode back
    string decoded = decode(root, encoded);
    ofstream outDecoded("decompressed.txt");
    outDecoded << decoded;
    outDecoded.close();

    cout << "Decoded saved to decompressed.txt\n";
}
