#include <string>
#include <sstream>

// Definition for a binary tree node.
// struct TreeNode {
//     int val;
//     TreeNode *left;
//     TreeNode *right;
//     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
// };

class Codec {
public:
    // Encodes a tree to a single string.
    std::string serialize(TreeNode* root) {
        std::ostringstream out;
        serializeDFS(root, out);
        return out.str();
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(std::string data) {
        std::istringstream in(data);
        return deserializeDFS(in);
    }

private:
    void serializeDFS(TreeNode* node, std::ostringstream& out) {
        if (!node) {
            out << "#,";
            return;
        }
        out << node->val << ',';
        serializeDFS(node->left, out);
        serializeDFS(node->right, out);
    }

    TreeNode* deserializeDFS(std::istringstream& in) {
        std::string token;
        if (!std::getline(in, token, ',') || token == "#") {
            return nullptr;
        }
        TreeNode* node = new TreeNode(std::stoi(token));
        node->left = deserializeDFS(in);
        node->right = deserializeDFS(in);
        return node;
    }
};