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

    int computeMaxPathAndReturnRootMax(TreeNode* curr, int & ans)
    {
        if(curr == NULL)
        {
            return 0;
        }
        int leftMax = computeMaxPathAndReturnRootMax(curr->left, ans);
        int rightMax = computeMaxPathAndReturnRootMax(curr->right, ans);

        int maxSumWithRoot = max(curr->val, curr->val + leftMax + rightMax);
        maxSumWithRoot = max(maxSumWithRoot, curr->val + max(leftMax, rightMax));

        ans = max(ans, maxSumWithRoot);

        return max(curr->val, curr->val + max(leftMax, rightMax));
    }
    int maxPathSum(TreeNode* root) {
        /*
        Approach: Bringing from pen-paper to here
        function called computeMaxPathAndReturnRootMax
        which computes and updates max path in function parameter, and returns max 
        sum possible by including root
        1. if root->val is NULL; return 0
        2. call function for left subtree. return would be max sum include left subtree root
        3. call function for right subtree. return would be max sum including right subtree root
        4. max(root, root + max(leftMax, rightMax), root + leftMax+rightMax) can be max path if it is greater than current answer
        5. return max(root, root + max(leftMax, rightMax))
        */
        int ans = INT_MIN;
        computeMaxPathAndReturnRootMax(root, ans);
        return ans;
    }
};
