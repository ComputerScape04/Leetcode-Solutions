#include <iostream>
#include <string>
#include <vector>

#define NUM_CHARS 256

class trie {
    std::vector<trie*> children = std::vector<trie*>(NUM_CHARS);
    bool terminal;

public:
    trie() {
        terminal = false;
    }

    void printTrie(trie* root, std::string prefix) {
        if (!root) {
            std::cout << "Dictionary is empty!\n";
            return;
        }

        if (root->terminal) {
            std::cout << prefix << '\n';
        }

        for (size_t i = 0; i < NUM_CHARS; i++) {
            if (root->children[i]) {
                printTrie(root->children[i], prefix + (char)i);
            }
        }
    }

    trie* createNode() {
        return new trie();
    }

    bool insert(trie** root, std::string input) {
        if (*root == nullptr) {
            *root = createNode();
        }

        trie* cursor = *root;

        for (size_t i = 0; i < input.size(); i++) {
            if (cursor->children[input[i]] == nullptr) {
                cursor->children[input[i]] = createNode();
            }
            cursor = cursor->children[input[i]];
            
            // last character
            if (i == input.size()-1) {
                cursor->terminal = true;
            }
        }

        return true;
    }

};

int main() {

    trie* root = new trie();

    root->insert(&root, "BOTA");
    root->insert(&root, "BOAT");
    root->insert(&root, "GYAT");
    root->insert(&root, "GOAT");
    root->insert(&root, "GRAB");

    root->printTrie(root, "");

    return 0;
}