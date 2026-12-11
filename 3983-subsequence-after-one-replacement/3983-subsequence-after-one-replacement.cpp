class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m =t.size();
        vector<int>front(n+1);
        front[0]=0;
        {
            int j=0;
            for(int i=0;i<n;i++){
                if(front[i]>m){
                    front[i+1]=m+1;
                    continue;
                }
                j=front[i];
                while(j<m && t[j]!=s[i])j++;
                if(j<m) front[i+1]=j+1;
                else front[i+1]=m+1;
            }
        }
        vector<int>back(n+1);
        back[n]=m;
        {
            int j = m-1;
            for(int i=n-1;i>=0;i--){
                if(back[i+1]<0){
                    back[i]=-1;
                    continue;
                }
                j=back[i+1]-1;
                while(j>=0 && t[j]!=s[i])j--;
                if(j>=0)back[i]=j;
                else back[i]=-1;
            }
        }
        if(front[n]<=m) return true;
        for(int i=0;i<n;i++){
            if(front[i]<=m && back[i+1]>=0)
                if(front[i]<back[i+1])return true;
        }
        return false;
    }
};