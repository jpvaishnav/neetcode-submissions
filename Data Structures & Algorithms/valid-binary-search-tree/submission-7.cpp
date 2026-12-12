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
    bool compareRootWithLeftSubtree(TreeNode* root, TreeNode* curr)
    {
        // comparison that root value is greater than curr value
        // in-order traversal
        if(root == NULL || curr == NULL)
        {
            return true;
        }
        if(root->val > curr-> val && compareRootWithLeftSubtree(root, curr->left) && compareRootWithLeftSubtree(root, curr->right))
        {
            return true;
        }

        return false;
    }

    bool compareRootWithRightSubtree(TreeNode* root, TreeNode* curr)
    {
        if(root == NULL || curr==NULL)
        {
            return true;
        }

        if(root-> val < curr-> val && compareRootWithRightSubtree(root, curr->left) && compareRootWithRightSubtree(root, curr-> right))
        {
            return true;
        }
        return false;
    }

    int getLeftSubtreeMax(TreeNode* root)
    {
        if(root->right!=NULL)
        {
            return getLeftSubtreeMax(root->right);
        }
        return root->val;
    }

    int getRightSubtreeMin(TreeNode* root)
    {
        if(root->left!=NULL)
        {
            return getRightSubtreeMin(root->left);
        }
        return root->val;
    }


    bool isValidBST(TreeNode* root) {
        /* lets code to ensure catching mistakes or trade-offs in AI generated code */

        /*
        Approach - 
        Pre-order traversal
            - if root is NULL, return true
            1. given a root, check false conditions of left node key, right node key.
                - if condition of BST is not satisfied, return false
            2. call isValidBST(leftSubtree) -> if false -> return false
            3. call isValidBST(rightSubtree) -> if false -> return false
            4. return true
        Time complexity: 
            Worst case: O(N) : N = number of nodes in the tree
            Best case: O(1): because of early exist logic
            Average case: O(1) + O(2) + O(3) + .... O(N) = ?
        Aux space complexity: O(H) = O(logN): At max H function calls in function call stack

        Problem with above approach - 
            - test case fails
                root=[0,-1000,1000,null,null,0]
            - because it does not check if root is greater or lesser than all nodes from left/right subtree.
            - add this check just after checking root of left subtree and right subtree
            This approach is correct, but getting TLE b/c of repititive comparison function at each node.
            - time complexity:
        Optimized soln:
        - after comparison of root key with root left key and right root key, 
                and check that left subtree is individually binary search tree, 
                and right subtree is individually binary search tree, 
        what is left now is - 
            a check to get max from left subtree and compare that with root key,
            to get min from right subtree and compare with root key
            time complexity of getting left subtree max and right subtree min is O(H)
            because left and right subtree are already BST, [Use pre-computed information]
                - so max in left subtree would be rightmost node,
                - min in right subtree would be leftmost node
        so, total time complexity: O(N*H), aux space: O(H)
        while, Inorder traversal and vector sorted approach: Time: O(N), aux space: O(N)
        */
        if(root == NULL)
        {
            return true;
        }

        if(root->left!=NULL && root->val <= root->left->val)
        {
            return false;
        }

        if(root->right!=NULL & root->val >= root->right->val)
        {
            return false;
        }

        // // root value is greater than all nodes in left subtree
        // if(root->left!=NULL && compareRootWithLeftSubtree(root, root->left) == false)
        // {
        //     return false;
        // }

        // if(root->right!=NULL && compareRootWithRightSubtree(root, root->right) == false)
        // {
        //     return false;
        // }

        if(isValidBST(root->left)== false || isValidBST(root->right) == false)
        {
            return false;
        }

        if(root->left!=NULL)
        {
            int leftMax = getLeftSubtreeMax(root->left);
            if(root->val <= leftMax) // IdeaL: root should be greater than left max. reverse ideal condition for false check
            {
                return false;
            }
        }

        if(root->right!=NULL)
        {
            int rightMin = getRightSubtreeMin(root->right);
            if(root->val >= rightMin)
            {
                return false;
            }
        }

        return true;
    }
};
