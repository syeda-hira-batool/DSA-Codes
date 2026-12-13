/*
Q2: You are given a binary family tree where each node represents a family member, and each level represents a generation. 
Write a C++ function that finds the Most Recent Common Ancestor (MRCA) of all members in the deepest generation of the tree.
1. First, identify all the nodes that appear at the maximum depth.  
2. If there is only one such node, return that node.  
3. If there are multiple deepest nodes, return their Lowest Common Ancestor (LCA).  
Your function should take the root of the tree and return the family member who is the MRCA of all nodes in the deepest generation. 
The Lowest Common Ancestor (LCA) of two nodes in a binary tree is the deepest (or lowest) node in the tree that has both nodes as descendants.
*/


class Solution {
public:

    struct Result {
        TreeNode* ancestor;
        int depth;
    };

    Result findMRCA(TreeNode* root) {

        // Base case
        if(root == NULL) {
            return {NULL, 0};
        }

        // Recursively find answers in both subtrees
        Result left = findMRCA(root->left);
        Result right = findMRCA(root->right);

        // Left subtree is deeper
        if(left.depth > right.depth) {
            return {left.ancestor, left.depth + 1};
        }

        // Right subtree is deeper
        if(right.depth > left.depth) {
            return {right.ancestor, right.depth + 1};
        }

        // Both have equal depth
        // Current root is their common ancestor
        return {root, left.depth + 1};
    }

    TreeNode* subtreeWithAllDeepest(TreeNode* root) {
        return findMRCA(root).ancestor;
    }
};
 
