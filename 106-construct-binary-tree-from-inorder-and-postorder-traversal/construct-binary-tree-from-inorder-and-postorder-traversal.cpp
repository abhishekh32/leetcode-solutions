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
    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        inorderIndex.clear();
        inorderIndex.reserve(inorder.size());
        for (int i = 0; i < static_cast<int>(inorder.size()); ++i) {
            inorderIndex[inorder[i]] = i;
        }

        int postorderIdx = static_cast<int>(postorder.size()) - 1;
        return build(postorder, 0, static_cast<int>(inorder.size()) - 1, postorderIdx);
    }

private:
    unordered_map<int, int> inorderIndex;

    TreeNode* build(const vector<int>& postorder, int left, int right, int& postorderIdx) {
        if (left > right) {
            return nullptr;
        }

        int rootVal = postorder[postorderIdx--];
        TreeNode* root = new TreeNode(rootVal);

        int mid = inorderIndex[rootVal];
        root->right = build(postorder, mid + 1, right, postorderIdx);
        root->left = build(postorder, left, mid - 1, postorderIdx);

        return root;
    }
};