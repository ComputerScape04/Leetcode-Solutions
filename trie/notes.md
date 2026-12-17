# Trie (Prefix Tree)

## Signals
- Problem asks for fast **prefix matching**, **autocomplete**, or **dictionary word lookup** across a collection of strings.
- Problem involves **wildcard matching** (`.` matching any character in a dictionary search) or **word search on a 2D board** with many candidate words.
- Problem asks for **longest common prefix**, **replacing words with shortest root**, or **maximum XOR** of two numbers (bitwise trie over 31/32 bits).

## Useful Observations
- **Time & Space Tradeoff**: Insert, exact `search`, and `startsWith` all run in $O(L)$ time where $L$ is the word/prefix length, independent of the number of stored words $N$.
- **Node Representation**:
  - **Fixed Array (`Trie* children[26]` or `vector<Trie*>(26)`)**: Fastest lookup and cache-friendly when the alphabet is small (e.g., lowercase `'a'..'z'`).
  - **Hash Map (`unordered_map<char, Trie*>`)**: Saves memory when the character set is large/sparse (ASCII/Unicode) or strings are long and non-overlapping.
- **Terminal Flag vs. Storing `word`**:
  - Use `bool isEnd` (or `terminal`) for standard dictionary queries (`search` vs. `startsWith`).
  - Store `string word` directly on terminal nodes (or clear it once found) in grid/DFS problems like *Word Search II* to avoid rebuilding strings along the recursion path and to deduplicate matches easily.
- **Pruning Dead Branches**: In 2D board word search, decrement a `passCount` (or delete leaf nodes with no remaining children) after finding a word so already-matched branches are never revisited.
- **Bitwise Trie**: Treat 32-bit integers as fixed-length binary strings from MSB (`31`) down to LSB (`0`). Greedily pick the opposite bit `1 - bit` at each level to maximize XOR.

## Key Variations
- **Standard Prefix Tree**: Implement `insert`, `search`, and `startsWith` (Implement Trie, 208).
- **Wildcard Search (`.` + DFS)**: When encountering `'.'`, branch recursively over all non-null `children[0..25]` (Design Add and Search Words Data Structure, 211).
- **Grid DFS + Trie**: Insert all target words into a trie, then run backtracking from each grid cell following `node->children[ch - 'a']` instead of searching each word independently (Word Search II, 212).
- **Prefix Counting / Shortest Root**: Track `prefixCount` / `endCount` on nodes for frequency queries, or stop at the first `isEnd` node when replacing words with their shortest dictionary root (Replace Words, 648).
- **Bitwise Trie (Max XOR)**: 2-child (`children[2]`) trie over bits `30..0` to find $\max (x \oplus y)$ in $O(32 \cdot N)$ time (Maximum XOR of Two Numbers in an Array, 421).

## Code Skeleton
```cpp
class Trie {
    struct Node {
        Node* children[26]{};
        bool isEnd = false;
    };

    Node* root;

    Node* findNode(const string& s) const {
        Node* cur = root;
        for (char c : s) {
            int idx = c - 'a';
            if (!cur->children[idx]) return nullptr;
            cur = cur->children[idx];
        }
        return cur;
    }

public:
    Trie() : root(new Node()) {}

    void insert(const string& word) {
        Node* cur = root;
        for (char c : word) {
            int idx = c - 'a';
            if (!cur->children[idx]) {
                cur->children[idx] = new Node();
            }
            cur = cur->children[idx];
        }
        cur->isEnd = true;
    }

    bool search(const string& word) const {
        Node* node = findNode(word);
        return node != nullptr && node->isEnd;
    }

    bool startsWith(const string& prefix) const {
        return findNode(prefix) != nullptr;
    }
};
```

## Traps
- **Confusing `search` and `startsWith`**: `startsWith` returns `true` if the path exists, while `search` must also verify `node->isEnd == true`.
- **Null-Dereferencing `children` Without Initialization**: In C++, raw pointer arrays like `Node* children[26];` are uninitialized unless zero-initialized (`{}` or `fill(nullptr)`), causing undefined behavior on `!cur->children[idx]`.
- **Forgetting `isEnd` on Prefix Words**: Inserting `"apple"` then `"app"` must still mark `'p'` as `isEnd = true` without overwriting existing `children` pointers.
- **MLE from Large `NUM_CHARS` Arrays**: Allocating `256` pointers per node on deep tries wastes huge memory; restrict to `'a' - 'z'` (`26`) when constraints guarantee lowercase English letters.
- **Duplicate Words in Grid/Wildcard DFS**: In *Word Search II*, multiple board paths can spell the same word; set `node->isEnd = false` (or `node->word.clear()`) upon recording a match to avoid duplicates.
