#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_chr 256
#define MAX_CODE_LEN 32

unsigned long long counts[MAX_chr] = {0};

double *P;
int *L; 
char **C;
int n_global;

int Up(double *P, int n, double q){
    int j = 0;
    for (int i = n - 1; i >= 2; i--){
        if(P[i - 1] <= q){
            P[i] = P[i - 1];}
        else{
            j = i;
            break;}
    }
    if(j == 0){j = 1;}
    P[j] = q;
    return j;
}

void Down(int n, int j){
    char *S = (char*)malloc((MAX_CODE_LEN + 1) * sizeof(char));
    int L_j = L[j];
    
    strcpy(S, C[j]);
    
    for(int i = j; i <= n - 2; i++){
        strcpy(C[i], C[i + 1]);
        L[i] = L[i + 1];}
    
    strcpy(C[n - 1], S);
    C[n - 1][L_j] = '0';
    L[n - 1] = L_j + 1;
    strcpy(C[n], S);
    C[n][L_j] = '1';
    L[n] = L_j + 1;
    
    free(S);
}

void Huffman(int n){
    if(n == 2){
        C[1][0] = '0'; L[1] = 1; C[1][1] = '\0';
        C[2][0] = '1'; L[2] = 1; C[2][1] = '\0';}
    else{
        double q = P[n - 1] + P[n];
        int j = Up(P, n, q);
        Huffman(n - 1);
        Down(n, j);}
}

int compInd(const void *a, const void *b, double *P_arr){
    int idx1 = *(int*)a;
    int idx2 = *(int*)b;
    if (P_arr[idx1] < P_arr[idx2]){return 1;}
    if (P_arr[idx1] > P_arr[idx2]){return -1;}
    return 0;}

double *global_P_sort;
int compSwap(const void *a, const void *b){return compInd(a, b, global_P_sort);}

int main(){
    FILE *file;
    unsigned long long total_chars = 0;

    file = fopen("text.txt", "rb");
    if(!file){
        printf("Cannot open text.txt\n");
        return 1;}

    int ch;
    while((ch = fgetc(file)) != EOF){
        counts[(unsigned char)ch]++;
        total_chars++;}
    fclose(file);

    int uniqueNum = 0;
    for(int i = 0; i < MAX_chr; i++){if (counts[i] > 0) uniqueNum++;}

    if (uniqueNum == 0) return 0;

    int *chr = (int*)malloc((uniqueNum + 1) * sizeof(int));
    double *P_orig = (double*)malloc((uniqueNum + 1) * sizeof(double));
    
    int idx = 1;
    for(int i = 0; i < MAX_chr; i++){
        if(counts[i] > 0){
            chr[idx] = i;
            P_orig[idx] = (double)counts[i] / total_chars;
            idx++;}
    }

    int *indices = (int*)malloc((uniqueNum + 1) * sizeof(int));
    for (int i = 1; i <= uniqueNum; i++) indices[i] = i;
    
    for(int i = 1; i <= uniqueNum; i++){
        for(int j = i + 1; j <= uniqueNum; j++){
            if(P_orig[indices[i]] < P_orig[indices[j]]){
                int temp = indices[i]; indices[i] = indices[j]; indices[j] = temp;
            }
        }
    }

    P = (double*)malloc((uniqueNum + 2) * sizeof(double));
    L = (int*)malloc((uniqueNum + 2) * sizeof(int));
    C = (char**)malloc((uniqueNum + 2) * sizeof(char*));
    
    int *chrSorted = (int*)malloc((uniqueNum + 2) * sizeof(int));

    for(int i = 1; i <= uniqueNum; i++){
        chrSorted[i] = chr[indices[i]];
        P[i] = P_orig[indices[i]];
        L[i] = 0;
        C[i] = (char*)calloc(MAX_CODE_LEN, sizeof(char));}

    if (uniqueNum == 1) {C[1][0] = '0'; C[1][1] = '\0'; L[1] = 1;}
    else{Huffman(uniqueNum);}

    printf("----------------------------------------------------------------------\n");
    printf("| %-10s | %-20s | %-15s | %-15s |\n", "Symbol", "Pi", "Kod slovo", "Li");
    printf("----------------------------------------------------------------------\n");
    for(int i = 1; i <= uniqueNum; i++){
        if(chrSorted[i] >= 32 && chrSorted[i] <= 126){
            printf("| %-8c | %-20.6f | %-15s | %-15d |\n",
                   (char)chrSorted[i], P_orig[indices[i]], C[i], L[i]);}
        else{
            printf("| 0x%02X     | %-20.6f | %-15s | %-15d |\n",
                   chrSorted[i], P_orig[indices[i]], C[i], L[i]);}
    }
    printf("----------------------------------------------------------------------\n\n");

    double kraft_sum = 0.0;
    double entropy = 0.0;
    double avg_len = 0.0;

    for(int i = 1; i <= uniqueNum; i++){
        double p = P_orig[indices[i]];
        kraft_sum += pow(2.0, -L[i]);
        entropy += p * (-log2(p));
        avg_len += p * L[i];
    }
    double redundancy = avg_len - entropy;

    printf("---------------------------------------------------------------------------------\n");
    printf("| %-20s | %-20s | %-14s | %-14s |\n", "Nerav Krafta", "Entropy texta", "Av length", "Izbyt koda");
    printf("---------------------------------------------------------------------------------\n");
    printf("| %-20.6f | %-20.6f | %-14.6f | %-14.6f |\n", kraft_sum, entropy, avg_len, redundancy);
    printf("---------------------------------------------------------------------------------\n\n");

    file = fopen("text.txt", "rb");
    unsigned long long total_bits = 0;
    int chars_read = 0;

    while((ch = fgetc(file)) != EOF && chars_read < 100){
        unsigned char c = (unsigned char)ch;
        for(int i = 1; i <= uniqueNum; i++){
            if(chrSorted[i] == c){
                printf("%s", C[i]);
                total_bits += L[i];
                break;}
        }
        chars_read++;
    }
    fclose(file);
    printf("\n\n");

    unsigned long long original_bits = chars_read * 8;
    printf("Length zakod posled: %llu bit\n", total_bits);
    printf("Length ishod posled(%d byte): %llu bit\n", chars_read, original_bits);
    
    if(total_bits > 0){
        printf("Koef schatiya: %.4f\n", (double)original_bits / total_bits);}

    for(int i = 1; i <= uniqueNum; i++){free(C[i]);}
    free(C);
    free(chr);
    free(P_orig);
    free(P);
    free(L);
    free(indices);
    free(chrSorted);

    return 0;
}