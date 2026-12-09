#include <iostream>
using namespace std;

struct Step {            // Node structure 
    int stepNo;          // Step number
    Step* up;            // Pointer to the next step
    Step* down;          // Pointer to the previous step

    Step* jumpTarget;    // Step to go if the condition is met (escalator)
    int jumpLength;      // Difference between target and start step values
    int requiredCase;    // The condition required for jumping

    Step(int no)
    {
        stepNo = no;        // When it creates a new step, it assigns it to stepNo.
        up = NULL;
        down = NULL;
        jumpTarget = NULL;
        jumpLength = 0;
        requiredCase = 0;
    }
};

// Global pointers
Step* firstStep = NULL;          // The bottom step of the staircase
Step* lastStep = NULL;           // The top step of the staircase
Step* current = NULL;            // The current step of the user


Step* findStep(int stepNo)          // finding step
{
    for (Step* temp = firstStep; temp != NULL; temp = temp->up)   // It starts from the firstStep and moves upwards step by step
    {
        if (temp->stepNo == stepNo)     // If stepNo is equal, it returns that node.
            return temp;
    }
    return NULL;                     // If not found, it returns NULL
}

void clearStaircase()              // Deletes all existing steps (prevents memory leak)
{
    Step* temp = firstStep;
    while (temp != NULL)
    {
        Step* next = temp->up;
        delete temp;
        temp = next;
    }
    firstStep = NULL;
    lastStep = NULL;
    current = NULL;
}

void createStaircase(int n)        // Nodes are created as many times as the user wants to create steps
{
    clearStaircase();              // If a staircase already exists, it is deleted first

    firstStep = NULL;
    lastStep = NULL;
    current = NULL;

    Step* prev = NULL;

    for (int i = 1; i <= n; i++)
    {
        int no;
        cout << i << ". enter a value for the step: ";
        cin >> no;

        Step* node = new Step(no);    // Gets values from user

        if (firstStep == NULL)
        {
            firstStep = node;
        }

        if (prev != NULL)
        {
            prev->up = node;     // Provided a link to the step above
            node->down = prev;   // A link to the step below is provided
        }

        prev = node;
    }

    lastStep = prev;            // Last created step
    current = firstStep;        // The user starts from the bottom step
}

void insertStep(int afterStepNo, int newStepNo)     // Adding steps
{
    Step* goalStep = findStep(afterStepNo);         // Find the step number entered by the user afterStep and make it the target step
    if (goalStep == NULL)
    {
        cout << "Step " << afterStepNo << " not found. Cannot insert.\n";
        return;
    }

    Step* newNode = new Step(newStepNo);           // A new step is created to be added
    Step* nextNode = goalStep->up;                 // The step above the target step is accepted as the new node

    goalStep->up = newNode;
    newNode->down = goalStep;
    newNode->up = nextNode;

    if (nextNode != NULL)                      // If there is a nextNode, it is added to the middle of the ladder
    {
        nextNode->down = newNode;
    }
    else                                          // If there is no nextNode, the target step is already the top step
    {
        lastStep = newNode;
    }

    cout << "Inserted step " << newStepNo << " after step " << afterStepNo << ".\n";
}

void deleteStep(int stepNo)              // Delete step
{
    Step* node = findStep(stepNo);       // There is a step to delete
    if (node == NULL)
    {
        cout << "Step " << stepNo << " not found. Cannot delete.\n";
        return;
    }

    Step* prev = node->down;         // There is a step below and a step above the node to be deleted
    Step* next = node->up;

    if (prev != NULL)
        prev->up = next;
    else                             // If the deleted digit is the lowest step, the next step becomes the first step
        firstStep = next;

    if (next != NULL)
        next->down = prev;
    else
        lastStep = prev;

    if (current == node)             // If the user is currently in the deleted step, the current step is moved to the previous or next appropriate step so that the user does not experience any problems
    {
        if (next != NULL)
            current = next;
        else
            current = prev;
    }

    // Jumps that target the deleted step are removed so no pointer points to freed memory
    for (Step* temp = firstStep; temp != NULL; temp = temp->up)
    {
        if (temp->jumpTarget == node)
        {
            temp->jumpTarget = NULL;
            temp->jumpLength = 0;
            temp->requiredCase = 0;
        }
    }

    delete node;
    cout << "Deleted step " << stepNo << ".\n";
}

void moveUp()      // +1 progress
{
    if (current != NULL && current->up != NULL)
    {
        current = current->up;
        cout << "Moved up. Current step: " << current->stepNo << "\n";
    }
    else
    {
        cout << "Cannot move up. Already at the top or current is null.\n";
    }
}

void moveDown()     // -1 progress
{
    if (current != NULL && current->down != NULL)
    {
        current = current->down;
        cout << "Moved down. Current step: " << current->stepNo << "\n";
    }
    else
    {
        cout << "Cannot move down. Already at the bottom or current is null.\n";
    }
}

void setJump(int startStepNo, int targetStepNo, int requiredCase)
{
    Step* startStep = findStep(startStepNo);         // Finding the step where the jump will begin
    Step* targetStep = findStep(targetStepNo);       // Finds the target step


    if (startStep == NULL || targetStep == NULL)       // If there is no starting or target step, the process stops
    {
        cout << "Step not found. Cannot set jump.\n";
        return;
    }

    if (startStep == targetStep)           // The starting step and the target step should not be the same
    {
        cout << "Start and target steps cannot be the same.\n";
        return;
    }

    startStep->jumpTarget = targetStep;
    startStep->jumpLength = targetStep->stepNo - startStep->stepNo; // Calculating how many steps to skip
    startStep->requiredCase = requiredCase;

    cout << "Jump created from step " << startStepNo
        << " to step " << targetStepNo
        << " (condition = " << requiredCase << ").\n";
}


bool canJump(Step* step, int userStatu)
{
    if (step == NULL)         // The rule engine checks if there is a step
        return false;

    if (step->jumpTarget == NULL)        // The rule engine checks if there is a target set for this step
        return false;

    if (userStatu < step->requiredCase)     // The rule engine checks whether the user condition is met
        return false;

    return true;         //Jumping is allowed if all conditions are met
}

void tryJump(int userStatu)        // Tries to jump
{
    if (current == NULL)          // Checks if the user is currently in a step
    {
        cout << "Current is null. Cannot jump.\n";
        return;
    }

    if (canJump(current, userStatu))     // The rule engine is called
    {
        cout << "Jump allowed from step " << current->stepNo
            << " to step " << current->jumpTarget->stepNo << ".\n";
        current = current->jumpTarget;      // The user jumps to the target step
        cout << "Current step after jump: " << current->stepNo << "\n";
    }
    else
    {
        cout << "Jump NOT allowed at step " << current->stepNo
            << ". Continue with normal +1 / -1 steps.\n";
    }
}

void traverseFromBottom()       // Prints data from first to last step
{
    cout << "Staircase (bottom to top): ";

    for (Step* temp = firstStep; temp != NULL; temp = temp->up)
    {
        cout << temp->stepNo << " ";
    }

    cout << "\n";
}

void traverseFromTop()          // Prints data from last to first step
{
    cout << "Staircase (top to bottom): ";

    for (Step* temp = lastStep; temp != NULL; temp = temp->down)
    {
        cout << temp->stepNo << " ";
    }

    cout << "\n";
}


void printMenu()
{
    cout << "\n** CSDS MENU **\n";
    cout << "1) Create staircase\n";
    cout << "2) Insert step\n";
    cout << "3) Delete step\n";
    cout << "4) Move up (+1)\n";
    cout << "5) Move down (-1)\n";
    cout << "6) Set jump (from -> to, with condition)\n";
    cout << "7) Try jump (Rule Engine + userStatu)\n";
    cout << "8) Traverse from bottom\n";
    cout << "9) Traverse from top\n";
    cout << "10) Show current step\n";
    cout << "11) Exit the program\n";
    cout << "Please select an action: ";
}

int main()
{
    int selection;
    bool running = true;

    while (running)
    {
        printMenu();
        cin >> selection;

        if (!cin) {
            cout << "Invalid input. Exiting.\n";
            clearStaircase();
            break;
        }

        switch (selection)
        {
        case 1:
        {
            int n;
            cout << "How many steps do you want to create? ";
            cin >> n;
            createStaircase(n);
            cout << "Staircase created with " << n << " steps.\n";
            break;
        }
        case 2:
        {
            int afterNo, newNo;
            cout << "Insert new step after which step value? ";
            cin >> afterNo;
            cout << "New step value: ";
            cin >> newNo;
            insertStep(afterNo, newNo);
            break;
        }
        case 3:
        {
            int deleteNo;
            cout << "Which step value do you want to delete? ";
            cin >> deleteNo;
            deleteStep(deleteNo);
            break;
        }
        case 4:
            moveUp();
            break;
        case 5:
            moveDown();
            break;
        case 6:
        {
            int fromNo, toNo, req;
            cout << "From which step value do you want to define a jump? ";
            cin >> fromNo;
            cout << "Jump target step value: ";
            cin >> toNo;
            cout << "Required condition for this jump: ";
            cin >> req;
            setJump(fromNo, toNo, req);
            break;
        }
        case 7:
        {
            int userStatu;
            cout << "Enter userStatu for jump attempt: ";
            cin >> userStatu;
            tryJump(userStatu);
            break;
        }
        case 8:
            traverseFromBottom();
            break;
        case 9:
            traverseFromTop();
            break;
        case 10:
            if (current != NULL)
                cout << "Current step: " << current->stepNo << "\n";
            else
                cout << "Current is null.\n";
            break;
        case 11:
            cout << "You are leaving the program.Have a good day.\n";
            clearStaircase();
            running = false;
            break;
        default:
            cout << "Invalid selection.\n";
        }
    }

    return 0;
}

