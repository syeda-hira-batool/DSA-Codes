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
    void reorderList(ListNode* head) {

        if(head == NULL || head->next == NULL)
            return;

        // STEP 1: Find middle
        ListNode* slow = head;
        ListNode* fast = head;

        while(fast->next != NULL && fast->next->next != NULL) {
            slow = slow->next;
            fast = fast->next->next;
        }

        // STEP 2: Separate second half
        ListNode* curr = slow->next;
        slow->next = NULL;

        // STEP 3: Reverse second half
        ListNode* prev = NULL;
        ListNode* nextPtr = NULL;

        while(curr != NULL) {
            nextPtr = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextPtr;
        }

        // STEP 4: Merge both halves
        ListNode* temp = head;
        curr = prev;

        ListNode* newList = head;
 
        while(curr != NULL) {

            ListNode* firstNext = temp->next;
            ListNode* secondNext = curr->next;

            temp->next = curr;
            curr->next = firstNext;

            temp = firstNext;
            curr = secondNext;
        }
    }
};

