# Wet HW1: AVL vs k-AVL (roadmap, no solutions)

Spec: `spec/wet-hw1.pdf` (9 pages). **Not submitted for a grade**, but the midterm and final will ask about it.
Rules: C++, raw pointers between nodes, no std library except `std::unique_ptr` (and `<chrono>` for timing).
Course material: AVL in **Lecture 4** and **Tutorial 5** (also Tutorial 6, Lecture 14 review).

## What the assignment has (4 parts)

| Part | What you do | Exam weight (my guess) |
|---|---|---|
| A | Your own `AVLTree` + an "AutoFleet" registry (plate -> status), counters, timers, small browser UI | High: rotations, heights, which case (LL/LR/RL/RR) |
| B | Generalize to k-AVL (balance allowed up to k) + **prove k-AVL height is O(log n)** | Very high: the proof is "midterm prep" |
| C | 4 experiments, AVL (k=1) vs 4-AVL, N >= 10,000 | Medium: interpreting the trade-off |
| D | Simulate expensive writes (3x) and expensive rotations (10x), plus a "lazy height" variant | Medium: reasoning about cost models |

## Suggested order (one step at a time)

1. **Theory warm-up (paper, no code).** Do Part A's tests by hand first:
   insert 50, 20, 80, 10, 30, then 35, then 90, then remove 10. Write the heights and balance factors after each step.
2. **Node + tree skeleton.** Decide the node fields. Height convention: empty = -1, leaf = 0.
3. **INSERT / FIND / UPDATE_STATUS** with BST logic, then add height updates, then rotations.
4. **REMOVE** (the hardest part: the 3 deletion cases + rebalancing all the way up).
5. **Counters** (nodes visited, rotations, pointer changes, height updates, heights) and timers.
6. **Command-file runner + JSON output** (CLI is simpler than an HTTP server).
7. **Browser dashboard** (AI help is explicitly allowed here; it's not the course content).
8. **Part B:** change the "|BF| > 1" check to "|BF| > k". Then the **proof**.
9. **Part C experiments** and the analysis questions.
10. **Part D** variants.

## Questions to think about before each step (answer them yourself first)

### Step 1 (Part A tests)
- After inserting 50, 20, 80, 10, 30: what is each node's height? Why are there no rotations?
- Inserting 35: walk up from 35. Which is the **first** node with |BF| = 2? Is the path from it "left-left" or "left-right"?
- REMOVE 10: which subtree gets shorter? Why can a removal from the *shorter* side unbalance the root?
- How many pointer changes does one single rotation make? (Count carefully: child pointers, parent pointers, root pointer.)

### Step 3-4 (implementation)
- When you go back up after an insertion, when can you **stop**? (Lecture 4: at most one rotation in insert.)
- Why can removal need a rotation at **every** level?
- In which deletion case do you need the successor, and how does it affect "Ordinary Pointer Changes"?

### Part B (k-AVL)
- With k = 1, does your rule give exactly the AVL rule?
- Proof idea: in the lecture you defined n(h) = min number of nodes in an AVL tree of height h. What recurrence do you get when the allowed difference is k instead of 1?
- From that recurrence, how do you show n(h) >= c^h for some constant c > 1 (depending on k)? Then why does that give h = O(log n)?

### Part C (predict before you measure!)
- Case 1 (ascending inserts): which tree rotates more? Which one has a longer right spine?
- Case 2 (mostly FIND): which tree should win, and why?
- Case 3 (churn): does k = 4 avoid rotations when the same 4 keys come and go?

### Part D
- If writes cost 3x reads, which tree benefits: the one that rotates more, or the one that searches more?
- Lazy heights: if stored heights can be off by 1, can the real imbalance be bigger than k? By how much?

## Progress
- [x] Spec uploaded and read
- [ ] Step 1: hand-simulate Part A tests
