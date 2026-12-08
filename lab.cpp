#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <cmath>
#include <cstdio>
#include <cctype>

#define ull unsigned long long

using namespace std;

struct Book{
    char author[12];
    char title[32];
    char publisher[16];
    short int year;
    short int pages;};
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
    return head;}
void prnt(spis *head){
    spis *p;
    int i = 0, g;
    p = head;
    cout << "\n  ID  |  Author      | Title                            | Publisher        | Year | Pages" << endl;
    cout << "------+--------------+----------------------------------+------------------+------+------" << endl;
    while((i++) < 4000){
        printf(" %-4d | %-12s | %-32s | %-16s | %4hd | %4hd\n",
            i, p->data->author, p->data->title, p->data->publisher, p->data->year, p->data->pages);
        p=p->next;
        if(i%20==0){
            cout << "Continue? (1/0): ";
            cin >> g;
            if(!g){break;}
        }
    }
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

spis* binSearch(spis* head, const char* fam){
    Book** arr = (Book**)malloc(4000 * sizeof(Book*));
    int i = 0;
    for(spis* p = head; p != nullptr && i < 4000; p = p->next){arr[i++] = p->data;}

    int L = 0, R = 3999, f = -1;
    while(L <= R){
        int m = L + (R - L) / 2;
        int sovp = strncmp(surname(arr[m]->title), fam, 3);
        if(sovp == 0){f = m;R = m - 1;}
        else if(sovp < 0){L = m + 1;}
        else{R = m - 1;}
    }

    spis* result = nullptr;
    if(f >= 0){
        spis* tail = nullptr;
        for(int j = f; j < 4000; j++){
            if(strncmp(surname(arr[j]->title), fam, 3) != 0){break;}
            spis* node = new spis;
            node->data = arr[j];
            node->next = nullptr;
            if(!result){result = tail = node;}
            else{
                tail->next = node;
                tail = node;}
        }
    }

    free(arr);
    return result;
}

Tree *RootFormer(Book *data){
    Tree *newTree = (Tree*)malloc(sizeof(Tree));
    newTree->data = data;
    newTree->left = NULL;
    newTree->mid = NULL;
    newTree->right = NULL;
    newTree->balance = 0;
    return newTree;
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
        Tree *newTle = RootFormer(data);
        *grown = true;
        return newTle;}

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
void printLR(Tree *root, int &i, int &c){
    if(root == NULL || c==0){return;}

    printLR(root->left, i, c);
    if(c==0){return;}

    printf(" %-4d | %-12s | %-32s | %-16s | %4hd | %4hd\n", i+1,
           root->data->author, root->data->title,
           root->data->publisher, root->data->year, root->data->pages);
    i++;
    if(i % 20 == 0){
        cout << "Continue? (1/0): ";
        cin >> c;
        if(c == 0){return;}
    }
    for(spis *m = root->mid; m; m = m->next){
        printf(" %-4d | %-12s | %-32s | %-16s | %4hd | %4hd\n", i+1,
               m->data->author, m->data->title,
               m->data->publisher, m->data->year, m->data->pages);
        i++;
        if(i % 20 == 0){
            cout << "Continue? (1/0): ";
            cin >> c;
            if(c == 0){return;}
        }
    }

    printLR(root->right, i, c);
}
void searchTree(Tree* root, int year){
    if(root == nullptr){
        cout << "\nNeeded book in " << year << " year not found.\n";
        return;}

    if(year == root->data->year){
        int counter = 1;
        Book* p = root->data;
    cout << "\n  ID  |  Author      | Title                            | Publisher        | Year | Pages" << endl;
    cout << "------+--------------+----------------------------------+------------------+------+------" << endl;
        printf(" %-4d | %-12s | %-32s | %-16s | %4hd | %4hd\n", 
               counter++, p->author, p->title, p->publisher, p->year, p->pages);

        for(spis* curr = root->mid; curr != nullptr; curr = curr->next){
            Book* p_mid = curr->data;
        printf(" %-4d | %-12s | %-32s | %-16s | %4hd | %4hd\n", 
               counter++, p_mid->author, p_mid->title, p_mid->publisher, p_mid->year, p_mid->pages);
        }
    }
    else if(year < root->data->year){searchTree(root->left, year);}
    else{searchTree(root->right, year);}
}
void clr_tree(Tree *&root){
    if(root==nullptr){return;}
    clr_tree(root->left);
    clr_tree(root->right);
    spis* curr = root->mid;
    while(curr != nullptr){
        spis* t = curr;
        curr = curr->next;
        free(t);}
    root->mid = nullptr;
    free(root);
    root = nullptr;
}

void pck(const char* in, const char* out, char** codes, int* chr, int uniqueNum, ull& inB, ull& outB){
    char* codeOf[256] = {0};
    for(int i = 0; i < uniqueNum; i++){codeOf[(unsigned char)chr[i]] = codes[i];}

    FILE* fin = fopen(in, "rb");
    FILE* fout = fopen(out, "wb");

    fseek(fin, 0, SEEK_END);
    inB = ftell(fin);
    fseek(fin, 0, SEEK_SET);

    unsigned char currByte = 0;
    int bitPos = 0;
    outB = 0;

    int ch;
    while((ch = fgetc(fin)) != EOF){
        const char* code = codeOf[(unsigned char)ch];
        if(!code){continue;}
        for(int k = 0; code[k]; k++){
            if(code[k] == '1'){currByte |= (1 << (7 - bitPos));}
            bitPos++;
            if(bitPos == 8){
                fputc(currByte, fout);
                outB++;
                currByte = 0;
                bitPos = 0;}
        }
    }
    if(bitPos > 0){fputc(currByte, fout); outB++;}

    fclose(fin);
    fclose(fout);
}



int main(){
    
    FILE *fp;
    fp = fopen("testBase1.dat", "rb");
    Book a[4000]={0};
    fread((Book *)a, sizeof(Book), 4000, fp);

    spis *head = spisFormer(a,4000);
    head = DigitalSort(head);
    char key;

    spis *found = NULL;    
    Tree* rootAVL = NULL;
    
    rewind(fp);
    ull counts[256] = {0};
    ull total_chars = 0;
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

    double *Q = (double*)malloc(uniqueNum * sizeof(double));
    double pr = 0.0;
    
    for(int i = 0; i < uniqueNum; i++){
        Q[i] = pr + P[i] / 2.0;
        pr += P[i];
        L[i] = (int)ceil(-log2(P[i])) + 1;}

    for(int i = 0; i < uniqueNum; i++){
        for(int j = 0; j < L[i]; j++){
            Q[i] = Q[i] * 2.0;
            int bit = (int)floor(Q[i]);
            codes[i][j] = bit ? '1' : '0';  
            
            if (Q[i] >= 1.0){Q[i] = Q[i] - 1.0;}
        }
        codes[i][L[i]] = '\0';
    }

    double kraft_sum = 0.0;
    double entropy = 0.0;
    double avg_len = 0.0;

    for(int i = 0; i < uniqueNum; i++){
        kraft_sum += pow(2.0, -L[i]);
        entropy += P[i] * (-log2(P[i]));
        avg_len += P[i] * L[i];
    }
    double redundancy = avg_len - entropy;

    while(true){
        cout << "Select option:\n    1. Print data base\n    2. Binary Search\n    3. Search in the tree\n    4. Coding data base\n    5. Save decoded base\n    6. Quit\nYour choise is: "; 
        cin >> key;

                switch(key){
            case '1': {
                cout << "\n"; 
                prnt(head);
                break;
            }

            case '2': {
                char binKey[64];
                cout << "\n    3 letters of surname: ";
                cin >> binKey;
                binKey[3] = '\0';

                found = binSearch(head, binKey);
                if(found){
                    cout << "\nMathes was found. Show? (1/0): ";
                    int g;
                    cin >> g;
                    if(g){prnt(found);}
                }
                else{cout << "\nMatches not found\n";}
                break;
            }

            case '3': {
                if(!found){cout << "\nAVL-Tree not build\n";}
                else{
                    clr_tree(rootAVL);
                    for(spis *q = found; q != NULL; q = q->next){
                        int grown = false;
                        rootAVL = InsertAVLTree(rootAVL, q->data, &grown);}
                    cout << "\nAVL-Tree was build. Show? (1/0): ";
                    int g;
                    cin >> g;
                    if(g){
                        printf("\nAVL:\n");
                        int i = 0, c = 1;
                        printLR(rootAVL, i, c);}
                    int yearKey;
                    cout << "\nEnter year what you find: ";
                    cin >> yearKey;
                    searchTree(rootAVL, yearKey);
                }
                break;
            }

            case '4': {
                int g1, g2;
                cout << "\nShow symbol table? (1/0): ";
                cin >> g1;
                if(g1){
                    printf("----------------------------------------------------------------------\n");
                    printf("| %-10s | %-20s | %-15s | %-15s |\n", "Symbol", "P[i]", "Kod slovo", "L[i]");
                    printf("----------------------------------------------------------------------\n");
                    for(int i = 0; i < uniqueNum; i++){
                        if(chr[i] >= 32 && chr[i] != 127){
                            printf("| %-8c | %-20.6f | %-15s | %-15d |\n",
                                (char)chr[i], P[i], codes[i], L[i]);
                        } else {
                            printf("| 0x%02X     | %-20.6f | %-15s | %-15d |\n",
                                chr[i], P[i], codes[i], L[i]);
                        }
                    }
                    printf("----------------------------------------------------------------------\n\n");
                }
                cout << "Show kod info? (1/0): ";
                cin >> g2;
                if(g2){
                    printf("--------------------------------------------------------------------------------------------------\n");
                    printf("| %-20s | %-20s | %-14s | %-14s | %-14s |\n", "Kraft inequality", "Entropy", "Av. length", "Redunancy", "Unique sym");
                    printf("--------------------------------------------------------------------------------------------------\n");
                    printf("| %-20.6f | %-20.6f | %-14.6f | %-14.6f | %-14d |\n", kraft_sum, entropy, avg_len, redundancy, uniqueNum);
                    printf("--------------------------------------------------------------------------------------------------\n\n");
                }
                break;
            }

            case '5': {
                ull inB = 0, outB = 0;
                pck("testBase1.dat", "testB1.dat", codes, chr, uniqueNum, inB, outB);

                double K = (outB > 0) ? (double)inB / (double)outB : 0.0;
                double S = (inB > 0) ? 100.0 * (1.0 - (double)outB / (double)inB) : 0.0;

                printf("\nInput  size: %llu bytes\n", inB);
                printf("Output size: %llu bytes\n", outB);
                printf("Compression (in/out): %.4f\n", K);
                printf("Space saved: %.2f %%\n", S);
                printf("Theoretical size (av. len): %.0f bytes\n\n", inB * avg_len / 8.0);
                break;
            }

            case '6': {
                return 0;
            }
            case '0': {
                return 0;
            }
            default: {
                system("cls");
            }
        }
    }
    
    for (int i = 0; i < uniqueNum; i++) free(codes[i]);
    free(codes);
    free(chr);
    free(P);
    free(L);
    free(Q);
    free(indices);
    free(chr);
    free(P);
    return 0;
}