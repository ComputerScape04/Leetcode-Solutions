class Solution {
public:
    int smallestUniqueSubarray(vector<int>& nums) {
        int n = nums.size();

        int i = 1, j = n;
        long long minLen = n+1;
        long long MOD = 1e9 + 7;
        long long BASE = 1e5 + 3;

        // usign polynomial hashing technique
        // h(a) = (a0 * B^L-1 + a1 * B^L-2 + ... aL-1 * B^0) % MOD

        while(i <= j) {
            long long L = (i + j) / 2;
            long long hash = 0;
            unordered_map<long long, int> freq;

            long long power = 1;
            // calculate B^L-1 element, 
            // so we can remove it in O(1) time later
            for (int i = 0; i < L-1; i++)
                power = (BASE * power) % MOD;

            // compute first hash of window L
            for (int i = 0; i < L; i++)
                hash = (hash * BASE + nums[i]) % MOD;
            
            // store the hash in a map
            freq[hash]++;

            // start sliding window of length L
            for (int i = L; i < n; i++) {
                int incoming = nums[i];
                int outgoing = nums[i - L];

                hash = ((hash - (outgoing * power) % MOD) % MOD + MOD) % MOD;

                hash = (hash * BASE + incoming) % MOD;

                freq[hash]++;
            }

            int temp = minLen;

            // check if any hash count is 1
            for (const auto& [k,v] : freq) {
                if (v == 1) {
                    minLen = min(minLen, L);
                    break;
                }
            }

            // no unique subarray found, increase window size from L
            if (minLen == temp)
                i = L + 1;
            // unique subarray found, lower the minsize search space
            else
                j = L - 1;
        }

        return minLen;
    }
};
