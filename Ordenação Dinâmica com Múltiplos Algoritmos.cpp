#include <stdio.h>
#include <stdlib.h>

typedef struct {
    long long comparacoes;
    long long trocas;
} Estatisticas;

/* =========================
   FUNÇÕES AUXILIARES
   ========================= */

void resetarEstatisticas(Estatisticas *e){
    e->comparacoes = 0;
    e->trocas = 0;
}

void trocar(int *a, int *b, Estatisticas *e){
    int temp = *a;
    *a = *b;
    *b = temp;
    e->trocas++;
}

void imprimir(int v[], int n){
    int i;
    for(i=0;i<n;i++)
        printf("%d ",v[i]);
    printf("\n");
}

/* =========================
   BUBBLE SORT
   ========================= */

void bubbleSort(int v[], int n, Estatisticas *e){

    int i,j;

    for(i=0;i<n-1;i++){

        for(j=0;j<n-i-1;j++){

            e->comparacoes++;

            if(v[j] > v[j+1])
                trocar(&v[j],&v[j+1],e);
        }
    }
}

/* =========================
   SELECTION SORT
   ========================= */

void selectionSort(int v[], int n, Estatisticas *e){

    int i,j,min;

    for(i=0;i<n-1;i++){

        min = i;

        for(j=i+1;j<n;j++){

            e->comparacoes++;

            if(v[j] < v[min])
                min = j;
        }

        if(min!=i)
            trocar(&v[i],&v[min],e);
    }
}

/* =========================
   INSERTION SORT
   ========================= */

void insertionSort(int v[], int n, Estatisticas *e){

    int i,j,chave;

    for(i=1;i<n;i++){

        chave = v[i];
        j = i-1;

        while(j>=0){

            e->comparacoes++;

            if(v[j] > chave){

                v[j+1] = v[j];
                e->trocas++;
                j--;

            }else
                break;
        }

        v[j+1] = chave;
    }
}

/* =========================
   QUICK SORT
   ========================= */

int particionar(int v[], int inicio, int fim, Estatisticas *e){

    int pivo = v[fim];
    int i = inicio - 1;
    int j;

    for(j=inicio;j<fim;j++){

        e->comparacoes++;

        if(v[j] < pivo){

            i++;
            trocar(&v[i],&v[j],e);
        }
    }

    trocar(&v[i+1],&v[fim],e);

    return i+1;
}

void quickRec(int v[], int inicio, int fim, Estatisticas *e){

    if(inicio < fim){

        int p;

        p = particionar(v,inicio,fim,e);

        quickRec(v,inicio,p-1,e);
        quickRec(v,p+1,fim,e);
    }
}

void quickSort(int v[], int n, Estatisticas *e){

    quickRec(v,0,n-1,e);
}

/* =========================
   MERGE SORT
   ========================= */

void merge(int v[], int inicio, int meio, int fim, Estatisticas *e){

    int n1 = meio - inicio + 1;
    int n2 = fim - meio;

    int *L;
    int *R;

    int i,j,k;

    L = (int*) malloc(n1*sizeof(int));
    R = (int*) malloc(n2*sizeof(int));

    for(i=0;i<n1;i++)
        L[i] = v[inicio+i];

    for(j=0;j<n2;j++)
        R[j] = v[meio+1+j];

    i=0;
    j=0;
    k=inicio;

    while(i<n1 && j<n2){

        e->comparacoes++;

        if(L[i] <= R[j])
            v[k++] = L[i++];
        else
            v[k++] = R[j++];

        e->trocas++;
    }

    while(i<n1){
        v[k++] = L[i++];
        e->trocas++;
    }

    while(j<n2){
        v[k++] = R[j++];
        e->trocas++;
    }

    free(L);
    free(R);
}

void mergeRec(int v[], int inicio, int fim, Estatisticas *e){

    if(inicio < fim){

        int meio = (inicio + fim)/2;

        mergeRec(v,inicio,meio,e);
        mergeRec(v,meio+1,fim,e);

        merge(v,inicio,meio,fim,e);
    }
}

void mergeSort(int v[], int n, Estatisticas *e){

    mergeRec(v,0,n-1,e);
}

/* =========================
   ESCOLHA DO ALGORITMO
   ========================= */

void ordenar(int v[], int n, int opcao, Estatisticas *e){

    switch(opcao){

        case 1: bubbleSort(v,n,e); break;
        case 2: selectionSort(v,n,e); break;
        case 3: insertionSort(v,n,e); break;
        case 4: quickSort(v,n,e); break;
        case 5: mergeSort(v,n,e); break;

        default:
            printf("Opcao invalida\n");
    }
}

/* =========================
   MAIN
   ========================= */

int main(){

    int opcao,qtd,i;

    printf("Escolha o algoritmo:\n");
    printf("1 - Bubble Sort\n");
    printf("2 - Selection Sort\n");
    printf("3 - Insertion Sort\n");
    printf("4 - Quick Sort\n");
    printf("5 - Merge Sort\n");

    scanf("%d",&opcao);

    printf("\nQuantos valores deseja inserir? ");
    scanf("%d",&qtd);

    int *v;

    v = (int*) malloc(qtd*sizeof(int));

    Estatisticas est;

    for(i=0;i<qtd;i++){

        printf("\nDigite o valor: ");
        scanf("%d",&v[i]);

        resetarEstatisticas(&est);

        ordenar(v,i+1,opcao,&est);

        printf("Estrutura atual: ");
        imprimir(v,i+1);

        printf("Comparacoes: %lld\n",est.comparacoes);
        printf("Trocas/Movimentacoes: %lld\n",est.trocas);
    }

    free(v);

    return 0;
}
