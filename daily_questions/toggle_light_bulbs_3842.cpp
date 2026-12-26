class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int> state(101, 0);
        for (int& i : bulbs) {
            state[i] = !state[i];
        }
        vector<int> result;
        for (int i = 1; i < 101; i++) {
            if (state[i]) {
                result.push_back(i);
            }
        }
        return result;
    }
};
