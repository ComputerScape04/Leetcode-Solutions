class Solution {
public:
    long long appealSum(string s) {
        long long ans = 0;
        long long curr = 0;
        vector<int> last(26, -1);
        for (int i = 0; i < s.size(); i++) {
            curr += i - last[s[i] - 'a'];
            ans += curr;
            last[s[i] - 'a'] = i;
        }

        return ans;
    }
};
