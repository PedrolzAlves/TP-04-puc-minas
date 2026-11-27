#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#define MAX 100

// Definindo as structs de veículo e data
typedef struct{
    int ano;
    int mes;
    int dia;
} Data;

typedef struct{
    int id;
    char marca[MAX];
    char modelo[MAX];
    int ano;
    char categoria[MAX];
    char combustivel[2][MAX]; 
    int cilindros;
    double cilindrada;
    char transmissao[MAX];
    char tracao[MAX];
    double consumoCidade;
    double consumoEstrada;
    double co2;
    bool turbo;
    Data dataRegistro;
} Veiculo;


void formatVeiculo(Veiculo c, char *resultado);


typedef struct No{
    Veiculo veiculo;
    struct No *esq;
    struct No *dir;
    bool cor;
} No;

No* novoNo(Veiculo v, bool cor){
    No *novo = (No*) malloc(sizeof(No));
    if(novo == NULL){
        printf("Erro ao alocar memoria para o no\n");
        exit(1);
    }
    novo->veiculo = v;
    novo->esq = NULL;
    novo->dir = NULL;
    novo->cor = cor;
    return novo;
}

No* raiz;

void start(){
    raiz = NULL;
}

int comparar(Veiculo a, Veiculo b){
    return strcmp(a.modelo, b.modelo);
}

bool pesquisar(char *modelo){
    No *i = raiz;
    while(i != NULL){
        int cmp = strcmp(modelo, i->veiculo.modelo);
        if(cmp == 0) return true;
        i = (cmp < 0) ? i->esq : i->dir;
    }
    return false;
}


// Rotacoes
No* rotacaoDir(No *no){
    No *noEsq = no->esq;
    No *noEsqDir = noEsq->dir;
    noEsq->dir = no;
    no->esq = noEsqDir;
    return noEsq;
}

No* rotacaoEsq(No *no){
    No *noDir = no->dir;
    No *noDirEsq = noDir->esq;
    noDir->esq = no;
    no->dir = noDirEsq;
    return noDir;
}

No* rotacaoDirEsq(No *no){
    no->dir = rotacaoDir(no->dir);
    return rotacaoEsq(no);
}

No* rotacaoEsqDir(No *no){
    no->esq = rotacaoEsq(no->esq);
    return rotacaoDir(no);
}


void balancear(No *bisavo, No *avo, No *pai, No *i){
    if(pai->cor == true){
        if(comparar(pai->veiculo, avo->veiculo) > 0){ // rotacao a esquerda ou direita-esquerda
            if(comparar(i->veiculo, pai->veiculo) > 0){
                avo = rotacaoEsq(avo);
            } else {
                avo = rotacaoDirEsq(avo);
            }
        } else {                                      // rotacao a direita ou esquerda-direita
            if(comparar(i->veiculo, pai->veiculo) < 0){
                avo = rotacaoDir(avo);
            } else {
                avo = rotacaoEsqDir(avo);
            }
        }

        if(bisavo == NULL){
            raiz = avo;
        } else if(comparar(avo->veiculo, bisavo->veiculo) < 0){
            bisavo->esq = avo;
        } else {
            bisavo->dir = avo;
        }

        avo->cor = false;
        avo->esq->cor = avo->dir->cor = true;
    }
}


void inserirRec(Veiculo v, No *bisavo, No *avo, No *pai, No *i){
    if(i == NULL){
        if(comparar(v, pai->veiculo) < 0){
            i = pai->esq = novoNo(v, true);
        } else {
            i = pai->dir = novoNo(v, true);
        }
        if(pai->cor == true){
            balancear(bisavo, avo, pai, i);
        }
    } else {

        if(i->esq != NULL && i->dir != NULL && i->esq->cor == true && i->dir->cor == true){
            i->cor = true;
            i->esq->cor = i->dir->cor = false;
            if(i == raiz){
                i->cor = false;
            } else if(pai->cor == true){
                balancear(bisavo, avo, pai, i);
            }
        }

        int cmp = comparar(v, i->veiculo);
        if(cmp < 0){
            inserirRec(v, avo, pai, i, i->esq);
        } else if(cmp > 0){
            inserirRec(v, avo, pai, i, i->dir);
        }

    }
}

void inserir(Veiculo v){
    // Arvore vazia
    if(raiz == NULL){
        raiz = novoNo(v, false);

    // Um elemento
    } else if(raiz->esq == NULL && raiz->dir == NULL){
        int cmp = comparar(v, raiz->veiculo);
        if(cmp == 0) return; // repetido
        if(cmp < 0){
            raiz->esq = novoNo(v, false);
        } else {
            raiz->dir = novoNo(v, false);
        }

    } else if(raiz->esq == NULL){
        if(comparar(v, raiz->veiculo) == 0 || comparar(v, raiz->dir->veiculo) == 0) return;

        if(comparar(v, raiz->veiculo) < 0){
            raiz->esq = novoNo(v, false);
        } else if(comparar(v, raiz->dir->veiculo) < 0){
            raiz->esq = novoNo(raiz->veiculo, false);
            raiz->veiculo = v;
        } else {
            raiz->esq = novoNo(raiz->veiculo, false);
            raiz->veiculo = raiz->dir->veiculo;
            raiz->dir->veiculo = v;
        }
        raiz->esq->cor = raiz->dir->cor = false;

    } else if(raiz->dir == NULL){
        if(comparar(v, raiz->veiculo) == 0 || comparar(v, raiz->esq->veiculo) == 0) return;

        if(comparar(v, raiz->veiculo) > 0){
            raiz->dir = novoNo(v, false);
        } else if(comparar(v, raiz->esq->veiculo) > 0){
            raiz->dir = novoNo(raiz->veiculo, false);
            raiz->veiculo = v;
        } else {
            raiz->dir = novoNo(raiz->veiculo, false);
            raiz->veiculo = raiz->esq->veiculo;
            raiz->esq->veiculo = v;
        }
        raiz->esq->cor = raiz->dir->cor = false;

    } else {
        inserirRec(v, NULL, NULL, NULL, raiz);
    }
    raiz->cor = false;
}

void buscar(char *modelo){
    printf("raiz ");
    No *i = raiz;
    while(i != NULL){
        int cmp = strcmp(modelo, i->veiculo.modelo);
        if(cmp == 0){
            printf("SIM\n");
            return;
        }
        if(cmp < 0){
            printf("esq ");
            i = i->esq;
        } else {
            printf("dir ");
            i = i->dir;
        }
    }
    printf("NAO\n");
}

void mostrarOrdemRecursivo(No *no){
    if(no != NULL){
        mostrarOrdemRecursivo(no->esq);
        char resultado[1024];
        formatVeiculo(no->veiculo, resultado);
        printf("%s\n", resultado);
        mostrarOrdemRecursivo(no->dir);
    }
}

void mostrarOrdem(){
    mostrarOrdemRecursivo(raiz);
}



//-----------------------------------
// Funções para a data:
Data parseData(char *s){
    Data novaData = {0, 0, 0};
    if (s) {
        sscanf(s, "%d-%d-%d", &novaData.ano, &novaData.mes, &novaData.dia);
    }
    return novaData;
}

void formatData(Data d, char *buffer){
    sprintf(buffer, "%02d/%02d/%04d", d.dia, d.mes, d.ano);
}

//-----------------------------------
// Funcoes do veiculo
Veiculo parseVeiculo(char* s){
    Veiculo v;
    memset(&v, 0, sizeof(Veiculo));
    int qtdComb = 0;

    char *token;
    char tempCombustivel[MAX * 2] = "";
    
    token = strtok(s, ",");
    if(token) v.id = atoi(token);
    
    token = strtok(NULL, ",");
    if(token) strcpy(v.marca, token);
    
    token = strtok(NULL, ",");
    if(token) strcpy(v.modelo, token);
    
    token = strtok(NULL, ",");
    if(token) v.ano = atoi(token);

    token = strtok(NULL, ",");
    if(token) strcpy(v.categoria, token);

    
    token = strtok(NULL, ",");
    if(token) strcpy(tempCombustivel, token);

    token = strtok(NULL, ",");
    if(token) v.cilindros = atoi(token); 

    token = strtok(NULL, ",");
    if(token) v.cilindrada = atof(token);

    token = strtok(NULL, ",");
    if(token) strcpy(v.transmissao, token);

    token = strtok(NULL, ",");
    if(token) strcpy(v.tracao, token);

    token = strtok(NULL, ",");
    if(token) v.consumoCidade = atof(token);

    token = strtok(NULL, ",");
    if(token) v.consumoEstrada = atof(token);

    token = strtok(NULL, ",");
    if(token) v.co2 = atof(token);

    token = strtok(NULL, ",");
    if(token){
        
        token[strcspn(token, "\r\n")] = '\0';
        if(strcmp(token, "true") == 0)
            v.turbo = true;
        else
            v.turbo = false;   
    }
    
    token = strtok(NULL, ",");
    if(token) {
        token[strcspn(token, "\r\n")] = '\0';
        v.dataRegistro = parseData(token);
    }

    
    if (strlen(tempCombustivel) > 0) {
        char *token2 = strtok(tempCombustivel, ";");
        while(token2 != NULL && qtdComb < 2){
            token2[strcspn(token2, "\r\n")] = '\0'; 
            if (strlen(token2) > 0) {
                strcpy(v.combustivel[qtdComb], token2);
                qtdComb++;
            }
            token2 = strtok(NULL, ";");
        }
    }
    
    return v;   
}

void formatVeiculo(Veiculo c, char *resultado) {
    char combustivelForm[70];
    char dataForm[12];
    int posicao = 0;

    posicao += sprintf(&combustivelForm[posicao], "[");
    for (int i = 0; i < 2; i++) {
        if (c.combustivel[i][0] == '\0') {
            break;
        }
        
        if (i == 0 && c.combustivel[1][0] != '\0') {
            posicao += sprintf(&combustivelForm[posicao], "%s,", c.combustivel[i]);
        } else {
            posicao += sprintf(&combustivelForm[posicao], "%s", c.combustivel[i]);
        }
    }
    sprintf(&combustivelForm[posicao], "]");
    
    formatData(c.dataRegistro, dataForm);
    
    sprintf(resultado, 
        "[%d ## %s ## %s ## %d ## %s ## %s ## %d ## %.1f ## %s ## %s ## %.2f ## %.2f ## %.1f ## %s ## %s]", 
        c.id, c.marca, c.modelo, c.ano, c.categoria, combustivelForm, 
        c.cilindros, c.cilindrada, c.transmissao, c.tracao, 
        c.consumoCidade, c.consumoEstrada, c.co2, 
        c.turbo ? "true" : "false", dataForm
    );
}

//-----------------------------------
// funcoes do csv
int contarLinhas(char* caminhoArquivo){
    FILE *arq = fopen(caminhoArquivo, "r");
    if(arq == NULL){
        printf("Erro ao abrir o arquivo\n");
        return 0;
    }

    int sizeof_linha = 0;
    int linhas = 0;
    char c;
    while((c = fgetc(arq)) != EOF ){
        if(c == '\n'){
            linhas++;
        }
    }
    fclose(arq);
    return linhas;
}

Veiculo* lerCsv(char *caminhoArquivo, int *n){
    int numLinhas = contarLinhas(caminhoArquivo);
    if(numLinhas < 1){
        *n = 0;
        return NULL;
    }

    *n = numLinhas - 1; 

    Veiculo *veiculos = (Veiculo*) malloc((*n) * sizeof(Veiculo));
    if(veiculos == NULL){
        *n = 0;
        return NULL;
    }

    FILE *arquivo = fopen(caminhoArquivo, "r");
    if(arquivo == NULL){
        free(veiculos);
        *n = 0;
        return NULL;
    }

    char linha[1024];
    fgets(linha, sizeof(linha), arquivo); // Pula linha de cabeçalho
    
    int i = 0;
    while(fgets(linha, sizeof(linha), arquivo) != NULL && i < (*n)){
        veiculos[i] = parseVeiculo(linha);
        i++;
    }

    fclose(arquivo);
    return veiculos;
}

void liberarArvore(No *no){
    if(no != NULL){
        liberarArvore(no->esq);
        liberarArvore(no->dir);
        free(no);
    }
}

int main(){
    char *caminhoCSV = "/tmp/veiculos.csv";
    int n = 0;
    Veiculo *veiculos = lerCsv(caminhoCSV, &n);

    if(veiculos == NULL) {
        printf("Nenhum veiculo carregado.\n");
        return 1;
    }

    int procurado;

    start();

    while(scanf("%d", &procurado) == 1 && procurado != -1){
        for(int i = 0; i < n; i++){
            if(veiculos[i].id == procurado){
                inserir(veiculos[i]);
                break; 
            }
        }
    }
    char modelo[MAX];
    while(scanf(" %[^\n]", modelo) == 1){
        modelo[strcspn(modelo, "\r")] = '\0'; 
        if(strcmp(modelo, "FIM") == 0) break;
        buscar(modelo);
    }
    mostrarOrdem();
    liberarArvore(raiz);
    raiz = NULL;
    free(veiculos);
    return 0;
}

