/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
    pair<pair<int, int>, int> helper(TreeNode* node) {
        if(node == nullptr)  return {{1e9, 0}, 0};

        auto left = helper(node->left);
        auto right = helper(node->right);

        int cam = 1 + min({left.first.first, left.first.second, left.second}) + min({right.first.first, right.first.second, right.second}); // 1 + min of all cases from left + min of all cases from right
        int noCamButCovered = min({left.first.first + right.first.second, right.first.first + left.first.second, left.first.first + right.first.first});  // min of either get cam from left + noCamButCovered from right or cam from right noCamButCovered form left or both left and right have cam
        int noCamNotCovered = left.first.second + right.first.second;  // both should be covered (but they should not be using cam)
        
        return {{cam, noCamButCovered}, noCamNotCovered};
    }
public:
    int minCameraCover(TreeNode* root) {
        auto result = helper(root);
        return min(result.first.first, result.first.second);
    }
};