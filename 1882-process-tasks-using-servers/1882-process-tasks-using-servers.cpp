class Solution {
public:
    vector<int> assignTasks(vector<int>& servers, vector<int>& tasks) {
        int n=servers.size(), m=tasks.size();

        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> available;

        priority_queue<tuple<long long,int,int>, vector<tuple<long long,int,int>>, greater<tuple<long long,int,int>>> busy;

        for(int i=0;i<n;i++)
            available.push({servers[i],i});

        vector<int> ans(m);
        long long t=0;

        for(int i=0;i<m;i++) {
            t=max(t,(long long)i);

            while(!busy.empty() && get<0>(busy.top())<=t) {
                auto [end,w,id]=busy.top();
                busy.pop();
                available.push({w,id});
            }

            if(available.empty()) {
                t=get<0>(busy.top());

                while(!busy.empty() && get<0>(busy.top())<=t) {
                    auto [end,w,id]=busy.top();
                    busy.pop();
                    available.push({w,id});
                }
            }

            auto [w,id]=available.top();
            available.pop();

            ans[i]=id;
            busy.push({t+tasks[i],w,id});
        }

        return ans;
    }
};