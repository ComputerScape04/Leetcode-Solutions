class Solution {
public:
    bool canAliceWin(int n) {
        bool alice = false;
        bool bob = true;

        int i = 10;
        while(i > 0 && n >= i) {
            if (i % 2) {
                n = n - i;
                bob = true;
                alice = false;
            }
            else {
                n = n - i;
                alice = true;
                bob = false;
            }
            i--;
        }

        return alice;
    }
};
