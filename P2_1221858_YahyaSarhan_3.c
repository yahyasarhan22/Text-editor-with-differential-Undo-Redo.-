// NAME: Yahya sarhan                     ID: 1221858                              SEC:3
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define Max_Size 1000 // Max size for array
//
typedef struct node *Undo;
typedef struct node *Redo;
typedef struct node1 *Add;
//

//
void pop(Undo s);
Add creatQueue();
void makeEmpty_Queue(Add q);
void makeEmpty_Stack(Undo s);
void DeQueue(Add q);
//

struct node // for Undo and Redo(Stack)
{
    Undo next;
    char add_str[100];
    int index;
    char status[10];
};

struct node1 // for Add (Queue)
{
    Add next;
    Add rear;
    char add_str[100];
};
// function to print options
void Display()
{
    printf("1. Load the input file which contains the initial text.\n");
    printf("2. Print the loaded text.\n");
    printf("3. Insert strings to the text.\n");
    printf("4. Remove strings from the text.\n");
    printf("5. Perform Undo operation.\n");
    printf("6. Perform Redo operation.\n");
    printf("7. Print the Undo Stack and the Redo stack\n");
    printf("8. Save the updated text to the output file. \n");
    printf("9. Exit\n");
}

void DisposeStack(Redo stack)
{

    Redo ptr;
    ptr = stack;
    while (ptr->next != NULL)
    {
        pop(ptr);
        ptr = stack;
    }
}

void Load_File(char *arr)
{
    FILE *input;
    input = fopen("input.txt", "r");
    if (input == NULL)
    {
        printf("Failed to open file. This File does not exist.\n");
    }
    else
    {
        fgets(arr, Max_Size, input);
    }
    fclose(input);
}
int isEmpty_Queue(Add q) // check if the Queua is empty or not
{
    return (q->next == NULL);
}
Add creatQueue() // creat Queue
{
    Add q;
    q = (Add)malloc(sizeof(struct node1));
    if (q == NULL)
    {
        printf("Out Of Meomry.\n");
    }
    q->rear = q; //
    q->next = NULL;
    makeEmpty_Queue(q);
    return q;
}
void makeEmpty_Queue(Add q) // make the Queue empty but the head stil
{
    if (q == NULL)
    {
        printf("The Queue is empty.\n");
        exit(1);
    }
    else
        while (!isEmpty_Queue(q))
        {
            DeQueue(q);
        }
}
void DeQueue(Add q) // remove the element from Front/Head (FIFO => first in first out)
{
    Add firstCell;
    if (isEmpty_Queue(q))
    {
        printf("Empty Queue.\n");
        return;
    }
    else
    {
        firstCell = q->next;
        q->next = q->next->next;
        free(firstCell);
    }
}
void EnQueue(char *x, Add q) // Insert the element at Rear(Insert last)
{
    Add temp;
    temp = (Add)malloc(sizeof(struct node1));
    if (temp == NULL)
    {
        printf("Out Of Memory.\n");
        exit(0);
    }
    else
    {
        strncpy(temp->add_str, x, sizeof(temp->add_str));
        if (q->next == NULL)
        {
            temp->next = NULL;
            q->next = temp;
            q->rear = temp;
        }
        else
        {
            temp->next = NULL;
            q->rear->next = temp;
            q->rear = temp;
        }
    }
}
int isEmpty_Stack(Undo s) // check if the stack is empty or not
{
    return (s->next == NULL);
}
Undo creatStack() // creat stack
{
    Undo s;
    s = (Undo)malloc(sizeof(struct node));
    if (s == NULL)
    {
        printf("Out Of Meomry.\n");
    }
    s->next = NULL;
    makeEmpty_Stack(s);
    return s;
}
void makeEmpty_Stack(Undo s) // make the stack empty but the head stil
{
    if (s == NULL)
    {
        printf("The stack is empty.\n");
        exit(1);
    }
    else
        while (!isEmpty_Stack(s))
        {
            pop(s);
        }
}
void pop(Undo s) // remove the element in the top(i delete the first node cuz i Insert first)
{                //(FILO =>first in last out)
    Undo firstCell;
    if (isEmpty_Stack(s))
    {
        printf("Empty Stack.\n");
        return;
    }
    else
    {
        firstCell = s->next;
        s->next = s->next->next;
        free(firstCell);
    }
}
void push(char *x, Undo s, char *Operation, int Index) // Insert the element at top(Insert first)
{
    Undo temp;
    temp = (Undo)malloc(sizeof(struct node));
    if (temp == NULL)
    {
        printf("Out Of Memory.\n");
        exit(0);
    }
    else
    {
        temp->index = Index;
        strncpy(temp->status, Operation, sizeof(temp->status));
        strncpy(temp->add_str, x, sizeof(temp->add_str));
        temp->next = s->next;
        s->next = temp;
    }
}
void Insert_Last(char *inser, char *arr, Add q, Undo S)
{
    char *x = strtok(inser, " ");
    while (x != NULL)
    {
        EnQueue(x, q);
        x = strtok(NULL, " ");
    }
    Add ptr = q->next;
    Add temp;
    while (ptr != NULL)
    {
        if (strcmp(ptr->add_str, " ") != 0) // dont push the space into Undo stack
        {
            strcat(ptr->add_str, " ");
            push(ptr->add_str, S, "Insert", -1); // push to Undo stack
        }
        size_t availableSpace = Max_Size - strlen(arr) - 1;
        if (availableSpace >= strlen(ptr->add_str)) // Add to origanl Array
        {
            strcat(arr, ptr->add_str); // Insert last to array
        }
        else
        {
            printf("Not Enough Space.\n");
            return;
        }
        q->next = ptr->next; // DeQueue
        temp = ptr;          // DeQueue
        ptr = ptr->next;     // DeQueue
        free(temp);          // DeQueue
    }
}
void Insert(char *inser, int pos, char *arr, Add q, Undo S)
{
    char *x = strtok(inser, " "); // EnQueue to Queue(بقطع الكلمات وبحطها في الكيو)
    int lastWord = 0;             // Flag to track if it's the last word
    while (x != NULL)
    {
        EnQueue(x, q);
        x = strtok(NULL, " ");
        if (x == NULL)
        {
            lastWord = 1; // Marking it as the last word
        }
        if (lastWord == 0)
        {
            EnQueue(" ", q); // add space after each word except the last one
        }
    }
    Add ptr = q->next;
    while (ptr != NULL)
    {
        // Calculate length of inserted string
        int insertLen = 0;
        insertLen = strlen(ptr->add_str);
        // Calculate total length of main array
        int len = strlen(arr);
        if (pos < 0 || pos > len)
        {
            printf("Invalid position.\n");
            return;
        }
        // Shift characters to the right to make space for the inserted string
        for (int i = len; i >= pos; i--)
        {
            arr[i + insertLen] = arr[i];
        }
        // Copy the inserted string into the position
        for (int i = 0; i < insertLen; i++)
        {
            arr[pos + i] = ptr->add_str[i];
        }
        if (strcmp(ptr->add_str, " ") != 0) // dont push the space into Undo stack
        {
            push(ptr->add_str, S, "Insert", pos); // push to Undo stack
        }
        pos += insertLen; // update the position
        DeQueue(q);
        ptr = q->next;
    }
}

void Remove_string(char *inser, char *arr, Undo S)
{
    char *z = strstr(arr, inser);
    if (z != '\0')
    {
        int length_new_string = strlen(inser);
        int pos = strlen(arr) - strlen(z); // calculate the index
        push(inser, S, "remove", pos);
        for (size_t i = pos; i < strlen(arr); i++)
        {
            arr[i] = arr[i + length_new_string];
        }
        printf("%s\n", arr);
    }
    else
    {
        printf("the string does not exist.\n");
        return;
    }
}
void Perform_Undo(Undo S, Redo S2, char *arr)
{
    if (S->next != NULL)
    {
        push(S->next->add_str, S2, S->next->status, S->next->index);
        if (strcmp(S->next->status, "Insert") == 0) // if true i will delete
        {
            char *z = strstr(arr, S->next->add_str);
            if (z != NULL)
            {
                int length_new_string = strlen(S->next->add_str);
                int pos = strlen(arr) - strlen(z);
                for (size_t i = pos; i < strlen(arr); i++)
                {
                    arr[i] = arr[i + length_new_string];
                }
            }
            else
            {
                printf("the string does not exist.\n");
                return;
            }
        }
        // S->next->status == delete
        else
        {
            // i will add
            // Calculate length of inserted string
            size_t insertLen = strlen(S->next->add_str);
            int len = strlen(arr);
            if (S->next->index < 0 || S->next->index > len)
            {
                printf("Invalid position.\n");
                return;
            }
            // Shift characters to the right to make space for the inserted string
            for (int i = len; i >= S->next->index; i--)
            {
                arr[i + insertLen] = arr[i];
            }
            // Copy the inserted string into the position
            for (size_t i = 0; i < insertLen; i++)
            {
                arr[(S->next->index) + i] = S->next->add_str[i];
            }
        }
        pop(S);
    }
    else
    {
        printf("The Undo Stack is empty.\n");
        return;
    }
}

void Perform_Redo(Undo S, Redo S2, char *arr, Add q)
{
    if (S2->next != NULL)
    {
        if (strcmp(S2->next->status, "Insert") == 0) // if true i will insert
        {
            size_t insertLen = strlen(S2->next->add_str);
            int len = strlen(arr);
            if (S2->next->index == -1) // to insert last
            {
                Insert_Last(S2->next->add_str, arr, q, S);
            }
            else if (S2->next->index < 0 || S2->next->index > len)
            {
                printf("Invalid position.\n");
                return;
            }
            else
            {
                push(S2->next->add_str, S, S2->next->status, S2->next->index);
                // Shift characters to the right to make space for the inserted string
                for (int i = len; i >= S2->next->index; i--)
                {
                    arr[i + insertLen] = arr[i];
                }
                // Copy the inserted string into the position
                for (size_t i = 0; i < insertLen; i++)
                {
                    arr[(S2->next->index) + i] = S2->next->add_str[i];
                }
            }
        }
        else
        {
            push(S2->next->add_str, S, S2->next->status, S2->next->index);
            char *z = strstr(arr, S2->next->add_str);
            if (z != NULL)
            {
                int length_new_string = strlen(S2->next->add_str);
                int pos = strlen(arr) - strlen(z);
                for (size_t i = pos; i < strlen(arr); i++)
                {
                    arr[i] = arr[i + length_new_string];
                }
            }
            else
            {
                printf("the string does not exist.\n");
                return;
            }
        }
        pop(S2);
    }
    else
    {
        printf("The Redo Stack is empty.\n");
        return;
    }
}

void Print_Undo_Redo(Undo S, Redo S2)
{
    Undo new_S = creatStack();
    Undo top = S;
    printf("The Undo Stack:\n");
    while (top->next != NULL)
    // print the Undo stack and push to new undo stack
    {
        printf("%s\t\t|\t\t%s\t\t|\t\t%d\n", top->next->add_str, top->next->status, top->next->index);
        push(top->next->add_str, new_S, top->next->status, top->next->index);
        pop(S);
    }
    printf("\n\n");
    // push to orginal stack after i make it empty
    Undo new_top = new_S;
    while (new_top->next != NULL)
    {
        push(new_top->next->add_str, S, new_top->next->status, new_top->next->index);
        pop(new_S);
    }
    printf("The Redo Stack:\n");
    Redo new_S2 = creatStack();
    Undo top_S2 = S2;
    while (top_S2->next != NULL)
    // print the Redo stack and push to new undo stack
    {
        printf("%s\t\t|\t\t%s\t\t|\t\t%d\n", top_S2->next->add_str, top_S2->next->status, top_S2->next->index);
        push(top_S2->next->add_str, new_S2, top_S2->next->status, top_S2->next->index);
        pop(S2);
    }
    // push to orginal stack after i make it empty
    Undo new_top_S2 = new_S2;
    while (new_top_S2->next != NULL)
    {
        push(new_top_S2->next->add_str, S2, new_top_S2->next->status, new_top_S2->next->index);
        pop(new_S2);
    }
}
void save_output(char *arr)
{
    FILE *file_pointer;
    file_pointer = fopen("output.txt", "w"); // open file on reading mode
    if (file_pointer == NULL)
    {
        printf("Unable to open file.\n");
        return;
    }
    else
    {
        fprintf(file_pointer, "%s", arr);
        printf("The process of saving the text was completed successfully.\n");
    }
    fclose(file_pointer);
}
int main()
{
    int op = 0, last = 1, pos = -1;
    char inser[1000];          // for scan from user
    char arr[Max_Size];        // array to be edited
    char print_load[Max_Size]; // array just to print in case 2
    Add q = creatQueue();      // Queue
    Undo S = creatStack();     // Undo
    Redo S2 = creatStack();    // Redo
    int loaded = 0;            // flag to load file
    do
    {
        printf("please enter any opretaion.\n\n");
        Display();
        scanf("%d", &op);
        switch (op)
        {
        case 1:
            Load_File(arr);        // to main array edit it
            Load_File(print_load); // just to print loaded file
            loaded = 1;
            printf("The load are done.\n");
            break;
        case 2:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            printf("%s\n", print_load);
            // printf("%s\n",arr);
            break;
        case 3:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            if (S2->next != NULL)
                DisposeStack(S2);
            printf("Do you want to Insert Last??\n");
            printf("1- yes\n2- no\n");
            scanf("%d", &last);
            if (last == 1) // Insert last
            {
                printf("Enter the String do you want to Insert Last :");
                getchar();
                fgets(inser, Max_Size, stdin);
                inser[strlen(inser) - 1] = '\0';
                Insert_Last(inser, arr, q, S);
                printf("%s\n", arr);
            }
            else // Insert after position
            {
                printf("Enter the String do you want to Insert and the position.\n");
                getchar();
                fgets(inser, Max_Size, stdin);
                inser[strlen(inser) - 1] = '\0';
                scanf("%d", &pos);
                Insert(inser, pos, arr, q, S);
                printf("%s\n", arr);
            }
            break;
        case 4:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            printf("Enter the String do you want to delete it.\n");
            getchar();
            fgets(inser, Max_Size, stdin);
            inser[strlen(inser) - 1] = '\0';
            Remove_string(inser, arr, S);
            break;
        case 5:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            Perform_Undo(S, S2, arr);
            printf("\n%s\n", arr);
            break;
        case 6:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            Perform_Redo(S, S2, arr, q);
            printf("\n%s\n", arr);
            break;
        case 7:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            Print_Undo_Redo(S, S2);
            break;
        case 8:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            save_output(arr);
            break;
        case 9:
            printf("good bye.\n");
            return 0;
            break;
        default:
            printf("the opertion invalid ,try again.\n");
            break;
        }
    } while (op != 9);
    return 0;
}
