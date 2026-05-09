#include <stdio.h>
#include "stdlib.h"
#include "string.h"
#define MinQueueSize 10
#define INF 99999

int size = 0;
typedef struct list* List;
struct list{
    char* nameR;
    int index;
    List Next;
};

typedef struct queue* Queue;  // Pointer to a queue structure
struct queue {
    int Capacity;   // Maximum capacity of the queue
    int Front;      // Index of the front element in the queue
    int Rear;       // Index of the rear element in the queue
    int Size;       // Current number of elements in the queue
    int *Array;     // Dynamic array to hold the queue elements
};
typedef struct dijkstra* Dijkstra;
struct dijkstra{
    int V;
    int known;
    int cost;
    int path;
};

struct dataOfR{
    int index;
    int cost;
};
typedef struct dataOfR DataOfR;
 typedef struct minHeap* Heap;
struct minHeap{
    int size;
    int max_size;
    DataOfR * heapArray;
};

typedef struct bfs* BFS;

struct bfs{
    int V;
    int cost;
    int visited;
    int path;
};


char myDij[20];
char myBFS[20];

List createList();
int isEmpty(List);
void makeEmptyP(List);
void DeleteList(List);
void printMenu();
int sizeOfList(List);
void loadOfFile(int [][size],int,List);
int searchRouter(char*,List);
int searchIndex(char*,List);
void insertList(char *,List);
void printList(List);
char* findChar(int,List);

int IsEmpty(Queue);           // Check if a queue is empty
int IsFull(Queue);            // Check if a queue is full
void MakeEmpty(Queue);        // Empty the queue
Queue CreateQueue(int);       // Create a queue with a given capacity
int Succ(int Value, Queue Q); // Get the next index in a circular queue
void Enqueue(int, Queue);     // Enqueue an element into the queue
int Dequeue(Queue);           // Dequeue an element from the queue
void printQ(Queue);

BFS CreateBFS(int);
void searchBFS(BFS[],Queue,int [][size],int);
void printBFS(BFS[]);
void printPath(BFS [], int,int,List);

Dijkstra CreateDijkstra(int);
void searchDijkstra(Dijkstra[],int [][size],int,List);
void printPathDijkstra(Dijkstra[],int,int,List);

Heap CreateHeap(int);
Heap insertToHeap(int,int,Heap);
void printH(Heap);
DataOfR deleteFromHeap(Heap);
int parent(int pos);//to find the left child for such node in heap
int leftChild(int pos);
int rightChild(int);
int isLeaf(int, Heap);
Heap swap(int , int , Heap);
Heap minHeapify(int , Heap);

void saveToFile(int,int,List,Dijkstra[],BFS[]);
void freeDijkstra(Dijkstra[] , int);
void freeHeap(Heap);
void freeBFS(BFS[] , int);
void freeList(List);
void freeQueue(Queue);

int main(void) {

    List list = createList();
    size = sizeOfList(list);
    printList(list);
    printf("%d\n",size);
    int routers[size][size];
    int stop = 1;
    int choose = 0;
    char nameR[0];
    BFS tabelBFS[size];
    Dijkstra tabelDijkstra[size];
    Queue listOfQueue = CreateQueue(size);
    printQ(listOfQueue);
    for (int i=0;i<size;i++)
        tabelBFS[i] = CreateBFS(i);

    for(int i=0;i<size;i++)
        tabelDijkstra[i] = CreateDijkstra(i);

    int source = -99;
    int destination = -99;
    while(stop) {
        printMenu();  // Print the menu for the user
        printf("Select one of the options :");
        scanf("%d", &choose);  // Get the user's choice
        switch(choose) {
            case 1:
                loadOfFile(routers,size,list);
                break;
            case 2:
                printf("Please Enter a source  raouter :\n");
                scanf("%s",nameR);
                if(!searchRouter(nameR,list))
                    printf("is not found\n");
                else{
                    source = searchIndex(nameR,list);
//                    searchBFS(tabelBFS,listOfQueue,routers,source);
//                    searchDijkstra(tabelDijkstra,routers,source,list);
                }
                break;
            case 3:
                if(source == -99){
                    printf("Please back to option 2\n");
                    break;
                }
                printf("Please Enter a destination raouter :\n");
                scanf("%s",nameR);
                if(!searchRouter(nameR,list))
                    printf("is not found\n");
                else{
                    destination = searchIndex(nameR,list);
                    searchDijkstra(tabelDijkstra,routers,source,list);
                    searchBFS(tabelBFS,listOfQueue,routers,source);
                    if (tabelBFS[destination]->visited) {
                        printf("The shortest Path to router of BFS %s [Cost = %d]: ",findChar(destination,list), tabelBFS[destination]->cost);
                        printPath(tabelBFS, destination,source,list);
                        printf("\n");
                    }
                    if (tabelDijkstra[destination]->known) {
                        printf("The shortest Path to router of DIJ %s [Cost = %d]: ",findChar(destination,list), tabelDijkstra[destination]->cost);
                        printPathDijkstra(tabelDijkstra, source,destination,list);
                        printf("\n");
                    }
                }

                break;
            case 4:
                printf("\nGood Bye Friend....\n");
                saveToFile(source,destination,list,tabelDijkstra,tabelBFS);
                stop = 0;  // Stop the program
                break;
            default:
                printf("Enter a valid Number From The choices\n\n");
                continue;  // Continue if the input is invalid
        }
    }
    freeBFS(tabelBFS,size);
    freeDijkstra(tabelDijkstra,size);
    freeQueue(listOfQueue);
    freeList(list);
    return 0;
}
int sizeOfList(List list){
    FILE* input = fopen("routers.txt","r");
    if(input == NULL){
        printf("The File Can't Be Open..\n");
        return 0;
    }
    else{
        char myString[100];
        char myStr[100][100];
        int i=0;
        int counter = 0;
        while(fgets(myString,100,input) != NULL){
            strcpy(myStr[i++],myString);
            char* b1 = strtok(myString,"-");
            char* b2 = strtok(NULL,"-");
            if(!searchRouter(b1,list)){
                insertList(b1,list);
                counter++;
            }
            if(!searchRouter(b2,list)){
                insertList(b2,list);
                counter++;
            }
        }
        fclose(input);
        return counter;
    }
}
List createList() {

    List P = (List)malloc(sizeof(struct list));  // Allocate memory
    if(P == NULL) {
        printf("Polynomial List can not be defined");
        return NULL;
    } else {
        P->Next = NULL;  // Initialize the next pointer to NULL
        return P;
    }
}


int isEmpty(List P) {
    return P->Next == NULL;  // Return true if the list is empty
}
void makeEmptyP(List P) {
    if (P != NULL)
        DeleteList(P);  // Delete the existing list
    P = createList();  // Create a new empty polynomial
    if (P == NULL)
        printf("Out of memory!\n");
    P->Next = NULL;
}
void DeleteList(List P) {
    List ptr, temp;
    ptr = P->Next;
    P->Next = NULL;
    while (ptr != NULL) {
        temp = ptr->Next;
        free(ptr);  // Free the node memory
        ptr = temp;
    }
}
void printMenu(){
    printf("1. Load routers: loads the file and construct the graph  \n"
           "2. Enter source: read the source router \n"
           "3. Enter destination: print the full route of the shortest path including \n"
           "the total shortest cost for both algorithms (Dijkstra and BFS) \n"
           "4. Exit: prints the information of step 3 to a file called \n"
           "shortest_distance.txt and exits the program\n");
}
void loadOfFile(int router[][size],int Size,List list){
    FILE* input = fopen("routers.txt","r");
    if(input == NULL)
        printf("The File Can't Be Open..\n");
    else{
        for(int i=0;i<size;i++)
            for(int j=0;j<size;j++)
                router[i][j] = -1;
        char myString[100];
        while(fgets(myString,100,input) != NULL){
            char* b1 = strtok(myString,"-");
            char* b2 = strtok(NULL,"-");
            int cost = atoi(strtok(NULL,"-"));
            int index1 = searchIndex(b1,list);
            int index2 = searchIndex(b2,list);
            router[index1][index2] = cost;
            router[index2][index1] = cost;
            printf("[index1] = %d :: [index2] = %d\t",index1,index2);
            printf("%d\n",router[index1][index2]);
        }
        fclose(input);

    }
}
int searchRouter( char* R,List list){
    List ptr = list;
    while(!isEmpty(ptr)){
        ptr = ptr->Next;
        if(!strcasecmp(R,ptr->nameR))
            return 1;
    }
    return 0;
}
void insertList(char *R,List list){

    int count = 0;
    while(!isEmpty(list)) {
        list = list->Next;  // Traverse to the last polynomial node
        count++;
    }
    List element = createList();  // Create a new term
    element->nameR = strdup(R);
    element->index = count;
    element->Next = list->Next;  // Insert the new term at the end
    list->Next = element;  // Update the last node's Next pointer
}
void printList(List list){
    List ptr = list;  // Pointer to the polynomial
    while(!isEmpty(ptr)) {
        ptr = ptr->Next;  // Traverse the polynomial terms
        printf("%s[%d] \t",ptr->nameR,ptr->index);
    }
    printf("\n");
}
int searchIndex(char* R,List list){
    List ptr = list;
    while(!isEmpty(ptr)){
        ptr = ptr->Next;
        if(!strcasecmp(R,ptr->nameR))
            return ptr->index;
    }
    return 0;
}
char* findChar(int index,List list){
    List ptr = list;
    while(!isEmpty(ptr)){
        ptr = ptr->Next;
        if(ptr->index == index)
            return ptr->nameR;
    }
    printf("The char is not found");
    return NULL;
}
int IsEmpty(Queue Q) {
    return Q->Size == 0; // If the size is 0, the queue is empty
}

// Function to check if a queue is full
int IsFull(Queue Q) {
    return Q->Size == Q->Capacity; // Compare size with capacity
}

// Function to make a queue empty
void MakeEmpty(Queue Q) {
    Q->Size = 0;  // Reset the size
    Q->Front = 1; // Set front to 1
    Q->Rear = 0;  // Set rear to 0
}
Queue CreateQueue(int MaxElements) {
    Queue Q;
    if (MaxElements > MinQueueSize) { // Validate size
        printf("You can't work on the Queue.\n");
        return NULL;
    }

    Q = (Queue)malloc(sizeof(struct queue)); // Allocate memory for the queue
    if (Q == NULL)
        printf("Out of space"); // Memory allocation failure

    Q->Array = (int*)malloc(sizeof(int) * MaxElements); // Allocate memory for the array
    if (Q->Array == NULL)
        printf("Out of space"); // Memory allocation failure

    Q->Capacity = MaxElements; // Set capacity
    MakeEmpty(Q); // Initialize as empty
    return Q;
}

// Function to calculate the next position in a circular queue
int Succ(int Value, Queue Q) {
    if (++Value == Q->Capacity) // If value exceeds capacity, wrap around
        Value = 0;
    return Value; // Return the next position
}

// Function to enqueue an element into the queue
void Enqueue(int X, Queue Q) {
    if (IsFull(Q)) { // Check if full
        printf("Full Queue");
    } else {
        Q->Size++; // Increment size
        Q->Rear = Succ(Q->Rear, Q); // Update rear pointer
        Q->Array[Q->Rear] = X; // Add element at the rear
    }
}

// Function to dequeue an element from the queue
int Dequeue(Queue Q) {
    int x = -1;
    if (IsEmpty(Q)) { // Check if empty
        printf("Empty Queue!");
    } else {
        Q->Size--; // Decrement size
        x = Q->Array[Q->Front]; // Retrieve front element
        Q->Front = Succ(Q->Front, Q); // Update front pointer
    }
    return x;
}
void DisposeQueue(Queue Q) {
    if (Q != NULL) {
        free(Q->Array); // Free the array
        free(Q); // Free the queue
    }
}
BFS CreateBFS(int index){
    BFS ptr = (BFS)malloc(sizeof(struct bfs));
    if (!ptr) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    ptr->V = index;         // Vertex ID
    ptr->cost = 0;    // Initialize cost to infinity
    ptr->visited = 0;   // Mark all vertices as unvisited
    ptr->path = -1;     // No parent initially

    return ptr;
}
void printBFS(BFS bfsArray[]) {
    printf("Vertex\tCost\tVisited\tPath\n");
    for (int i = 0; i < size; i++) {
        printf("%d\t%d\t%d\t%d\n",bfsArray[i]->V,bfsArray[i]->cost,bfsArray[i]->visited,bfsArray[i]->path);
    }

}
void searchBFS(BFS tabelBFS[],Queue list,int routers[][size],int src){
    Enqueue(src,list);
    tabelBFS[0]->cost = 0;
    tabelBFS[0]->visited = 1;
    tabelBFS[0]->path = 0;
    while (!IsEmpty(list)){
        int i = Dequeue(list);
        for(int j=0;j<size;j++){
            if(routers[i][j] != -1 && !tabelBFS[j]->visited){
                Enqueue(j,list);
                tabelBFS[j]->cost = tabelBFS[i]->cost + routers[i][j];
                //printf("%d\n",tabelBFS[j]->cost);
                tabelBFS[j]->visited = 1;
                tabelBFS[j]->path = i;
            }
        }
    }
}
void printQ(Queue Q) {
    Queue ptr = Q;
    for (int i = 1; i <= ptr->Rear; i++) {
        printf("%d\t", ptr->Array[i]);
    }
    printf("\n");
}
void printPath(BFS routers[], int index,int src,List list) {
    if (index == src){
        strcat(myBFS,findChar(index,list));
        printf("%s", findChar(index,list));
        return;
    }

    printPath(routers, routers[index]->path,src,list);
    strcat(myBFS,"->");
    strcat(myBFS,findChar(index,list));
    printf("->%s", findChar(index,list));
}
Dijkstra CreateDijkstra(int index){
    Dijkstra ptr = (Dijkstra)malloc(sizeof(struct dijkstra));
    if (!ptr) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    ptr->V = index;         // Vertex ID
    ptr->cost = INF;    // Initialize cost to infinity
    ptr->known = 0;   // Mark all vertices as unvisited
    ptr->path = -1;     // No parent initially

    return ptr;
}
void searchDijkstra(Dijkstra tabelDijkstra[],int routers[][size],int src,List listChar){
    Heap H = CreateHeap(size);
    for(int i=0;i<=H->max_size;i++){
        if(i == src){
            H = insertToHeap(i,0,H);
            tabelDijkstra[i]->known = 0;
            tabelDijkstra[i]->cost = 0;
            tabelDijkstra[i]->path = i;
        }
        else{
            H = insertToHeap(i,INF,H);
        }
    }
    DataOfR temp;
    int ParentCost;
    int newCost;
    int path = 0;
    while(H->size > 0){
        temp = deleteFromHeap(H);
        for(int h = 0; h < size; h++){
            if(tabelDijkstra[h]->V == temp.index && tabelDijkstra[h]->known == 0){
                ParentCost = tabelDijkstra[h]->cost;
                tabelDijkstra[h]->known = 1;
                tabelDijkstra[h]->path = path;
                //insertList(findChar(temp.index,listChar),list);
//                printList(list);
                break;
            }

        }
        for (int i = 0; i < size; i++) {
            if(routers[temp.index][i] != -1 && tabelDijkstra[i]->known == 0){
                newCost = ParentCost + routers[temp.index][i];
                if(newCost < tabelDijkstra[i]->cost && tabelDijkstra[i]->known == 0){
                    tabelDijkstra[i]->cost = newCost;
                    path = temp.index;
                    for(int s=1;s<=H->size;s++){
                        if(H->heapArray[s].index == i){
                            H->heapArray[s].cost = newCost;
                            for(int w = 1; w <= H->size; w++)
                                H = minHeapify(w,H);
                            break;
                        }
                    }
                }
            }
        }
    }
    freeHeap(H);
}
Heap CreateHeap(int maxSize){
    Heap H = (Heap)malloc(sizeof(struct minHeap));
    H->heapArray = (DataOfR *)malloc(sizeof(DataOfR)*(maxSize+1));

    if(H == NULL){
        printf("Out of memory..\n");
        return NULL;
    }
    H->max_size = maxSize+1;
    H->size = 0;
    H->heapArray[0].cost = -1;
    H->heapArray[0].index = 0;


    return H;
}
Heap insertToHeap(int index,int cost,Heap H){
    if(H->size >= H->max_size)
        return H;
    int current = ++H->size;
    H->heapArray[current].index = index;
    H->heapArray[current].cost = cost;
    while(H->heapArray[current].cost < H->heapArray[parent(current)].cost){
        H = swap(current,parent(current),H);
        current = parent(current);
    }
    return H;
}
void printH(Heap H){
    for(int i=0;i<H->size;i++)
        printf("%d\t%d %d\n",H->heapArray[i].index,H->heapArray[i].cost,i);

}
DataOfR deleteFromHeap(Heap H){
    if(H->size == 0){
        printf("The Heap is empty!!\n");

    }
    DataOfR temp ;
    temp.index = H->heapArray[1].index;
    temp.cost = H->heapArray[1].cost;
    int current = 1;
    while(!isLeaf(current,H)){
        if(rightChild(current) <= H->size && leftChild(current) <= H->size){
            if(H->heapArray[leftChild(current)].cost < H->heapArray[rightChild(current)].cost){
                H = swap(current,leftChild(current),H);
                current = leftChild(current);
            }
            else{
                H = swap(current,rightChild(current),H);
                current = rightChild(current);
            }
        }
        else if(leftChild(current) <= H->size){
            H = swap(current,leftChild(current),H);
            current = leftChild(current);
        }
        else{
            H = swap(current,rightChild(current),H);
            current = rightChild(current);
        }
    }
    while(current < H->size){
        H = swap(current,current+1,H);
        current = current + 1;
    }

    H->size--;
    return temp;
}
int parent(int pos){
    return (pos/2);
}

//function to find the left child for such node in heap
int leftChild(int pos){
    return (pos*2);
}

//function to find the right child for such node in heap
int rightChild(int pos){
    return ((pos*2) + 1);
}

//function that return true if the node in heap is leaf or false if not leaf
int isLeaf(int pos, Heap H){
    if(leftChild(pos) <= H->size || rightChild(pos) <= H->size)
        return 0;
    return 1;
}

//function to swap two nodes in the heap
Heap swap(int pos1, int pos2, Heap H){
    DataOfR temp;
    temp.index = H->heapArray[pos1].index;
    temp.cost = H->heapArray[pos1].cost;

    H->heapArray[pos1].cost = H->heapArray[pos2].cost;
    H->heapArray[pos1].index = H->heapArray[pos2].index;

    H->heapArray[pos2].cost = temp.cost;
    H->heapArray[pos2].index = temp.index;


    return H;
}
Heap minHeapify(int pos, Heap H){
    if(!isLeaf(pos,H)){
        if(leftChild(pos) <= H->size && rightChild(pos) <= H->size){
            if(H->heapArray[pos].cost > H->heapArray[leftChild(pos)].cost || H->heapArray[pos].cost > H->heapArray[rightChild(pos)].cost){
                if(H->heapArray[leftChild(pos)].cost < H->heapArray[rightChild(pos)].cost){
                    H = swap(pos,leftChild(pos),H);
                    H = minHeapify(leftChild(pos),H);
                }
                else {
                    H = swap(pos,rightChild(pos),H);
                    H = minHeapify(rightChild(pos),H);
                }
            }
        }
        else if(leftChild(pos) <= H->size && H->heapArray[leftChild(pos)].cost < H->heapArray[pos].cost){
            H = swap(pos,leftChild(pos),H);
            H = minHeapify(leftChild(pos),H);
        }
        else if(rightChild(pos) <= H->size && H->heapArray[rightChild(pos)].cost < H->heapArray[pos].cost){
            H = swap(pos,rightChild(pos),H);
            H = minHeapify(rightChild(pos),H);
        }
    }
    return H;
}
void printPathDijkstra(Dijkstra tabelDijkstra[], int src, int dest, List listChar) {
    // If destination is the same as the source, print the source
    if (dest == src) {
        printf("%d----------",src);
        strcat(myDij, findChar(src, listChar));
        printf("%s", findChar(src, listChar)); // Print the character representation of the source
        return;
    }
    // If there is no path to the destination
    if (tabelDijkstra[dest]->path == INF) {
        printf("No path exists to %s\n", findChar(dest, listChar));
        return;
    }
    // Recursive call to print the previous node in the path
    printPathDijkstra(tabelDijkstra, src, tabelDijkstra[dest]->path, listChar);
    // Print the current node
    strcat(myDij,"->");
    strcat(myDij, findChar(dest, listChar));
    printf(" -> %s", findChar(dest, listChar));
}
void saveToFile(int src,int dest,List list,Dijkstra tabelDijkstra[],BFS tabelBFS[]){

    FILE *file = fopen("shortest_distance.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    fprintf(file, "Resutls :\n");
    fprintf(file, "Source: %s  Destination: %s\n", findChar(src,list), findChar(dest,list));
    fprintf(file,"The shorttest search Dijkstra : %s\n",myDij);
    fprintf(file,"And cost = %d\n",tabelDijkstra[dest]->cost);
    fprintf(file,"The shorttest search BFS : %s\n",myBFS);
    fprintf(file,"And cost = %d\n",tabelBFS[dest]->cost);


    fclose(file);
//    printf("Data saved to shortest_distance.txt.\n");
}
void freeDijkstra(Dijkstra tabelDijkstra[], int size) {
    for (int i = 0; i < size; i++) {
        free(tabelDijkstra[i]); // Free each Dijkstra structure
    }
}
void freeHeap(Heap heap) {
    if (heap != NULL) {
        //free(heap->heapArray); // Free the dynamically allocated heap array
        free(heap);            // Free the heap structure
    }
}
void freeBFS(BFS bfsArray[], int size) {
    for (int i = 0; i < size; i++) {
        free(bfsArray[i]); // Free each BFS structure
    }
}
void freeList(List list) {
    List temp;
    while (list != NULL) {
        temp = list;
        list = list->Next;
        free(temp);        // Free the list node
    }
}
void freeQueue(Queue queue) {
    if (queue != NULL) {
        free(queue->Array); // Free the dynamically allocated array
        free(queue);        // Free the queue structure
    }
}