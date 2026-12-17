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
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        inorderIndex.clear();
        inorderIndex.reserve(inorder.size());
        for (int i = 0; i < static_cast<int>(inorder.size()); ++i) {
            inorderIndex[inorder[i]] = i;
        }

        int preorderIdx = 0;
        return build(preorder, 0, static_cast<int>(inorder.size()) - 1, preorderIdx);
    }

private:
    unordered_map<int, int> inorderIndex;

    TreeNode* build(const vector<int>& preorder, int left, int right, int& preorderIdx) {
        if (left > right) {
            return nullptr;
        }

        int rootVal = preorder[preorderIdx++];
        TreeNode* root = new TreeNode(rootVal);

        int mid = inorderIndex[rootVal];
        root->left = build(preorder, left, mid - 1, preorderIdx);
        root->right = build(preorder, mid + 1, right, preorderIdx);

        return root;
    }
};
