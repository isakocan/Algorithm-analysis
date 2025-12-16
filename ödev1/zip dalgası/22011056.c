#include <stdio.h>
#include <stdlib.h>

/*
@brief Node structure for the linked list used in Separate Chaining.
@param userID The unique identifier for the user.
@param next Pointer to the next node in the list.
*/
typedef struct Node {
    int userID;
    struct Node* next;
}Node;

/*
@brief Structure representing a cell in the Hash Table.
@param userID Stores the user ID directly (used for Linear Probing).
@param head Pointer to the head of the linked list (used for Separate Chaining when probing fails).
*/
typedef struct Hash {
    int userID;
    struct Node* head; 
}Hash;

/*
@brief Checks if a given integer is a prime number.
@param num The integer to be checked for primality.
@return Returns 1 if the number is prime, 0 otherwise.
*/
int isPrimeNumber(int num) {
    int i; // Loop index
    if (num < 2) return 0; // Numbers less than 2 are not prime
    if (num == 2 || num == 3) return 1; // 2 and 3 are prime numbers
    if (num % 2 == 0 || num % 3 == 0) return 0; // Eliminate multiples of 2 and 3
    
    i = 5;
    while (i * i <= num) { // check divisors up to square root of num
        if (num % i == 0 || num % (i + 2) == 0) return 0; // Check divisibility by i and i+2
        i = i + 6;
    }
    return 1;
}

/*
@brief Calculates the hash table size by finding the nearest prime number to (n / 10).
@param n The total number of users (input size).
@return Returns the calculated table size which is a prime number.
*/
int getTableSize(int n) {
    int target = n / 10; // The target size is 1/10th of the input size
    int upPrime, downPrime;
    int isFound, tableSize;

    if (target < 2) return 2;
	
	/* Finding the nearest prime number greater than or equal to target */
    tableSize = target;
    isFound = 0;
    while (isFound == 0) {
        if (isPrimeNumber(tableSize) == 1) isFound = 1;
        else tableSize++;
    }
    upPrime = tableSize;
	
	/* Finding the nearest prime number smaller than or equal to target */
    tableSize = target;
    isFound = 0;
    while (isFound == 0 && tableSize >= 2) {
        if (isPrimeNumber(tableSize) == 1) isFound = 1;
        else tableSize--;
    }
    downPrime = tableSize;

    if (downPrime < 2) return upPrime;
    
    if ((upPrime - target) <= (target - downPrime)) return upPrime;
    else return downPrime;
}

/*
@brief Allocates memory for the hash table and initializes all cells.
@param tableSize The size of the hash table to be created.
@return Returns a pointer to the newly created Hash table.
*/
Hash* createHashTable(int tableSize) {
    Hash* hashTable = (Hash*) malloc(sizeof(Hash) * tableSize);
    int i;
    for(i=0;i<tableSize;i++){
    	hashTable[i].userID = -1; 
        hashTable[i].head = NULL;
	}
    return hashTable;
}

/*
@brief Inserts a user ID into the hash table using a hybrid approach (Linear Probing + Separate Chaining).
@param hashTable Pointer to the hash table where the ID will be inserted.
@param tableSize The total size of the hash table (used for modulo operation).
@param id The unique user ID to be inserted.
@param k The maximum number of steps allowed for Linear Probing before switching to Chaining.
@return
*/
void insertToHashTable(Hash* hashTable, int tableSize, int id, int k) {
    int originalIndex = id % tableSize; // The primary hash index
    int Isplaced = 0;             
    int probeCount = 0;        
    int currentIndex;
	
	/* Phase 1: Try Linear Probing up to 'k' times */
    while (probeCount < k && Isplaced == 0) {
        currentIndex = (originalIndex + probeCount) % tableSize;
        
        if (hashTable[currentIndex].userID == -1) {
            hashTable[currentIndex].userID = id;
            Isplaced = 1; 
        } 
        else probeCount++;
    }
	
	/* Phase 2: If not placed after 'k' attempts, use Separate Chaining at the original index */
    if (Isplaced == 0) {
    	Node* newNode = (Node*) malloc(sizeof(Node));
        newNode->userID = id;
        newNode->next = hashTable[originalIndex].head;
        hashTable[originalIndex].head = newNode;
    }     
}

/*
@brief Searches for a user ID in the hash table and counts the number of steps (probes) taken.
@param hashTable Pointer to the hash table.
@param tableSize The size of the hash table.
@param id The user ID to search for.
@param k The maximum number of steps allowed for Linear Probing.
@return Returns the total number of steps/probes taken to find the ID.
*/
int searchFromHashTable(Hash* hashTable, int tableSize, int id, int k) {
    int originalIndex = id % tableSize;
    int steps = 0;    
    int Isfound = 0;
    int probeCount = 0;
	int currentIndex;
	Node* current;
	
	/* Phase 1: Search in Linear Probing area */
    while (probeCount < k && Isfound == 0) {
        currentIndex = (originalIndex + probeCount) % tableSize;
        steps++; 

        if (hashTable[currentIndex].userID == id) Isfound = 1;
        else probeCount++;
    }
	
	/* Phase 2: Search in Linked List (Separate Chaining) if not found yet */
    if (Isfound == 0) {
        current = hashTable[originalIndex].head;
        while (current != NULL && Isfound == 0) {
            steps++; 
            if (current->userID == id) Isfound = 1;
            else current = current->next;
        }
    }

    return steps;
}

/*
@brief Frees the memory allocated for the hash table and its linked lists.
@param hashTable Pointer to the hash table to be freed.
@param tableSize The size of the hash table.
@return
*/
void freeHashTable(Hash* hashTable, int tableSize) {
    int i;
    Node *current, *temp;
    for(i=0;i<tableSize;i++){
    	current = hashTable[i].head;
    	while(current != NULL){
    		temp = current;
    		current = current->next;
    		free(temp); // Free the linked list if it exists
		}	
	}
	free(hashTable); // Free the main table array
}

int main() {
	int choice = 0;
	char* filename;
	/* File selection based on user input */
	printf("Dosyayi seciniz:\n1. ID-1_5M.txt\n2. ID-3M.txt\nSeciminiz: ");
	scanf("%d", &choice);
	if(choice == 1) filename = "ID-1_5M.txt";
	else filename = "ID-3M.txt";
	
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Cannot open file.\n");
        return 1;
    }
    int n, tableSize, i, id, j, maxStep, k;
    long long totalSteps;
	float avgStep;
    int *stepsTable, *userlist;
    Hash* hashTable;
	
	/* Reading the number of elements (N) from the file */
	// Reading all user IDs into an array first
    fscanf(fp, "%d", &n);
    userlist = (int*) malloc(n*sizeof(int));
    for(i=0;i<n;i++){
    	fscanf(fp,"%d",&id);
    	userlist[i] = id;
	} 
	fclose(fp);
	
	/* Getting the K parameter from the user */
	printf("k degerini giriniz: ");
    scanf("%d", &k);
	
	/* Setting up the Hash Table */
    tableSize = getTableSize(n);
    printf("Kullanici (id) sayisi: %d\nHash tablosu boyutu: %d\n", n, tableSize);
    
    totalSteps = 0;
    avgStep = 0;
    maxStep = 0;
    hashTable = createHashTable(tableSize);
	stepsTable = (int*) malloc(n*sizeof(int));
	
	/* Inserting all users into the Hash Table */
	for(i=0;i<n;i++){
		insertToHashTable(hashTable, tableSize, userlist[i], k);
	}
	
	/* Searching for all users and recording performance metrics */
	for(i=0;i<n;i++){
		stepsTable[i] = searchFromHashTable(hashTable, tableSize, userlist[i], k);
	}
	
	/* Calculating statistics */
	for(i=0;i<n;i++){
		totalSteps += stepsTable[i];
		if(stepsTable[i] > maxStep) maxStep = stepsTable[i];
	}
    avgStep = (float) totalSteps / n;
    
    printf("\nOrtalama adim sayisi: %.4f\nMax adim sayisi: %d\n\n", avgStep, maxStep);
    
    /* Cleaning up memory */
    freeHashTable(hashTable, tableSize);
    free(stepsTable);
	free(userlist);
    
    return 0;
}
