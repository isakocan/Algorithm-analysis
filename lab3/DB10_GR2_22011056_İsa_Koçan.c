#include <stdio.h>
#include <stdlib.h>
/*
Cevap Yükleme Formu - Response Upload Form: https://l24.im/r95XvD


NOT: DOSYADAN OKUMA ISLEMI VE MAIN FONKSIYONU SIZE HAZIR OLARAK VERILMISTIR. 
SIZDEN SADECE findCourseDependencies FONKSIYONUNU YAZMANIZ BEKLENMEKTEDIR. 
DIGER FONKSIYONLARA DOKUNMAYIN.
*/
/*


NOTE: THE FILE READING OPERATION AND MAIN FUNCTION ARE PROVIDED. 
YOU ARE ONLY EXPECTED TO WRITE THE findCourseDependencies FUNCTION. 
DO NOT MODIFY OTHER FUNCTIONS.
*/



/*
@brief function that finds the order of courses that can be taken with given requirement conditions

@param n number of courses
@param dependencyMatrix a nxn matris that contains the course requirements. the row i is the requirements of course i

@return an array of length n which contains an order of courses that can be taken

*/

int* findCourseDependencies(int n, int** dependencyMatrix) {
    int *courseList=(int*) calloc (n,sizeof(int));
    
	//------------------------------- Cozumunuz ------------------------------- Solution ------------------------------- //
	int i, j, k, flag, control, index=0;
	int *alinanDersler = (int*) calloc(n,sizeof(int));
	i=0;
	while(i<n){
		if(alinanDersler[i] != 1){
			j=0;
			flag=0;
			while(j<n && flag!=1){
				if(dependencyMatrix[i][j] != 0){
					flag = 1;
				}
				j++;
			}
			if(flag != 1){
				alinanDersler[i] = 1;
				courseList[index] = i;
				index++;
				for(k=0;k<n;k++){
					dependencyMatrix[k][i] = 0;
				}
			}
		}
		i++;
		if(i>=n){
			j=0;
			control=0;
			while(j<n && control!=1){
				if(alinanDersler[j] == 0){
					i=0;
					control=1;
				}
				else{
					j++;
				}
			}
		}
	} 
	
	
	
	
	
	
	//------------------------------- Cozumunuz ------------------------------- Solution ------------------------------- //
	return courseList;
}

//------------------------------- BURADAN SONRASINI DEGISTIRMEYINIZ ------------------------------- DO NOT CHANGE AFTER HERE ------------------------------- //

int main() {
    FILE *fp = fopen("kosul_matrisi.txt", "r");
    int i,j;
    if (!fp) {
        printf("Cannot open file.\n");
        return 1;
    }

    int n;
    fscanf(fp, "%d", &n);
	int** kosullar=(int**)malloc(n * sizeof(int*));
	for(i=0;i<n;i++){
		kosullar[i]=(int*)malloc(n * sizeof(int));
	}
	for(i=0;i<n;i++){
    	for(j=0;j<n;j++){
		fscanf(fp,"%d",&kosullar[i][j]);
	}
}
    

    fclose(fp);

    int* courseList=findCourseDependencies(n,kosullar);
    printf("Course Dependency:\n");
    for(i=0;i<n-1;i++)
		printf("%d->",courseList[i]);
	printf("%d",courseList[i]);
    
    for ( i = 0; i < n; i++) free(kosullar[i]);
    free(kosullar);
    free(courseList);

    return 0;
}
