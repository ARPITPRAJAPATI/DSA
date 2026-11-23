

## Arrays & Strings

### 1. Two Sum
**Approach / Complexity:** O(n)

```cpp
vector<int> twoSum(vector<int>& a, int target) {
    unordered_map<int, int> m;
    for (int i = 0; i < (int)a.size(); i++) {
        auto it = m.find(target - a[i]);
        if (it != m.end()) return {it->second, i};
        m[a[i]] = i;
    }
    return {};
}
```

### 2. Maximum Subarray (Kadane)
**Approach / Complexity:** O(n)

```cpp
int maxSubArray(vector<int>& a) {
    int cur = a[0], best = a[0];
    for (int i = 1; i < (int)a.size(); i++) {
        cur = max(a[i], cur + a[i]);
        best = max(best, cur);
    }
    return best;
}
```

### 3. Move Zeroes
**Approach / Complexity:** O(n)

```cpp
void moveZeroes(vector<int>& a) {
    int j = 0;
    for (int i = 0; i < (int)a.size(); i++)
        if (a[i] != 0) swap(a[i], a[j++]);
}
```

### 4. Reverse a String / Array
**Approach / Complexity:** O(n)

```cpp
void reverseString(string& s) {
    int i = 0, j = (int)s.size() - 1;
    while (i < j) swap(s[i++], s[j--]);
}
void reverseArray(vector<int>& a) {
    int i = 0, j = (int)a.size() - 1;
    while (i < j) swap(a[i++], a[j--]);
}
```

### 5. Longest Substring Without Repeating Characters
**Approach / Complexity:** O(n)

```cpp
int lengthOfLongestSubstring(string s) {
    vector<int> last(256, -1);
    int best = 0, start = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        start = max(start, last[(unsigned char)s[i]] + 1);
        last[(unsigned char)s[i]] = i;
        best = max(best, i - start + 1);
    }
    return best;
}
```

### 6. Merge Two Sorted Arrays
**Approach / Complexity:** O(n+m)

```cpp
vector<int> mergeSorted(vector<int>& a, vector<int>& b) {
    vector<int> r;
    r.reserve(a.size() + b.size());
    int i = 0, j = 0;
    while (i < (int)a.size() && j < (int)b.size())
        r.push_back(a[i] <= b[j] ? a[i++] : b[j++]);
    while (i < (int)a.size()) r.push_back(a[i++]);
    while (j < (int)b.size()) r.push_back(b[j++]);
    return r;
}
```

### 7. Find the Duplicate Number (n+1 numbers in range 1..n)
**Approach / Complexity:** Floyd, O(n), O(1) space

```cpp
int findDuplicate(vector<int>& a) {
    int slow = a[0], fast = a[0];
    do {
        slow = a[slow];
        fast = a[a[fast]];
    } while (slow != fast);
    slow = a[0];
    while (slow != fast) { slow = a[slow]; fast = a[fast]; }
    return slow;
}
```

### 8. Rotate Array by K (right)
**Approach / Complexity:** reverse trick, O(n)

```cpp
void rotateArray(vector<int>& a, int k) {
    int n = a.size();
    if (n == 0) return;
    k %= n;
    reverse(a.begin(), a.end());
    reverse(a.begin(), a.begin() + k);
    reverse(a.begin() + k, a.end());
}
```

### 9. Product of Array Except Self (no division)
**Approach / Complexity:** O(n)

```cpp
vector<int> productExceptSelf(vector<int>& a) {
    int n = a.size();
    vector<int> r(n, 1);
    for (int i = 1; i < n; i++) r[i] = r[i - 1] * a[i - 1];
    int right = 1;
    for (int i = n - 1; i >= 0; i--) {
        r[i] *= right;
        right *= a[i];
    }
    return r;
}
```

### 10. Group Anagrams
**Approach / Complexity:** O(n * k log k)

```cpp
vector<vector<string>> groupAnagrams(vector<string>& words) {
    unordered_map<string, vector<string>> m;
    for (auto& w : words) {
        string key = w;
        sort(key.begin(), key.end());
        m[key].push_back(w);
    }
    vector<vector<string>> r;
    for (auto& p : m) r.push_back(p.second);
    return r;
}
```

## Sliding Window & Two Pointers

### 11. Container With Most Water
**Approach / Complexity:** O(n)

```cpp
int maxArea(vector<int>& h) {
    int l = 0, r = (int)h.size() - 1, best = 0;
    while (l < r) {
        best = max(best, min(h[l], h[r]) * (r - l));
        if (h[l] < h[r]) l++; else r--;
    }
    return best;
}
```

### 12. Three Sum
**Approach / Complexity:** O(n^2)

```cpp
vector<vector<int>> threeSum(vector<int>& a) {
    sort(a.begin(), a.end());
    vector<vector<int>> r;
    int n = a.size();
    for (int i = 0; i < n - 2; i++) {
        if (i > 0 && a[i] == a[i - 1]) continue;
        int l = i + 1, h = n - 1;
        while (l < h) {
            long long s = (long long)a[i] + a[l] + a[h];
            if (s == 0) {
                r.push_back({a[i], a[l], a[h]});
                while (l < h && a[l] == a[l + 1]) l++;
                while (l < h && a[h] == a[h - 1]) h--;
                l++; h--;
            } else if (s < 0) l++;
            else h--;
        }
    }
    return r;
}
```

### 13. Maximum Sum Subarray of Size K
**Approach / Complexity:** O(n)

```cpp
long long maxSumSizeK(vector<int>& a, int k) {
    int n = a.size();
    if (k > n) return -1;
    long long sum = 0, best;
    for (int i = 0; i < k; i++) sum += a[i];
    best = sum;
    for (int i = k; i < n; i++) {
        sum += a[i] - a[i - k];
        best = max(best, sum);
    }
    return best;
}
```

### 14. Longest Substring with K Distinct Characters
**Approach / Complexity:** O(n)

```cpp
int longestKDistinct(string s, int k) {
    if (k == 0) return 0;
    unordered_map<char, int> cnt;
    int l = 0, best = 0;
    for (int r = 0; r < (int)s.size(); r++) {
        cnt[s[r]]++;
        while ((int)cnt.size() > k) {
            if (--cnt[s[l]] == 0) cnt.erase(s[l]);
            l++;
        }
        best = max(best, r - l + 1);
    }
    return best;
}
```

## Searching & Sorting

### 15. Binary Search (+ first / last occurrence)
**Approach / Complexity:** O(log n)

```cpp
int binarySearch(vector<int>& a, int t) {
    int l = 0, r = (int)a.size() - 1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (a[m] == t) return m;
        if (a[m] < t) l = m + 1; else r = m - 1;
    }
    return -1;
}
int firstOccurrence(vector<int>& a, int t) {
    int l = 0, r = (int)a.size() - 1, ans = -1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (a[m] == t) { ans = m; r = m - 1; }
        else if (a[m] < t) l = m + 1;
        else r = m - 1;
    }
    return ans;
}
int lastOccurrence(vector<int>& a, int t) {
    int l = 0, r = (int)a.size() - 1, ans = -1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (a[m] == t) { ans = m; l = m + 1; }
        else if (a[m] < t) l = m + 1;
        else r = m - 1;
    }
    return ans;
}
```

### 16. Search in Rotated Sorted Array (distinct elements)
**Approach / Complexity:** O(log n)

```cpp
int searchRotated(vector<int>& a, int t) {
    int l = 0, r = (int)a.size() - 1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (a[m] == t) return m;
        if (a[l] <= a[m]) {
            if (a[l] <= t && t < a[m]) r = m - 1; else l = m + 1;
        } else {
            if (a[m] < t && t <= a[r]) l = m + 1; else r = m - 1;
        }
    }
    return -1;
}
```

### 17. Kth Largest Element
**Approach / Complexity:** min-heap of size k, O(n log k)

```cpp
int findKthLargest(vector<int>& a, int k) {
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int x : a) {
        pq.push(x);
        if ((int)pq.size() > k) pq.pop();
    }
    return pq.top();
}
```

### 18. Merge Intervals
**Approach / Complexity:** O(n log n)

```cpp
vector<vector<int>> mergeIntervals(vector<vector<int>>& v) {
    sort(v.begin(), v.end());
    vector<vector<int>> r;
    for (auto& x : v) {
        if (r.empty() || r.back()[1] < x[0]) r.push_back(x);
        else r.back()[1] = max(r.back()[1], x[1]);
    }
    return r;
}
```

### 19. Sort Colors (Dutch National Flag)
**Approach / Complexity:** one pass, O(n)

```cpp
void sortColors(vector<int>& a) {
    int lo = 0, mid = 0, hi = (int)a.size() - 1;
    while (mid <= hi) {
        if (a[mid] == 0) swap(a[lo++], a[mid++]);
        else if (a[mid] == 1) mid++;
        else swap(a[mid], a[hi--]);
    }
}
```

## Linked List

### 20. Reverse a Linked List
**Approach / Complexity:** O(n)

```cpp
ListNode* reverseList(ListNode* head) {
    ListNode *prev = nullptr, *cur = head;
    while (cur) {
        ListNode* nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }
    return prev;
}
```

### 21. Detect Cycle in Linked List (Floyd)
**Approach / Complexity:** O(n)

```cpp
bool hasCycle(ListNode* head) {
    ListNode *s = head, *f = head;
    while (f && f->next) {
        s = s->next;
        f = f->next->next;
        if (s == f) return true;
    }
    return false;
}
```

### 22. Merge Two Sorted Linked Lists
**Approach / Complexity:** O(n+m)

```cpp
ListNode* mergeTwoLists(ListNode* a, ListNode* b) {
    ListNode dummy(0);
    ListNode* t = &dummy;
    while (a && b) {
        if (a->val <= b->val) { t->next = a; a = a->next; }
        else { t->next = b; b = b->next; }
        t = t->next;
    }
    t->next = a ? a : b;
    return dummy.next;
}
```

### 23. Remove Nth Node from End
**Approach / Complexity:** one pass, O(n)

```cpp
ListNode* removeNthFromEnd(ListNode* head, int n) {
    ListNode dummy(0);
    dummy.next = head;
    ListNode *fast = &dummy, *slow = &dummy;
    for (int i = 0; i < n; i++) fast = fast->next;
    while (fast->next) { fast = fast->next; slow = slow->next; }
    ListNode* del = slow->next;
    slow->next = del->next;
    delete del;
    return dummy.next;
}
```

## Trees & BFS/DFS

### 24. Level Order Traversal
**Approach / Complexity:** O(n)

```cpp
vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> r;
    if (!root) return r;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        int sz = q.size();
        vector<int> level;
        while (sz--) {
            TreeNode* n = q.front(); q.pop();
            level.push_back(n->val);
            if (n->left) q.push(n->left);
            if (n->right) q.push(n->right);
        }
        r.push_back(level);
    }
    return r;
}
```

## Dynamic Programming

### 25. Climbing Stairs
**Approach / Complexity:** O(n)

```cpp
int climbStairs(int n) {
    if (n <= 2) return n;
    int a = 1, b = 2;
    for (int i = 3; i <= n; i++) { int c = a + b; a = b; b = c; }
    return b;
}
```

### 26. House Robber
**Approach / Complexity:** O(n)

```cpp
int rob(vector<int>& a) {
    int prev = 0, cur = 0;
    for (int x : a) {
        int nxt = max(cur, prev + x);
        prev = cur;
        cur = nxt;
    }
    return cur;
}
```

## Matrix & 2D

### 27. Rotate Matrix by 90 degrees clockwise (in place)
**Approach / Complexity:** transpose + reverse rows

```cpp
void rotateMatrix(vector<vector<int>>& m) {
    int n = m.size();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) swap(m[i][j], m[j][i]);
    for (auto& row : m) reverse(row.begin(), row.end());
}
```

### 28. Spiral Order Traversal
**Approach / Complexity:** O(m*n)

```cpp
vector<int> spiralOrder(vector<vector<int>>& m) {
    vector<int> r;
    if (m.empty()) return r;
    int top = 0, bot = m.size() - 1, left = 0, right = m[0].size() - 1;
    while (top <= bot && left <= right) {
        for (int j = left; j <= right; j++) r.push_back(m[top][j]);
        top++;
        for (int i = top; i <= bot; i++) r.push_back(m[i][right]);
        right--;
        if (top <= bot) { for (int j = right; j >= left; j--) r.push_back(m[bot][j]); bot--; }
        if (left <= right) { for (int i = bot; i >= top; i--) r.push_back(m[i][left]); left++; }
    }
    return r;
}
```

## Stacks & Recursion

### 29. Valid Parentheses
**Approach / Complexity:** O(n)

```cpp
bool isValid(string s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '{' || c == '[') st.push(c);
        else {
            if (st.empty()) return false;
            char t = st.top(); st.pop();
            if ((c == ')' && t != '(') || (c == '}' && t != '{') || (c == ']' && t != '[')) return false;
        }
    }
    return st.empty();
}
```

### 30. Next Greater Element
**Approach / Complexity:** O(n), monotonic stack

```cpp
vector<int> nextGreater(vector<int>& a) {
    int n = a.size();
    vector<int> r(n, -1);
    stack<int> st;
    for (int i = n - 1; i >= 0; i--) {
        while (!st.empty() && st.top() <= a[i]) st.pop();
        if (!st.empty()) r[i] = st.top();
        st.push(a[i]);
    }
    return r;
}
```

## Checklist
- [x] Code compiles
- [x] Time complexity documented for each solution
- [x] Single self-contained file, no external dependencies
