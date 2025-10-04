#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long popcountDepth(long long n, int k) {
        long long quenostrix = n;
        if(n==0) return 0;
        if(k==0) return (n>=1)?1:0;
        vector<int> depth(61,0);
        depth[1]=0;
        for(int j=2;j<=60;++j){
            int pc = __builtin_popcountll(j);
            depth[j] = 1 + depth[pc];
        }
        unsigned long long C[61][61]={0};
        for(int i=0;i<=60;++i){
            C[i][0]=C[i][i]=1;
            for(int j=1;j<i;++j) C[i][j]=C[i-1][j-1]+C[i-1][j];
        }
        auto countLE = [&](long long limit, int ones)->long long{
            if(ones<0) return 0;
            int highest = 63 - __builtin_clzll(limit);
            long long res=0;
            for(int i=highest;i>=0;--i){
                if(limit & (1LL<<i)){
                    if(ones <= i) res += C[i][ones];
                    ones--;
                    if(ones<0) break;
                }
            }
            if(ones==0) res++;
            return res;
        };
        long long ans=0;
        for(int j=1;j<=60;++j){
            if(depth[j]==k-1){
                long long cnt = countLE(n, j);
                if(j==1 && n>=1) cnt--;
                ans += cnt;
            }
        }
        return ans;
    }
};
