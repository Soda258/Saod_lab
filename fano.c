#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_chr 256
#define MAX_CODE_LEN 32

unsigned long long counts[MAX_chr] = {0};

int compInd(const void *a, const void *b, double *P){
    int idx1 = *(int*)a;
    int idx2 = *(int*)b;
    if (P[idx1] < P[idx2]){return 1;}
    if (P[idx1] > P[idx2]){return -1;}
    return 0;}

double *global_P;
int compSwap(const void *a, const void *b){return compInd(a, b, global_P);}

int Med(double *P, int L, int R){
    double SL = 0.0;
    for (int i = L; i < R; i++) SL += P[i];
    double SR = P[R];
    int m = R;
    while(SL >= SR && m > L){
        m--;
        SL -= P[m];
        SR += P[m];}
    return m;
}

int Med2(unsigned long long *srt, int L, int R){
    long long wes = 0;
    for (int i = L; i <= R; i++){wes += srt[i];}

    long long sum = 0;
    int m = L;

    for(int i = L; i <= R; i++){
        if(sum < (wes + 1) / 2 && sum + srt[i] >= (wes + 1) / 2){
            m = i;
            break;}
        sum += srt[i];
    }

    if(m == R){m--;}
    return m;
}

void Fano(double *P, unsigned long long *srt,
          int L, int R, int k, char **codes, int *Lens){
    if (L < R){
        int m = Med(P, L, R);
        for(int i = L; i <= m; i++){
            codes[i][k] = '0';
            Lens[i]++;}
        for(int i = m + 1; i <= R; i++){
            codes[i][k] = '1';
            Lens[i]++;}
        Fano(P, srt, L, m, k + 1, codes, Lens);
        Fano(P, srt, m + 1, R, k + 1, codes, Lens);
    }
}

int main(){
    FILE *file;
    unsigned long long total_chars = 0;

    file = fopen("text.txt", "rb");
    if (!file){
        printf("Cannot open text.txt\n");
        return 1;
    }

    int ch;
    while((ch = fgetc(file)) != EOF){
        counts[(unsigned char)ch]++;
        total_chars++;}
    fclose(file);

    int uniqueNum = 0;
    for(int i = 0; i < MAX_chr; i++){ if (counts[i] > 0) uniqueNum++; }

    int *chr = (int*)malloc(uniqueNum * sizeof(int));
    double *P = (double*)malloc(uniqueNum * sizeof(double));
    int *L = (int*)malloc(uniqueNum * sizeof(int));
    char **codes = (char**)malloc(uniqueNum * sizeof(char*));

    int idx = 0;
    for(int i = 0; i < MAX_chr; i++){
        if(counts[i] > 0){
            chr[idx] = i;
            P[idx] = (double)counts[i] / total_chars;
            codes[idx] = (char*)calloc(MAX_CODE_LEN, sizeof(char));
            L[idx] = 0;
            idx++;}
    }

    int *indices = (int*)malloc(uniqueNum * sizeof(int));
    for (int i = 0; i < uniqueNum; i++) indices[i] = i;

    global_P = P;
    qsort(indices, uniqueNum, sizeof(int), compSwap);

    int *chrSorted = (int*)malloc(uniqueNum * sizeof(int));
    double *PSorted = (double*)malloc(uniqueNum * sizeof(double));
    unsigned long long *srt = (unsigned long long*)malloc(uniqueNum * sizeof(unsigned long long));
    int *LSorted = (int*)malloc(uniqueNum * sizeof(int));
    char **codesSorted = (char**)malloc(uniqueNum * sizeof(char*));

    for(int i = 0; i < uniqueNum; i++){
        chrSorted[i] = chr[indices[i]];
        PSorted[i] = P[indices[i]];
        codesSorted[i] = codes[indices[i]];
        LSorted[i] = 0;
        /* ВАЖНО: частоты в порядке сортировки */
        srt[i] = counts[chrSorted[i]];
    }

    if(uniqueNum == 1){
        codesSorted[0][0] = '0';
        LSorted[0] = 1;
        codesSorted[0][1] = '\0';}
    else if(uniqueNum > 1){
        Fano(PSorted, srt, 0, uniqueNum - 1, 0, codesSorted, LSorted);
        for (int i = 0; i < uniqueNum; i++)
            codesSorted[i][LSorted[i]] = '\0';}

    printf("----------------------------------------------------------------------\n");
    printf("| %-10s | %-20s | %-15s | %-15s |\n", "Symbol", "Pi", "Kod slovo", "Li");
    printf("----------------------------------------------------------------------\n");
    for (int i = 0; i < uniqueNum; i++) {
        if(chrSorted[i] >= 32 && chrSorted[i] <= 126){
            printf("| %-8c | %-20.6f | %-15s | %-15d |\n",
                   (char)chrSorted[i], PSorted[i], codesSorted[i], LSorted[i]);}
        else{
            printf("| 0x%02X     | %-20.6f | %-15s | %-15d |\n",
                   chrSorted[i], PSorted[i], codesSorted[i], LSorted[i]);}
    }
    printf("----------------------------------------------------------------------\n\n");

    double kraft_sum = 0.0;
    double entropy = 0.0;
    double avg_len = 0.0;

    for(int i = 0; i < uniqueNum; i++){
        kraft_sum += pow(2.0, -LSorted[i]);
        entropy += PSorted[i] * (-log2(PSorted[i]));
        avg_len += PSorted[i] * LSorted[i];}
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
        for(int i = 0; i < uniqueNum; i++){
            if(chrSorted[i] == c){
                printf("%s", codesSorted[i]);
                total_bits += LSorted[i];
                break;}
        }
        chars_read++;
    }
    fclose(file);
    printf("\n\n");

    unsigned long long original_bits = chars_read * 8;

    printf("Length zakod posled: %llu bit\n", total_bits);
    printf("Length ishod posled(%d byte): %llu bit\n", chars_read, original_bits);

    printf("Koef schatiya: %.4f\n", (double)original_bits / total_bits);

    for (int i = 0; i < uniqueNum; i++) free(codes[i]);
    free(codes);
    free(codesSorted);
    free(chr);
    free(P);
    free(L);
    free(LSorted);
    free(indices);
    free(chrSorted);
    free(PSorted);
    free(srt);

    return 0;
}