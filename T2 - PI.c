# include <stdio.h>
# include <stdlib.h>
# include <locale.h>
# include <time.h>
# define TAM 3
# define MOV 4
# define X 0
# define Y 1
# define FACIL1 4
# define FACIL2 8
# define MEDIO1 14
# define MEDIO2 18
# define DIFICIL 25


typedef struct puzzle{
    int tabuleiro[TAM][TAM];
    int posx;
    int posy;
    int g;
    int h;
    int ftotal;
}estado;

typedef struct no{
    estado *info;
    struct no *prox;
}no;

typedef struct lista{
    no *ini;
}lista;


lista* criaLista()
{
    lista *aux;
    aux = (lista*)malloc(sizeof(lista));
    aux->ini=NULL;
    return aux;
}

void inserirEstado (lista *l, estado *a)
{
    no *novo = (no*)malloc(sizeof(no));
    if (novo==NULL){
        printf("\nERRO DE MEMÓRIA");
        exit(0);
    }
    else{
        novo->info = a;
        novo->prox = NULL;
        no *ant = NULL, *atual = l->ini;
        while ((atual!=NULL) && (novo->info->ftotal >= atual->info->ftotal)){
            ant = atual;
            atual = atual->prox;
        }
        novo->prox = atual;
        if (ant==NULL){
            l->ini = novo;
        }
        else{
            ant->prox = novo;
        }

    }
}

estado* removerEstado (lista *l)
{
    no *aux;
    aux = l->ini;
    if (aux == NULL){
        printf("\n\nERRO! FILA VAZIA");
        return NULL;
    }
    else{
        estado *removido = aux->info;
        l->ini = aux->prox;
        free(aux);
        return removido;
    }
}

int movValido (estado *a, int m[][2], int num);

estado* novoEstado (estado *a, int m[][2], int num);

int verificarEstado (lista *l, estado *a);


void  Movimentar (estado *a, int m[][2], lista *futuro, lista *passado)
{
    for (int i=0; i<MOV; i++){
        int valido = movValido(a, m, i);
        if (valido == 0){
            continue;
        }
        else{
            estado *e = novoEstado(a, m, i);
            int n = verificarEstado(passado, e);
            if (n == 1){
                inserirEstado(futuro, e);
            }
            else {
                free (e);
            }
        }
    }
}


int movValido (estado *a, int m[][2], int num)
{
    int pos_x = a->posx + m[num][X];
    int pos_y = a->posy + m[num][Y];
    if ((pos_x == -1)||(pos_x == 3)){
        return 0;
    }
    else if ((pos_y == -1)||(pos_y == 3)){
        return 0;
    }
    return 1;
}

int calculoHeuristica (estado *a);

estado* novoEstado (estado *a, int m[][2], int num)
{
    estado *novo = (estado*)malloc(sizeof(estado));
    if (novo == NULL){
        printf("\nERRO DE MEMÓRIA");
        exit(0);
    }
    else{
        for (int i=0; i<TAM; i++){
            for (int j=0; j<TAM; j++){
                novo->tabuleiro[i][j] = a->tabuleiro[i][j];
            }
        }
        int novo_x = a->posx+m[num][X];
        int novo_y = a->posy+m[num][Y];
        int peca = a->tabuleiro[novo_x][novo_y];
        novo->tabuleiro[novo_x][novo_y] = 0;
        novo->tabuleiro[a->posx][a->posy] = peca;

        novo->posx = novo_x;
        novo->posy = novo_y;
        novo->g = a->g + peca;
        novo->h = calculoHeuristica(novo);
        novo->ftotal = novo->g + novo->h;
    }
    return novo;
}

void encontrarPos (int valor, int *linha, int *coluna);

int calculoHeuristica (estado *a)
{
    int dist_total = 0;
    for (int i=0; i<TAM; i++){
        for (int j=0; j<TAM; j++){
            int elemento = a->tabuleiro[i][j];
            if (elemento != 0){
                int poslinha, poscoluna, distx, disty;
                encontrarPos (elemento, &poslinha, &poscoluna) ;

                distx = poscoluna - j;
                if (distx<0){
                    distx = distx * -1;
                }
                disty = poslinha - i;
                if (disty<0){
                    disty = disty * -1;
                }
                dist_total = dist_total + ((distx + disty)*elemento);
            }
        }
    }
    return dist_total;
}

void encontrarPos (int valor, int *linha, int *coluna)
{
    int tab_inicial[TAM][TAM] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 0}
    };

    for (int i=0; i<TAM; i++){
        for (int j=0; j<TAM; j++){
            if (tab_inicial[i][j] == valor){
                *linha = i;
                *coluna = j;
            }
        }
    }
}

int tabuleirosIguais(int t1[][TAM], int t2[][TAM]) {
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            if (t1[i][j] != t2[i][j]){
                return 0;
            }
        }
    }
    return 1;
}

int verificarEstado (lista *l, estado *a)
{
    no *aux = l->ini;
    while (aux != NULL){
        int verifica = tabuleirosIguais(aux->info->tabuleiro, a->tabuleiro);
        if ((verifica == 1) && (aux->info->ftotal <= a->ftotal)){
            return 0;
        }
        aux = aux->prox;
    }
    return 1;
}


void sorteio (estado *e, int t[][2])
{
    int flag = 0;
    while (flag == 0){
        int num = rand();
        num = num % 8;
        num = num + 1;
        for (int i=0; i<TAM; i++){
            for (int j=0; j<TAM; j++){
                if ((e->tabuleiro[i][j] == num)&&(flag==0)){
                    int pos = rand();
                    pos = pos % 4;
                    int valido = movValido(e, t, pos);
                    if (valido == 1){
                        int novo_x = e->posx + t[pos][X];
                        int novo_y = e->posy + t[pos][Y];
                        int peca = e->tabuleiro[novo_x][novo_y];

                        e->tabuleiro[novo_x][novo_y] = 0;
                        e->tabuleiro[e->posx][e->posy] = peca;
                        e->posx = novo_x;
                        e->posy = novo_y;
                        flag = 1;
                    }
                }
            }
        }
    }
}

int destinoFinal (estado *objetivo, estado *e)
{
    for (int i=0; i<TAM; i++){
        for (int j=0; j<TAM; j++){
            if (e->tabuleiro[i][j]!=objetivo->tabuleiro[i][j]){
                return 0;
            }
        }
    }
    return 1;
}


void imprimeAtendido (estado *e)
{
    printf("\n\nATENDIDO:\n");
    for (int i=0; i<TAM; i++){
        printf("\n");
        for (int j=0; j<TAM; j++){
            printf("%d \t", e->tabuleiro[i][j]);
        }
    }
    printf("\n\nCusto real: %d", e->g);
    printf("\nCusto heuristica: %d", e->h);
    printf("\nCusto total: %d", e->ftotal);
}

void acharZero (estado *a, int *x, int *y)
{
    for (int i=0; i<TAM; i++){
        for (int j=0; j<TAM; j++){
            if (a->tabuleiro[i][j] == 0){
                *x = i;
                *y = j;
            }
        }
    }
}

int main ()
{
    setlocale(LC_ALL, "Portuguese");
    int mov[4][2] = {
        {-1, 0},
        {1, 0},
        {0, -1},
        {0, 1}
    };
    estado *obj = (estado*)malloc(sizeof(estado));
    estado *inicio = (estado*)malloc(sizeof(estado));
    if ((obj == NULL)||(inicio == NULL)){
        printf("\nERRO DE MEMÓRIA");
        exit(0);
    }
    int tab_inical[TAM][TAM] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 0}
    };
    for(int i = 0; i < TAM; i++) {
        for(int j = 0; j < TAM; j++) {
            obj->tabuleiro[i][j] = tab_inical[i][j];
        }
    }
    obj->posx = 2;
    obj->posy = 2;
    obj->g = 0;
    obj->h = 0;
    obj->ftotal = 0;


    srand(time(NULL));
    int op = -1;
    for(;;)
    {
        printf("\n\n\t    JOGO 8- PUZZLE \n");
        printf("\t------------------------\n");
        printf("\t| 1 - JOGO FÁCIL 1     |\n");
        printf("\t| 2 - JOGO FÁCIL 2     |\n");
        printf("\t| 3 - JOGO MÉDIO 1     |\n");
        printf("\t| 4 - JOGO MÉDIO 2     |\n");
        printf("\t| 5 - JOGO DIFÍCIL     |\n");
        printf("\t| 0 - PARAR DE JOGAR   |\n");
        printf("\t------------------------\n");
        printf("\n\nDigite sua opção: ");
        scanf("%d", &op);

        for (int i = 0; i < TAM; i++) {
            for (int j = 0; j < TAM; j++) {
                inicio->tabuleiro[i][j] = tab_inical[i][j];
            }
        }
        inicio->posx = 2;
        inicio->posy = 2;

        switch (op){
            case 1:
                for (int i=0; i<FACIL1; i++){
                    sorteio(inicio, mov);
                }
            break;
            case 2:
                for (int i=0; i<FACIL2; i++){
                    sorteio(inicio, mov);
                }
            break;
            case 3:
                for (int i=0; i<MEDIO1; i++){
                    sorteio(inicio, mov);
                }
            break;
            case 4:
                for (int i=0; i<MEDIO2; i++){
                    sorteio(inicio, mov);
                }
            break;
            case 5:
                for (int i=0; i<DIFICIL; i++){
                    sorteio(inicio, mov);
                }
            break;
            case 0:
                exit (0);
            break;
            default:
                printf("\nOPÇÃO INVÁLIDA!");
                printf("\nTENTE NOVAMENTE\n\n");
                system("pause");
                system("cls");
                continue;
        }
        int x, y;
        acharZero(inicio, &x, &y);
        inicio->posx = x;
        inicio->posy = y;
        inicio->g = 0;
        inicio->h = calculoHeuristica(inicio);
        inicio->ftotal = inicio->g + inicio->h;

        system("pause");
        system("cls");
        lista *abertos = criaLista();
        lista *fechados = criaLista();
        inserirEstado(abertos, inicio);

        clock_t t_ini, t_fim;
        double tempo_ms;

        int achar = 0, quant_visitados = 0;
        t_ini = clock();
        while (achar == 0){
            estado *atendido = removerEstado(abertos);
            quant_visitados++;
            if (atendido == NULL){
                break;
            }
            imprimeAtendido(atendido);
            int n = destinoFinal(obj, atendido);
            if (n == 0){
                inserirEstado(fechados, atendido);
                Movimentar(atendido, mov, abertos, fechados);
            }
            else{
                t_fim = clock();
                tempo_ms = ((double)(t_fim - t_ini) * 1000.0) / CLOCKS_PER_SEC;
                printf("\n\nOBJETIVO ENCONTRADO\n\n");
                printf("ESTADOS VISITADOS: %d\n\n", quant_visitados);
                printf("tempo: %.3f ms\n\n", tempo_ms);
                achar = 1;
                system("pause");
                system("cls");
            }
        }
    }


    return 0;
}
