/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    void reverseLL(ListNode** newRoot, ListNode* curr, ListNode* prev) {
        if (!curr) {
            return;
        }

        reverseLL(newRoot, curr->next, curr);

        if (*newRoot == nullptr) {
            *newRoot = curr;
        }

        curr->next = prev;
    }

    ListNode* reverseList(ListNode* head) {
        ListNode* root = nullptr;
        reverseLL(&root, head, nullptr);
        return root;
    }
};
