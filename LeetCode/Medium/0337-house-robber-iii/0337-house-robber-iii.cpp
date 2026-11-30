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
    pair<int, int> helper(TreeNode* node) {
        if(node == nullptr)  return {0, 0};

        auto left = helper(node->left);
        auto right = helper(node->right);

        int rob = left.second + right.second + node->val;
        int skip = max(left.first, left.second) + max(right.first, right.second);
        return {rob, skip};
    }
public:
    int rob(TreeNode* root) {
        auto result = helper(root);
        return max(result.first, result.second);
    }
};