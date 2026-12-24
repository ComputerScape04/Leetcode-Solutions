/* TLE Solution */
/*
a b c
a e d
a f g
*/

class Solution {
public:
    bool findStringInBoard(vector<vector<char>> board, const string& s, int i, int j, int r, int c, int index) {

        if (index == s.size())
            return true;

        board[i][j] = '0';

        if (i-1 >= 0 && board[i-1][j] != '0' && board[i-1][j] == s[index]) {
            if (findStringInBoard(board, s, i-1, j, r, c, index+1)) return true;
        }
        if (i+1 < r && board[i+1][j] != '0' && board[i+1][j] == s[index]) {
            if (findStringInBoard(board, s, i+1, j, r, c, index+1)) return true;
        }
        if (j-1 >= 0 && board[i][j-1] != '0' && board[i][j-1] == s[index]) {
            if (findStringInBoard(board, s, i, j-1, r, c, index+1)) return true;
        }
        if (j+1 < c && board[i][j+1] != '0' && board[i][j+1] == s[index]) {
            if (findStringInBoard(board, s, i, j+1, r, c, index+1)) return true;
        }

        return false;
    }

    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        vector<string> result;
        int r = board.size();
        int c = board[0].size();

        for (const string& s : words) {
            bool found = 0;
            for (int i = 0; i < r; i++) {
                for (int j = 0; j < c; j++) {
                    if (board[i][j] == s[0]) {
                        if (findStringInBoard(board, s, i, j, r, c, 1)) {
                            result.push_back(s);
                            found = 1;
                            break;
                        }
                    }
                }
                if (found)
                    break;
            }
        }

        return result;
    }
};

/* Trie Solution */
class Trie {
public:
    Trie* children[26] = {};
    bool terminal;
    string word;

    Trie() {
        terminal = false;
        word = "";
    }

    void insert(const string& word) {
        Trie* cursor = this;
        for (int i = 0; i < word.size(); i++) {
            if (cursor->children[word[i] - 'a'] == nullptr) {
                cursor->children[word[i] - 'a'] = new Trie();
            }
            cursor = cursor->children[word[i] - 'a'];
            if (i == word.size()-1) {
                cursor->terminal = true;
                cursor->word = word;
            }
        }
    }
};

class Solution {
    vector<string> result;
public:
    void findStringInBoard(vector<vector<char>>& board, int i, int j, int r, int c, Trie* node) {
        char ch = board[i][j];

        if (node->children[board[i][j] - 'a'] == nullptr) {
            return;
        }

        node = node->children[board[i][j] - 'a'];
        if (node->terminal && node->word != "") {
            result.push_back(node->word);
            node->word = "";
        }
        board[i][j] = '0';

        if (i-1 >= 0 && board[i-1][j] != '0' && node->children[board[i-1][j] - 'a'] != nullptr) {
            findStringInBoard(board, i-1, j, r, c, node);
        }
        if (i+1 < r && board[i+1][j] != '0' && node->children[board[i+1][j] - 'a'] != nullptr) {
            findStringInBoard(board, i+1, j, r, c, node);
        }
        if (j-1 >= 0 && board[i][j-1] != '0' && node->children[board[i][j-1] - 'a'] != nullptr) {
            findStringInBoard(board, i, j-1, r, c, node);
        }
        if (j+1 < c && board[i][j+1] != '0' && node->children[board[i][j+1] - 'a'] != nullptr) {
            findStringInBoard(board, i, j+1, r, c, node);
        }

        board[i][j] = ch;
    }

    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        int r = board.size();
        int c = board[0].size();

        Trie* root = new Trie();
        for (const string& s : words) {
            root->insert(s);
        }

        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                findStringInBoard(board, i, j, r, c, root);
            }
        }

        return result;
    }   
};
