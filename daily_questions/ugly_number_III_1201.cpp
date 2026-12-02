/* Ugly Solution (heavily unoptimized) */
/*
i j k -- starting from 1
min(a*i, b*j, c*k) -- depending on which was chosen, increment either i,j or k

*/

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        int i, j, k;
        i = j = k = 1;
        unordered_map<int, int> mp;

        int uglyNum;
        for (int m = 0; m < n; m++) {
            int a1 = a * i;
            int b1 = b * j;
            int c1 = c * k;

            uglyNum = min({a1, b1, c1});
            if (mp.find(uglyNum) != mp.end()) {
                m--;
                if (uglyNum == a1)
                    i++;
                else if (uglyNum == b1)
                    j++;
                else
                    k++;
                continue;
            }
            mp[uglyNum] = 1;

            if (uglyNum == a1)
                i++;
            else if (uglyNum == b1)
                j++;
            else
                k++;
        }

        return uglyNum;
    }
};

/* Optimized Solution */
class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long lo = min({a, b, c});
        long long hi = n * lo;
        long long ab = lcm((long long)a,(long long)b);
        long long bc = lcm((long long)b,(long long)c);
        long long ac = lcm((long long)a,(long long)c);
        long long abc = lcm(ab,(long long)c);
        long long result;

        while(lo <= hi) {
            long long x = lo + (hi - lo) / 2;
            long long countX = (x/a + x/b + x/c) - (x/ab + x/bc + x/ac) + x/abc;
            
            if (countX >= n) {
                result = x;
                hi = x - 1;
            }
            else {
                lo = x + 1;
            }
        }

        return result;
    }
};
