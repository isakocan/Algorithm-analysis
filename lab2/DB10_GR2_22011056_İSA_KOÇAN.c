#include <stdio.h>
#include <stdlib.h>
/*
Cevap Yükleme Formu - Response Upload Form: https://forms.gle/RQU8E7CNHuQ3ZXyx9

Dinamik programlama ile cozulmus 0-1 Knapscak probleminin sonuc P[i][w] matrisi 
(i itemleri ve w weightleri gosterirken i. esya ve w agirligi icin P matrisi  kazanci gostermektedir.), 
n item icin values[N], weights[N] dizileri ve sirt cantasinin en fazla tasiyabildigi W agirligi giris bilgisi olarak verildiginde  
hangi esyalarin alindigini bulan algoritmayi tasarlayarak, alinan esyalari selectedItems dizisinde 1 olarak isaretletin. 

Verdigimiz ornek size temsil olmasi icin verilmistir, gercek test ortaminda bu degerler degisecektir. Bu yuzden COZUMUNUZDE SABIT SAYI KULLANMAYINIZ.

0-1 Knapsack Rekurans Bagintisi:
P[i,w] = {
        P[0,j] = 0, P[i,0] = 0 if i=0, j=0
        P[i-1,w]    if wi > w
        max{Vi + P[i-1,w-wi], P[i-1,w]} otherwise
        }

Ornek:
input.txt:
4 //n esya
5 //W kapasite
2 1 3 2 //agirliklar
12 10 20 15 //degerler
0 0 0 0 0 0 //P sonuc matrisi
0 0 12 12 12 12
0 10 12 22 22 22
0 10 12 22 30 32
0 10 15 25 30 37

Cikti: 
Max Profit: 37
Selected Items: 1 2 4


NOT: DOSYADAN OKUMA ISLEMI VE MAIN FONKSIYONU SIZE HAZIR OLARAK VERILMISTIR. SIZDEN SADECE findSelectedItems FONKSIYONUNU YAZMANIZ BEKLENMEKTEDIR. DIGER FONKSIYONLARA DOKUNMAYIN.
*/
/*
Given the result matrix P[i][w] of the 0-1 Knapsack problem solved with dynamic programming 
(where i represents the item and w represents the weight, and P[i][w] shows the profit for the i-th item and weight w), 
the arrays values[N] and weights[N] for n items, and the maximum weight W the knapsack can carry as input, 
design an algorithm to find which items were selected and change the index of in selectedItems array to 1.

The test file given is an example and will be changed in the evaluation test. So, DO NOT USE CONSTANT VALUES IN YOUR SOLUTION.

0-1 Knapsack Recurrence Relation:
P[i,w] = {
        P[0,j] = 0, P[i,0] = 0  if i=0, j=0
        P[i-1,w]    if wi > w
        max{Vi + P[i-1,w-wi], P[i-1,w]}  otherwise
        }

Example:
input.txt:
4 //n items
5 //W capacity
2 1 3 2 //weights
12 10 20 15 //values
     0  1   2   3   4   5
0 :  0  0   0   0   0   0   //P result matrix
12:  0  0   12  12  12  12
10:  0  10  12  22  22  22
20:  0  10  12  22  30  32
15:  0  10  15  25  30  37              

Output:
Max Profit: 37 
Selected Items: 1 2 4

NOTE: THE FILE READING OPERATION AND MAIN FUNCTION ARE PROVIDED. 
YOU ARE ONLY EXPECTED TO WRITE THE findSelectedItems FUNCTION. 
DO NOT MODIFY OTHER FUNCTIONS.
*/



/*
@brief function that finds the selected items from a result matrix P

@param n number of items
@param w weight capacity
@param weights weights of items
@param values values of items
@param P result matrix from dynamic programming algorithm

@return an array where selected items are one, and not selected items are zero at index of the item number

*/

int* findSelectedItems(int n, int W, int *weights, int *values, int **P) {
    int i;
    int *selectedItems=(int*) malloc ((n+1)*sizeof(int));
    for(i=0;i<=n;i++){
    	selectedItems[i]=0;
	}
	//------------------------------- Cozumunuz ------------------------------- Solution ------------------------------- //
	int wi, vi, j;
	i = n;
	j = W;
	
	while(i>0 && j>0){
		wi = weights[i-1];
		vi = values[i-1];
		
		if( (vi + P[i-1][j-wi]) > P[i-1][j]){
			selectedItems[i-1] = vi;
			i = i-1;
			j = j-wi;
		}
		
		else{
			i = i-1;
		}
	
	}
	
	
	
	
	//------------------------------- Cozumunuz ------------------------------- Solution ------------------------------- //
	return selectedItems;
}

//------------------------------- BURADAN SONRASINI DEGISTIRMEYINIZ ------------------------------- DO NOT CHANGE AFTER HERE ------------------------------- //

int main() {
    FILE *fp = fopen("input.txt", "r");
    int i,w;
    if (!fp) {
        printf("Cannot open file.\n");
        return 1;
    }

    int n, W;
    fscanf(fp, "%d %d", &n, &W);

    int *weights = (int *)malloc(n * sizeof(int));
    int *values  = (int *)malloc(n * sizeof(int));

    for ( i = 0; i < n; i++) {
        fscanf(fp, "%d", &weights[i]);
    }
    for ( i = 0; i < n; i++) {
        fscanf(fp, "%d", &values[i]);
    }

    // Allocate P table
    int **P = (int **)malloc((n + 1) * sizeof(int *));
    for ( i = 0; i <= n; i++) {
        P[i] = (int *)malloc((W + 1) * sizeof(int));
        for ( w = 0; w <= W; w++) {
            fscanf(fp, "%d", &P[i][w]);
        }
    }

    fclose(fp);

    printf("Max Profit: %d\n", P[n][W]);

    // Call function to find selected items
   	int *selectedItems=findSelectedItems(n, W, weights, values, P);
	printf("Selected Items: ");
	for(i=0;i<=n;i++){
		if(selectedItems[i]){
			printf("%d ",i+1);
		}
	}

    // Free memory
    free(weights);
    free(values);
    for ( i = 0; i <= n; i++) free(P[i]);
    free(P);

    return 0;
}
