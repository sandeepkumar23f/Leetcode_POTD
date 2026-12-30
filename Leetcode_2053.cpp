class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map<string,int> fq;
        for(string ch : arr){
           fq[ch]++;
        }
        for(string s : arr){
            if(fq[s]==1) k--;
            if(k==0) return s;
        }
        return "";
    }
};
