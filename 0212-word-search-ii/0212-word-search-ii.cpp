class Solution {
private:
    struct TrieNode {
        TrieNode* children[26] = {nullptr};
        string word;
    };

    void insert(TrieNode* root, const string& word) {
        TrieNode* curr = root;
        for (char ch : word) {
            int idx = ch - 'a';
            if (!curr->children[idx]) {
                curr->children[idx] = new TrieNode();
            }
            curr = curr->children[idx];
        }
        curr->word = word;
    }

    void dfs(vector<vector<char>>& board, int r, int c, TrieNode* parent, vector<string>& ans) {
        char ch = board[r][c];
        int idx = ch - 'a';
        TrieNode* curr = parent->children[idx];
        if (!curr) return;

        if (!curr->word.empty()) {
            ans.push_back(curr->word);
            curr->word.clear();
        }

        board[r][c] = '#';

        static const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int rows = static_cast<int>(board.size());
        int cols = static_cast<int>(board[0].size());

        for (const auto& d : dirs) {
            int nr = r + d[0];
            int nc = c + d[1];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && board[nr][nc] != '#') {
                if (curr->children[board[nr][nc] - 'a']) {
                    dfs(board, nr, nc, curr, ans);
                }
            }
        }

        board[r][c] = ch;

        // Prune dead leaf nodes
        bool hasChild = false;
        for (int i = 0; i < 26; ++i) {
            if (curr->children[i]) {
                hasChild = true;
                break;
            }
        }
        if (!hasChild && curr->word.empty()) {
            delete curr;
            parent->children[idx] = nullptr;
        }
    }

    void freeTrie(TrieNode* node) {
        if (!node) return;
        for (int i = 0; i < 26; ++i) {
            freeTrie(node->children[i]);
        }
        delete node;
    }

public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        TrieNode* root = new TrieNode();
        for (const string& w : words) {
            insert(root, w);
        }

        vector<string> ans;
        int rows = static_cast<int>(board.size());
        int cols = static_cast<int>(board[0].size());

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (root->children[board[r][c] - 'a']) {
                    dfs(board, r, c, root, ans);
                }
            }
        }

        freeTrie(root);
        return ans;
    }
};