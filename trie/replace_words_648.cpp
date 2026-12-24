class Trie {
public:
    Trie* children[26] = {};
    bool terminal;
    string word;

    Trie() {
        terminal = false;
        word = "";
    }

    void insert(const string& s) {
        Trie* cursor = this;
        for (int i = 0; i < s.size(); i++) {
            if (cursor->children[s[i] - 'a'] == nullptr) {
                cursor->children[s[i] - 'a'] = new Trie();
            }
            cursor = cursor->children[s[i] - 'a'];
            if (i == s.size()-1) {
                cursor->terminal = true;
                cursor->word = s;
            }
        }
    }
};

class Solution {
public:
    string replaceWords(vector<string>& dictionary, string sentence) {
        Trie* root = new Trie();
        for (const string& w : dictionary) {
            root->insert(w);
        }

        int n = sentence.size();
        Trie* temp = root;

        string result = "";
        for (int i = 0; i < n; i++) {
            if (temp->children[sentence[i] - 'a'] == nullptr) {
                while(i < n && sentence[i] != ' ') {
                    result += sentence[i];
                    i++;
                }
                result += " ";
            }
            else {
                int j = i;
                while(j < n && sentence[j] != ' ' && temp->children[sentence[j] - 'a']) {
                    temp = temp->children[sentence[j] - 'a'];
                    if (temp->terminal) {
                        result += temp->word + " ";
                        i = j;
                        break;
                    }
                    j++;
                }
                if (i == j) {
                    while(i < n && sentence[i] != ' ') {
                        i++;
                    }
                }
                else {
                    while(i < n && sentence[i] != ' ') {
                        result += sentence[i];
                        i++;
                    }
                    result += " ";
                }
                temp = root;
            }
        }

        return result.substr(0, result.size()-1);
    }
};
