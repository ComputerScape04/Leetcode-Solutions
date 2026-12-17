class Trie {
    vector<Trie*> children;
    bool terminal;

public:
    Trie() {
        children = vector<Trie*>(26);
        terminal = false;
    }
    
    void insert(string word) {
        Trie* cursor = this;
        for (int i = 0; i < word.size(); i++) {
            if (!cursor->children[word[i] - 'a']) {
                cursor->children[word[i] - 'a'] = new Trie();
            }
            cursor = cursor->children[word[i] - 'a'];
            if (i == word.size()-1) {
                cursor->terminal = true;
            }
        }
    }
    
    bool search(string word) {
        Trie* cursor = this;
        for (int i = 0; i < word.size(); i++) {
            if (cursor->children[word[i] - 'a']) {
                cursor = cursor->children[word[i] - 'a'];
            }
            else {
                return false;
            }
        }
        return cursor->terminal ? true : false;
    }
    
    bool startsWith(string prefix) {
        Trie* cursor = this;
        for (int i = 0; i < prefix.size(); i++) {
            if (cursor->children[prefix[i] - 'a']) {
                cursor = cursor->children[prefix[i] - 'a'];
            }
            else {
                return false;
            }
        }
        return true;
    }
};

/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * bool param_2 = obj->search(word);
 * bool param_3 = obj->startsWith(prefix);
 */
