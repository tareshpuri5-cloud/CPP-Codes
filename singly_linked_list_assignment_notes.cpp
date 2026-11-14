/*
 * ============================================================================
 * SINGLY LINKED LIST — ASSIGNMENT NOTES & SOLUTIONS
 * Style: Iterative, O(N) Time, O(1) Auxiliary Space (Manual Pointer Control)
 * ============================================================================
 * Problems Covered (Solved from Assignment Sheet):
 *   1. Delete N Nodes After M Nodes (LC 1474)
 *   2. Merge Two Sorted Lists (LC 21)
 *   3. Print / Remove Kth Node from the End (LC 19)
 *   4. Intersection of Two Linked Lists (LC 160)
 *   5. Rotate List (LC 61)
 *   6. Odd Even Linked List (LC 328)
 *   7. Swapping Nodes in a Linked List (LC 1721)
 *   8. Bonus: Reverse Nodes in k-Group (LC 25 - Hard)
 * ============================================================================
 */

#include <iostream>
#include <algorithm>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

// ============================================================================
// 1. DELETE N NODES AFTER M NODES (LeetCode 1474)
// Approach:
//   - Walk m-1 steps to land on the Mth node (tail of kept segment).
//   - Walk n steps ahead from there to skip N nodes.
//   - Stitch Mth node directly to the node after the N skipped nodes.
// Time: O(N) | Space: O(1)
// ============================================================================
class Solution_1474 {
public:
    ListNode* deleteNodes(ListNode* head, int m, int n) {
        ListNode* curr = head;
        ListNode* lastM = nullptr;

        while (curr != nullptr) {
            int mCount = m;
            int nCount = n;

            // Keep m nodes
            while (curr != nullptr && mCount > 0) {
                lastM = curr;
                curr = curr->next;
                mCount--;
            }

            // Skip n nodes
            while (curr != nullptr && nCount > 0) {
                curr = curr->next;
                nCount--;
            }

            // Stitch kept tail to next kept head
            lastM->next = curr;
        }
        return head;
    }
};

// ============================================================================
// 2. MERGE TWO SORTED LISTS (LeetCode 21)
// Approach:
//   - Use a dummy starter node and a tail pointer to compare and attach smaller
//     nodes iteratively without creating new nodes.
// Time: O(N + M) | Space: O(1)
// ============================================================================
class Solution_21 {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        if (list1 == nullptr) return list2;
        if (list2 == nullptr) return list1;

        ListNode dummy(0);
        ListNode* tail = &dummy;

        while (list1 != nullptr && list2 != nullptr) {
            if (list1->val <= list2->val) {
                tail->next = list1;
                list1 = list1->next;
            } else {
                tail->next = list2;
                list2 = list2->next;
            }
            tail = tail->next;
        }

        if (list1 != nullptr) tail->next = list1;
        else tail->next = list2;

        return dummy.next;
    }
};

// ============================================================================
// 3. PRINT / REMOVE KTH NODE FROM THE END (LeetCode 19)
// Approach:
//   - Count total size (sz) in pass 1.
//   - Walk (sz - k) steps from head to reach the target node (or sz - k - 1
//     to stop right before it for deletion).
// Time: O(N) | Space: O(1)
// ============================================================================
class Solution_19 {
public:
    // Helper: Print kth node from end (1-indexed)
    void printKthFromEnd(ListNode* head, int k) {
        int sz = 0;
        ListNode* temp = head;
        while (temp != nullptr) {
            sz++;
            temp = temp->next;
        }
        if (k > sz || k <= 0) return;

        int steps = sz - k;
        temp = head;
        for (int i = 0; i < steps; i++) {
            temp = temp->next;
        }
        cout << temp->val << endl;
    }

    // LeetCode 19: Remove nth node from end
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        int sz = 0;
        ListNode* temp = head;
        while (temp != nullptr) {
            sz++;
            temp = temp->next;
        }
        if (n == sz) return head->next;

        int steps = sz - n - 1;
        temp = head;
        for (int i = 0; i < steps; i++) {
            temp = temp->next;
        }
        temp->next = temp->next->next;
        return head;
    }
};

// ============================================================================
// 4. INTERSECTION OF TWO LINKED LISTS (LeetCode 160)
// Approach:
//   - Find lengths of both lists (szA, szB).
//   - Advance the longer list's pointer by |szA - szB| steps so both pointers
//     are equidistant from the end, then move together until they meet.
// Time: O(N + M) | Space: O(1)
// ============================================================================
class Solution_160 {
public:
    ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
        int szA = 0, szB = 0;
        ListNode* tempA = headA;
        ListNode* tempB = headB;

        while (tempA != nullptr) {
            szA++;
            tempA = tempA->next;
        }
        while (tempB != nullptr) {
            szB++;
            tempB = tempB->next;
        }

        tempA = headA;
        tempB = headB;

        while (szA > szB) {
            tempA = tempA->next;
            szA--;
        }
        while (szB > szA) {
            tempB = tempB->next;
            szB--;
        }

        while (tempA != tempB) {
            tempA = tempA->next;
            tempB = tempB->next;
        }
        return tempA;
    }
};

// ============================================================================
// 5. ROTATE LIST (LeetCode 61)
// Approach:
//   - Count sz and stop temp at the old tail.
//   - If k % sz == 0, return head immediately. Otherwise reduce k = k % sz.
//   - Walk temp2 to (sz - k)th node (1-indexed), cut temp2->next = nullptr,
//     connect old tail (temp->next = head), and return newHead.
// Time: O(N) | Space: O(1)
// ============================================================================
class Solution_61 {
public:
    ListNode* rotateRight(ListNode* head, int k) {
        if (head == nullptr || head->next == nullptr || k == 0) return head;

        ListNode* temp = head;
        ListNode* temp2 = head;

        int sz = 1;
        while (temp->next != nullptr) {
            temp = temp->next;
            sz++;
        }

        if (k % sz == 0) return head;
        k = k % sz;

        int endkth = sz - k;
        int i = 1;
        while (i < endkth) {
            i++;
            temp2 = temp2->next;
        }

        ListNode* newHead = temp2->next;
        temp2->next = nullptr;
        temp->next = head;
        head = newHead;

        return head;
    }
};

// ============================================================================
// 6. ODD EVEN LINKED LIST (LeetCode 328)
// Approach:
//   - Maintain two alternating chains: odd starting at head, even at head->next.
//   - Save evenHead so we can attach odd->next = evenHead after traversal.
// Time: O(N) | Space: O(1)
// ============================================================================
class Solution_328 {
public:
    ListNode* oddEvenList(ListNode* head) {
        if (head == nullptr || head->next == nullptr) return head;

        ListNode* odd = head;
        ListNode* even = head->next;
        ListNode* evenHead = even;

        while (even != nullptr && even->next != nullptr) {
            odd->next = even->next;
            odd = odd->next;

            even->next = odd->next;
            even = even->next;
        }

        odd->next = evenHead;
        return head;
    }
};

// ============================================================================
// 7. SWAPPING NODES IN A LINKED LIST (LeetCode 1721)
// Approach:
//   - Count sz in pass 1 and capture startkth when sz == k.
//   - Walk (sz - k) steps from head to reach endkth, then swap values.
// Time: O(N) | Space: O(1)
// ============================================================================
class Solution_1721 {
public:
    ListNode* swapNodes(ListNode* head, int k) {
        int sz = 0;
        ListNode* temp = head;
        ListNode* startkth = nullptr;
        ListNode* endkth = head;

        while (temp != nullptr) {
            sz++;
            if (sz == k) {
                startkth = temp;
            }
            temp = temp->next;
        }

        if (k > sz) return head;

        int kend = sz - k;
        int i = 0;
        while (i < kend && endkth != nullptr && endkth->next != nullptr) {
            i++;
            endkth = endkth->next;
        }

        swap(startkth->val, endkth->val);
        return head;
    }
};

// ============================================================================
// 8. BONUS: REVERSE NODES IN K-GROUP (LeetCode 25 - Hard)
// Approach:
//   - Count sz first. Loop while (sz >= k) so leftover nodes stay untouched.
//   - Save tail = curr before reversing k nodes in-place (forw, curr, prev).
//   - Stitch: newHead = prev on first group, else prevTail->next = prev;
//     connect tail->next = curr and advance prevTail = tail, sz -= k.
// Time: O(N) | Space: O(1)
// ============================================================================
class Solution_25 {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode* temp = head;
        int sz = 0;
        while (temp != nullptr) {
            temp = temp->next;
            sz++;
        }

        if (k > sz || k <= 1 || head == nullptr || head->next == nullptr) return head;

        ListNode* newHead = nullptr;
        ListNode* prevTail = nullptr;
        ListNode* curr = head;

        while (sz >= k) {
            ListNode* prev = nullptr;
            ListNode* forw = nullptr;
            int i = 0;
            ListNode* tail = curr;

            while (i < k) {
                i++;
                forw = curr->next;
                curr->next = prev;
                prev = curr;
                curr = forw;
            }

            if (newHead == nullptr) {
                newHead = prev;
            } else {
                prevTail->next = prev;
            }

            tail->next = curr;
            prevTail = tail;
            sz -= k;
        }

        return newHead;
    }
};

int main() {
    cout << "Singly Linked List Assignment Notes Ready!" << endl;
    return 0;
}
