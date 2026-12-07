class Solution {
    
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int totalGroup = m; 
        for(int i = 0; i < n; i++) {
            if(group[i] == -1) {
                group[i] = totalGroup;
                totalGroup++;
            }
        }

        vector<vector<int>> groupItems(totalGroup);

        for(int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(totalGroup);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(totalGroup, 0);

        for(int i = 0; i < n; i++) {
            for(const auto j: beforeItems[i]) {
                if(group[i] == group[j]) {
                    itemGraph[j].push_back(i);
                    itemIndegree[i]++;
                } else {
                    groupGraph[group[j]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        vector<int> res;
        int groupProcessed = 0;

        queue<int> groupQueue;
        for(int i = 0; i < totalGroup; i++) {
            if(groupIndegree[i] == 0) {
                groupQueue.push(i);
                groupProcessed++;
                groupIndegree[i]--;
            }
        }

        while(!groupQueue.empty()) {
            int g = groupQueue.front();
            groupQueue.pop();

            int itemPorcessedInThisGroup = 0;
            vector<int> groupItem = groupItems[g];
            queue<int> itemQueue;

            for(int i = 0; i < groupItem.size(); i++) {
                if(itemIndegree[groupItem[i]] == 0) {
                    itemQueue.push(groupItem[i]);
                    itemPorcessedInThisGroup++;
                    itemIndegree[groupItem[i]]--;
                }
            }

            while(!itemQueue.empty()) {
                int item = itemQueue.front();
                itemQueue.pop();

                res.push_back(item);

                for(const int itemNebr : itemGraph[item]) {
                    if(--itemIndegree[itemNebr] == 0) {
                        itemQueue.push(itemNebr);
                        itemPorcessedInThisGroup++;
                    }
                }
            }

            if(itemPorcessedInThisGroup != groupItem.size())  return {};

            for(const int groupNebr : groupGraph[g]) {
                if(--groupIndegree[groupNebr] == 0) {
                    groupQueue.push(groupNebr);
                    groupProcessed++;
                }
            }
        }

        if(groupProcessed != totalGroup)  return {};

        return res;
    }
};