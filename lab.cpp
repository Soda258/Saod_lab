#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <cmath>
#include <cstdio>
#include <cctype>

using namespace std;

struct Book{
    char author[12];
    char title[32];
    char publisher[16];
    short int year;
    short int pages;
};

struct spis{
    spis *next;
    Book *data;
};

struct Tree{
    Book *data;
    struct Tree *left;
    struct spis *mid;
    struct Tree *right;
    int balance;
};

struct tle{
    spis *head;
    spis *tail;};

Tree *createNode(Book *data){
    Tree *newTree = (Tree*)malloc(sizeof(Tree));
    newTree->data = data;
    newTree->left = NULL;
    newTree->mid = NULL;
    newTree->right = NULL;
    newTree->balance = 0;
    return newTree;
}

char* surname(char* ifo){
    int n = (int)strlen(ifo);
    int end = n - 1;
    while(end >= 0 && isspace((unsigned char)ifo[end])){end--;}
    if(end < 0){return ifo;}

    ifo[end + 1] = '\0';

    int i = end;
    while(i >= 0 && !isspace((unsigned char)ifo[i])){i--;}
    return ifo+i+1;
}


void prnt(spis *head){
    spis *p;
    int i = 0, g;
    p = head;
    cout << "\n   Author       | Title                            | Publisher        | Year | Pages" << endl;
    cout << "----------------+----------------------------------+------------------+------+------" << endl;
    while((i++) < 4000){
        printf("%d) %-12s | %-32s | %-16s | %4hd | %4hd\n",i,
               p->data->author, p->data->title, p->data->publisher, p->data->year, p->data->pages);
        p=p->next;
        if(i%20==0){
            cout << "Продолжить? (1/0): ";
            cin >> g;
            if(g==0){break;}
        }
    }
}

spis *DigitalSort(spis *&S){
    spis *p;
    int KDI[]={7,6,5,4,3,2,1,0};
    tle Q[256];
    for(int j = 0; j < 8; j++){
        for(int i = 0; i < 256; i++){Q[i].tail = (spis*)&Q[i].head;}
            p = S;
            while(p){
                char key[8] = {0};
                strncpy(key, surname(p->data->title), 8);
                int g = (int)(unsigned char)key[KDI[j]];

                Q[g].tail ->next = p;
                Q[g].tail = p;              
                p=p->next;}
            p=(spis*)&S;
            for(int i = 0; i < 256; i++){
                if(Q[i].tail != (spis*)&Q[i].head){
                    p->next = Q[i].head;
                    p=Q[i].tail;}
            }
            p->next = NULL;}
        return S;
    }

spis *spisFormer(Book a[], int n){
    spis *head, *p;
    head = new spis;
    head->next = 0;
    head->data = &a[0];
    for(int i = 1; i < n; i++){
        p = new spis;
        p->data = &a[i];
        p->next = head;
        head = p;}
    return head;
}

spis* binSearch(spis *head, Book** a, int L, int R, const char* fam2){

    static char fam[4];
    static char* b[4000];
    static bool d = false;

    if(!d){
        strncpy(fam, fam2, 3);
        fam[3] = '\0';
        for(int i = 0; i < 4000; i++){b[i] = surname(a[i]->title);}
        d = true;}

    if(L >= R){return nullptr;}

    int m = L + (R - L) / 2;
    int cmp = strncmp(b[m], fam, 3);

    spis *result = nullptr;
    spis *tail   = nullptr;

    if(cmp == 0){
        result = new spis;
        result->data = a[m];
        result->next = nullptr;
        tail = result;}

    if(cmp >= 0){
        spis *l_res = binSearch(head, a, L, m, fam2);
        if(l_res){
            spis *lt = l_res;
            while(lt->next) lt = lt->next;
            lt->next = result;
            result = l_res;
            if(!tail){tail = lt;}
        }
    }
    if(cmp <= 0){
        spis *r_res = binSearch(head, a, m + 1, R, fam2);
        if(r_res){
            if(!result){result = r_res;}
            else{
                spis *rt = r_res;
                while(rt->next) rt = rt->next;
                rt->next = nullptr;
                tail->next = r_res;}
        }
    }

    return result;
}

Tree *LLturn(Tree *p){
    Tree *q = p->left;
    q->balance = 0;
    p->balance = 0;
    p->left = q->right;
    q->right = p;
    p = q;
    return p;
}

Tree *LRturn(Tree *p){
    Tree *q = p->left;
    Tree *r = q->right;
    if(r->balance < 0){p->balance = 1;}
    else{p->balance = 0;}

    if(r->balance > 0){q->balance = -1;}
    else{q->balance = 0;}
    r->balance = 0;
    p->left = r->right;
    q->right = r->left;
    r->left =  q;
    r->right = p;
    p = r;
    return p;
}

Tree *RRturn(Tree *p){
    Tree *q = p->right;
    q->balance = 0;
    p->balance = 0;
    p->right = q->left;
    q->left = p;
    p = q;
    return p;
}

Tree *RLturn(Tree *p){
    Tree *q = p->right;
    Tree *r = q->left;
    if(r->balance > 0){p->balance = -1;}
    else{p->balance = 0;}

    if(r->balance < 0){q->balance = 1;}
    else{q->balance = 0;}
    r->balance = 0;
    p->right = r->left;
    q->left = r->right;
    r->left =  p;
    r->right = q;
    p = r;
    return p;
}

Tree *InsertAVLTree(Tree *p, Book *data, int *grown){
    if(p==NULL){
        Tree *newNode = createNode(data);
        *grown = true;
        return newNode;}

    if(p->data->year > data->year){
        p->left = InsertAVLTree(p->left, data, grown);

        if(*grown){
            if(p->balance > 0){
                p->balance = 0;
                *grown = false;}
            else if(p->balance == 0){p->balance = -1;}
            else{
                if(p->left->balance < 0){p = LLturn(p);}
                else{p = LRturn(p);}
                *grown = false;}
        }
    }
    else if(p->data->year < data->year){
        p->right = InsertAVLTree(p->right, data, grown);

        if(*grown){
            if(p->balance < 0){
                p->balance = 0;
                *grown = false;}
            else if(p->balance == 0){
                p->balance = 1;
                *grown = true;}
            else{
                if(p->right->balance > 0){p = RRturn(p);}
                else{p = RLturn(p);}
                *grown = false;}
        } 
    }
    else{
        spis *m = (spis*)malloc(sizeof(spis));
        m->data = data;
        m->next = NULL;

        if(p->mid == NULL){p->mid = m;}
        else{
            spis *cur = p->mid;
            while(cur->next){cur = cur->next;}
            cur->next = m;}
        *grown = false;}

    return p;
}

Tree *InsertAVL(Tree *root, Book *data){
    int grown = false;
    return InsertAVLTree(root, data, &grown);}

void printLR(Tree *root, int &i, int &c){
    if(root == NULL || c==0){return;}

    printLR(root->left, i, c);
    if(c==0){return;}

    printf("%-12s | %-32s | %-16s | %4hd | %4hd\n",
           root->data->author, root->data->title,
           root->data->publisher, root->data->year, root->data->pages);
    i++;
    if(i % 20 == 0){
        cout << "Продолжить? (1/0): ";
        cin >> c;
        if(c == 0){return;}
    }
    for(spis *m = root->mid; m; m = m->next){
        printf("%-12s | %-32s | %-16s | %4hd | %4hd\n",
               m->data->author, m->data->title,
               m->data->publisher, m->data->year, m->data->pages);
        i++;
        if(i % 20 == 0){
            cout << "Продолжить? (1/0): ";
            cin >> c;
            if(c == 0){return;}
        }
    }

    printLR(root->right, i, c);
}


void searchTree(Tree* root, int year) {
    if(root == nullptr){
        cout << "Needed book in " << year << "year not found.\n";
        return;}

    if (year == root->data->year){
        int counter = 1;
        Book* p = root->data;
        cout << "\n   Author       | Title                            | Publisher        | Year | Pages" << endl;
        cout << "----------------+----------------------------------+------------------+------+------" << endl;
        printf("%d) %-12s | %-32s | %-16s | %4hd | %4hd\n",counter++,
               p->author, p->title, p->publisher, p->year, p->pages);

        for(spis* curr = root->mid; curr != nullptr; curr = curr->next){
            Book* p_mid = curr->data;
            printf("%d) %-12s | %-32s | %-16s | %4hd | %4hd\n",counter++,
               p_mid->author, p_mid->title, p_mid->publisher, p_mid->year, p_mid->pages);
        }
    }
    else if (year < root->data->year) {searchTree(root->left, year);}
    else{searchTree(root->right, year);}
}

int compInd(const void *a, const void *b, double *P){
    int idx1 = *(int*)a;
    int idx2 = *(int*)b;
    if (P[idx1] < P[idx2]){return 1;}
    if (P[idx1] > P[idx2]){return -1;}
    return 0;}

double *global_P; 
int compSwap(const void *a, const void *b){return compInd(a, b, global_P);}

int main(){
    FILE *fp;
    fp = fopen("testBase1.dat", "rb");
    Book a[4000]={0};
    fread((Book *)a, sizeof(Book), 4000, fp);
    spis *head = spisFormer(a,4000);
    spis *p = head;
    Book** b = new Book*[4000];    

    head = DigitalSort(p);
    p = head;
    spis *p2 = head;
    prnt(p2);
    for(int i = 0; i < 4000; i++){
        b[i] = p->data;
        p=p->next;}
    cout << "key: ";
    char key[64];
    cin >> key;
    key[3]='\0';
    spis *found = binSearch(p2, b, 0, 4000, key);
    Tree *rootAVL = NULL;
    for(spis *q = found; q != NULL; q = q->next){
        rootAVL = InsertAVL(rootAVL, q->data);}
    
    printf("\nAVL:\n");
    int i = 0, c = 1;
    printLR(rootAVL, i, c);
    int yearKey;
    cout << "Poisk po derevu (year):";
    cin >> yearKey;
    searchTree(rootAVL, yearKey);
    cout << "Кодирование:";
    int f;
    cin >> f;
    
    rewind(fp);
    unsigned long long counts[256] = {0};
    unsigned long long total_chars = 0;
    int ch;
    while((ch = fgetc(fp)) != EOF){
        counts[(unsigned char)ch]++;
        total_chars++;}
    
    int uniqueNum = 0;
    for(int i = 0; i < 256; i++){if(counts[i] > 0) uniqueNum++;}

    int *chr = (int*)malloc(uniqueNum * sizeof(int));
    double *P = (double*)malloc(uniqueNum * sizeof(double));
    int *L = (int*)malloc(uniqueNum * sizeof(int));
    char **codes = (char**)malloc(uniqueNum * sizeof(char*));
    int idx = 0;
    for(int i = 0; i < 256; i++){
        if(counts[i] > 0){
            chr[idx] = i;
            P[idx] = (double)counts[i] / total_chars;
            codes[idx] = (char*)malloc(32 * sizeof(char));
            idx++;}
    }
    int *indices = (int*)malloc(uniqueNum * sizeof(int));
    for (int i = 0; i < uniqueNum; i++) indices[i] = i;

    global_P = P;
    qsort(indices, uniqueNum, sizeof(int), compSwap);

    int *chrSorted = (int*)malloc(uniqueNum * sizeof(int));
    double *PSorted = (double*)malloc(uniqueNum * sizeof(double));
    for(int i = 0; i < uniqueNum; i++){
        chrSorted[i] = chr[indices[i]];
        PSorted[i] = P[indices[i]];}

    double *Q = (double*)malloc(uniqueNum * sizeof(double));
    double pr = 0.0;
    
    for(int i = 0; i < uniqueNum; i++){
        Q[i] = pr + PSorted[i] / 2.0;
        pr += PSorted[i];
        L[i] = (int)ceil(-log2(PSorted[i])) + 1;}

    for(int i = 0; i < uniqueNum; i++){
        for(int j = 0; j < L[i]; j++){
            Q[i] = Q[i] * 2.0;
            int bit = (int)floor(Q[i]);
            codes[i][j] = bit ? '1' : '0';
            
            if (Q[i] >= 1.0){Q[i] = Q[i] - 1.0;}
        }
        codes[i][L[i]] = '\0';
    }
    printf("----------------------------------------------------------------------\n");
    printf("| %-10s | %-20s | %-15s | %-15s |\n", "Symbol", "Pi", "Kod slovo", "Li");
    printf("----------------------------------------------------------------------\n");
    for (int i = 0; i < uniqueNum; i++) {
        if(chrSorted[i] >= 32 && chrSorted[i] <= 126){
            printf("| %-8c | %-20.6f | %-15s | %-15d |\n", 
                   (char)chrSorted[i], PSorted[i], codes[i], L[i]);}
        else{
            printf("| 0x%02X     | %-20.6f | %-15s | %-15d |\n", 
                   chrSorted[i], PSorted[i], codes[i], L[i]);}
    }
    printf("----------------------------------------------------------------------\n\n");

    double kraft_sum = 0.0;
    double entropy = 0.0;
    double avg_len = 0.0;

    for (int i = 0; i < uniqueNum; i++) {
        kraft_sum += pow(2.0, -L[i]);
        entropy += PSorted[i] * (-log2(PSorted[i]));
        avg_len += PSorted[i] * L[i];
    }
    double redundancy = avg_len - entropy;

    printf("---------------------------------------------------------------------------------\n");
    printf("| %-20s | %-20s | %-14s | %-14s |\n", "Nerav Krafta", "Entropy texta", "Av length", "Izbyt koda");
    printf("---------------------------------------------------------------------------------\n");
    printf("| %-20.6f | %-20.6f | %-14.6f | %-14.6f |\n", kraft_sum, entropy, avg_len, redundancy);
    printf("---------------------------------------------------------------------------------\n\n");
    

    unsigned long long total_bits = 0;
    int chars_read = 0;

    while((ch = fgetc(fp)) != EOF && chars_read < 100){
        unsigned char c = (unsigned char)ch;
        for(int i = 0; i < uniqueNum; i++){
            if(chrSorted[i] == c){
                printf("%s", codes[i]);
                total_bits += L[i];
                break;}
        }
        chars_read++;
    }
    printf("\n\n");

    unsigned long long original_bits = chars_read * 8;
    
    printf("Length zakod posled: %llu bit\n", total_bits);
    printf("Length ishod posled(%d byte): %llu bit\n", chars_read, original_bits);
    
    if (total_bits > 0) {
        double compression_ratio = (double)original_bits / total_bits;
        printf("Koef schatiya: %.4f\n", compression_ratio);
    }

    for (int i = 0; i < uniqueNum; i++) free(codes[i]);
    free(codes);
    free(chr);
    free(P);
    free(L);
    free(Q);
    free(indices);
    free(chrSorted);
    free(PSorted);
    
    return 0;
}