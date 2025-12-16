#include <stdio.h>
#include <stdlib.h>


typedef struct Node {
    int userID;
    struct Node* next;
}Node;

typedef struct Hash {
    int userID;
    struct Node* head; 
}Hash;

int getTableSize(int n) {
    int tableSize = n / 10;
    int IsFound = 0;
    int isPrime, i;
    
    if (tableSize % 2 == 0) tableSize++;
    while (IsFound == 0) {
        isPrime = 1; 
        
        if (tableSize % 3 == 0) isPrime = 0;
        else {
            i = 5;
            while ((i*i) <= tableSize && isPrime == 1) {
                if (tableSize % i == 0 || tableSize % (i + 2) == 0) isPrime = 0; 
                else  i = i + 6;
            }
        }
        if (isPrime == 1) IsFound = 1;
        else tableSize = tableSize + 2; 
    } 
    return tableSize;
}

Hash* createHashTable(int tableSize) {
    Hash* hashTable = (Hash*) malloc(sizeof(Hash) * tableSize);
    int i;
    for(i=0;i<tableSize;i++){
    	hashTable[i].userID = -1; 
        hashTable[i].head = NULL;
	}
    return hashTable;
}

void insertToHashTable(Hash* hashTable, int tableSize, int id, int k) {
    int originalIndex = id % tableSize; 
    int Isplaced = 0;             
    int probeCount = 0;        
    int currentIndex;

    while (probeCount < k && Isplaced == 0) {
        currentIndex = (originalIndex + probeCount) % tableSize;
        
        if (hashTable[currentIndex].userID == -1) {
            hashTable[currentIndex].userID = id;
            Isplaced = 1; 
        } 
        else probeCount++;
    }

    if (Isplaced == 0) {
    	Node* newNode = (Node*) malloc(sizeof(Node));
        newNode->userID = id;
        newNode->next = hashTable[originalIndex].head;
        hashTable[originalIndex].head = newNode;
    }     
}

int searchFromHashTable(Hash* hashTable, int tableSize, int id, int k) {
    int originalIndex = id % tableSize;
    int steps = 0;    
    int Isfound = 0;
    int probeCount = 0;
	int currentIndex;
	Node* current;
	
    while (probeCount < k && Isfound == 0) {
        currentIndex = (originalIndex + probeCount) % tableSize;
        steps++; 

        if (hashTable[currentIndex].userID == id) Isfound = 1;
        else probeCount++;
    }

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

void freeHashTable(Hash* hashTable, int tableSize) {
    int i;
    Node *current, *temp;
    for(i=0;i<tableSize;i++){
    	current = hashTable[i].head;
    	while(current != NULL){
    		temp = current;
    		current = current->next;
    		free(temp);
		}	
	}
	free(hashTable);
}

int main() {
    FILE *fp = fopen("deneme3.txt", "r");
    if (!fp) {
        printf("Cannot open file.\n");
        return 1;
    }
    int n, tableSize, i, id, j, totalSteps, maxStep, step;
	double avgSteps;
    int k[7] = {1, 5, 10, 25, 100, 500, 1000};
    int *stepsTable, *userlist;
    Hash* hashTable;

    fscanf(fp, "%d", &n);
    userlist = (int*) malloc(n*sizeof(int));
    for(i=0;i<n;i++){
    	fscanf(fp,"%d",&id);
    	userlist[i] = id;
	} 
	fclose(fp);

    tableSize = getTableSize(n);
    printf("Hash tablosu boyutu: %d\n", tableSize);
    
    for(j=0;j<7;j++){
    	totalSteps = 0;
    	avgSteps = 0;
    	maxStep = 0;
    	hashTable = createHashTable(tableSize);
		//stepsTable = (int*) malloc(n*sizeof(int));
	
		for(i=0;i<n;i++){
			insertToHashTable(hashTable, tableSize, userlist[i], k[j]);
			system("CLS");
			printf("\nk:%d icin\n-----------\nToplam adim sayisi: %d\nOrtalama adim sayisi: %.2f\nMax adim sayisi: %d\n\n", k[j], totalSteps, avgSteps, maxStep);
    	Node* kb;
    	printf("\nindex\t|dizi\t|linkedlist\n");
    	for(i=0;i<tableSize;i++){
			printf("%d.\t| %d\t| ", i, hashTable[i].userID));
			kb = hashTable[i].head;
			while(ka != NULL){
				printf("%d-> ", ka->userID);
				kb = kb->next;
			}
			printf("\n");
		}
		}
		
		for(i=0;i<n;i++){
			step = searchFromHashTable(hashTable, tableSize, userlist[i], k[j]);
			totalSteps = totalSteps + step;
			if (step > maxStep) maxStep = step;
		}
    	avgSteps = (double) totalSteps / n;
    	
    	
    	printf("\nk:%d icin\n-----------\nToplam adim sayisi: %d\nOrtalama adim sayisi: %.2f\nMax adim sayisi: %d\n\n", k[j], totalSteps, avgSteps, maxStep);
    	Node* ka;
    	printf("\nindex\t|dizi\t|linkedlist\n");
    	for(i=0;i<tableSize;i++){
			printf("%d.\t| %d[%d]\t| ", i, hashTable[i].userID, searchFromHashTable(hashTable, tableSize, hashTable[i].userID, k[j]));
			ka = hashTable[i].head;
			while(ka != NULL){
				printf("%d[%d]-> ", ka->userID, searchFromHashTable(hashTable, tableSize, ka->userID, k[j]));
				ka = ka->next;
			}
			printf("\n");
		}
    	
    	
    	freeHashTable(hashTable, tableSize);
    	//free(stepsTable);
	}
	
	free(userlist);
    
    return 0;
}
