
class Solution {
public:

    // STEP 1: Merge two sorted linked lists
    ListNode* merge(ListNode* list1, ListNode* list2) {

        ListNode dummy(0);
        ListNode* tail = &dummy;

        while(list1 != NULL && list2 != NULL) {

            if(list1->val <= list2->val) {
                tail->next = list1;
                list1 = list1->next;
            }
            else {
                tail->next = list2;
                list2 = list2->next;
            }

            tail = tail->next;
        }

        // Attach remaining nodes
        if(list1 != NULL) {
            tail->next = list1;
        }
        else {
            tail->next = list2;
        }

        return dummy.next;
    }


    // STEP 2: Divide the linked list
    ListNode* getMiddle(ListNode* head) {

        ListNode* slow = head;
        ListNode* fast = head->next;

        while(fast != NULL && fast->next != NULL) {
            slow = slow->next;
            fast = fast->next->next;
        }

        return slow;
    }


    // STEP 3: Recursive Merge Sort
    ListNode* sortList(ListNode* head) {

        // Base case
        if(head == NULL || head->next == NULL) {
            return head;
        }

        // Find middle
        ListNode* mid = getMiddle(head);

        // Divide into two lists
        ListNode* right = mid->next;
        mid->next = NULL;

        // Recursively sort both halves
        ListNode* leftSorted = sortList(head);
        ListNode* rightSorted = sortList(right);

        // Merge sorted halves
        return merge(leftSorted, rightSorted);
    }
};

