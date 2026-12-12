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

    void countGoodNodes(TreeNode* curr, int max_ancestor, int & count)
    {
        if(curr == NULL)
        {
            return;
        }
        if(curr->val >= max_ancestor)
        {
            max_ancestor = curr->val;
            count++;
        }
        countGoodNodes(curr->left, max_ancestor, count);
        countGoodNodes(curr->right, max_ancestor, count);
    }

    int goodNodes(TreeNode* root) {
        /*
        Approach - perform pre-order traversal and maintain a variable max_ancestor
        root-> val should be greater than max_ancestor for a good node
        recursion with max_ancestor value for left subtree
        recursion with same max_ancestor value for right subtree
        - do not pass max_ancestor as address to keep parent value same for both left and right subtree, otherwise left subtree traversal will over-ride the value, when function call goes to right subtree
        */
        int count = 0;
        int max_ancestor = INT_MIN;
        countGoodNodes(root, max_ancestor, count);
        return count;
    }
};
