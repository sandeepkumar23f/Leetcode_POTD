class Solution {
public:
    typedef long long ll;
    ll appealSum(string s) {
        int n = s.length();
        vector<int> last(26,-1);
        ll result=0;
        for(int i=0; i<n; i++){
            int idx = s[i] - 'a';
            
            result += 1LL*(i-last[idx])*(n-i);
            last[idx] = i;
        }
        return result;
    }
};