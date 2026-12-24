class Solution {
public:
    int minDeletion(string s, int k) {
        unordered_map<int, int> mp;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        for (auto& c : s) {
            mp[c]++;
        }

        int unique_chars = mp.size();
        if (unique_chars <= k) {
            return 0;
        }

        for (const auto& [k, v] : mp) {
            pq.push({v, k});
        }

        int chars_removed = 0;
        while(unique_chars != k) {
            chars_removed += pq.top().first;
            unique_chars -= 1;
            pq.pop();
        }

        return chars_removed;
    }
};
