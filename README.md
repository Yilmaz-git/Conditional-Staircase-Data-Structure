# Conditional Staircase Data Structure (CSDS)

MBI203 – Data Structures and Algorithms project (Atatürk University, Computer Engineering, Fall 2025).

CSDS is a doubly linked list shaped like a staircase. The user can always move one step up (+1) or down (-1). Some steps also have a **conditional jump** (like an escalator): a **Rule Engine** checks whether `userStatu >= requiredCase` and, if so, moves the user straight to the target step.

## Node structure

```cpp
struct Step {
    int stepNo;          // step value
    Step* up;            // next step (above)
    Step* down;          // previous step (below)
    Step* jumpTarget;    // escalator target
    int jumpLength;      // target value - start value
    int requiredCase;    // condition needed to jump
};
```

## Operations

| Operation | Description | Complexity |
|---|---|---|
| `createStaircase(n)` | Creates n steps and links them | O(n) |
| `insertStep(after, new)` | Inserts a step after a given step | O(n) (search) + O(1) linking |
| `deleteStep(no)` | Deletes a step and clears jumps that target it | O(n) |
| `moveUp()` / `moveDown()` | +1 / -1 movement | O(1) |
| `setJump(from, to, cond)` | Defines a conditional jump | O(n) (search) |
| `canJump(step, userStatu)` | Rule Engine condition check | O(1) |
| `tryJump(userStatu)` | Jumps if the Rule Engine allows it | O(1) |
| `traverseFromBottom()` / `traverseFromTop()` | Prints the staircase | O(n) |

## How to run

```bash
g++ CSDS.cpp -o csds
./csds
```

## Example

```
1) Create staircase  -> 4 steps: 10 20 30 40
6) Set jump          -> from 10 to 40, condition 5
7) Try jump          -> userStatu = 7  → current step: 40
7) Try jump          -> userStatu = 3  → Jump NOT allowed, continue with +1 / -1
```

The slide presentation is in `CSDS_Presentation.pdf`.

## Author

Zeynep Yılmaz
