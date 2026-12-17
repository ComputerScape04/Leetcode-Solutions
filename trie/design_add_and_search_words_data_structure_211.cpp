class WordDictionary {
    vector<WordDictionary*> children;
    bool terminal;
public:
    WordDictionary() {
        children = vector<WordDictionary*>(26);
        terminal = false;
    }
    
    void addWord(string word) {
        WordDictionary* cursor = this;
        for (int i = 0; i < word.size(); i++) {
            if (!cursor->children[word[i] - 'a']) {
                cursor->children[word[i] - 'a'] = new WordDictionary();
            }
            cursor = cursor->children[word[i] - 'a'];
            if (i == word.size()-1) {
                cursor->terminal = true;
            }
        }
    }

    bool dfs(string& word, int idx, WordDictionary* node) {
        if (idx == word.size())
            return node->terminal;

        if (word[idx] != '.') {
            WordDictionary* next = node->children[word[idx] - 'a'];
            return next && dfs(word, idx+1, next);
        }

        for (WordDictionary* child : node->children) {
            if (child && dfs(word, idx+1, child)) {
                return true;
            }
        }

        return false;
    }
    
    bool search(string word) {
        return dfs(word, 0, this);
    }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */
