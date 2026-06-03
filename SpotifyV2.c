#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MUSICAS 50
#define MAX_TAGS 6

typedef struct Musica {
    char nome[40];
    char artista[40];
    char tags[MAX_TAGS][25];
    int totalTags;
} Musica;

typedef struct No {
    Musica dado;
    struct No *proximo;
} No;

typedef struct Pilha {
    No *topo;
} Pilha;

typedef struct Fila {
    No *inicio;
    No *fim;
} Fila;


typedef struct NoAdj {
    int indice;
    struct NoAdj *proximo;
} NoAdj;


typedef struct Grafo {
    Musica musicas[MAX_MUSICAS];
    NoAdj *adjacencias[MAX_MUSICAS];
    int totalMusicas;
} Grafo;



void iniciaPilha(Pilha *p) { p->topo = NULL; }

void iniciaFila(Fila *f) { f->inicio = NULL; f->fim = NULL; }

void iniciaGrafo(Grafo *g) {
    g->totalMusicas = 0;
    for (int i = 0; i < MAX_MUSICAS; i++) g->adjacencias[i] = NULL;
}



void push(Pilha *p, Musica m) {
    No *novo = malloc(sizeof(No));
    if (novo != NULL) {
        novo->dado = m;
        novo->proximo = p->topo;
        p->topo = novo;
    } else printf("Erro ao alocar memoria!\n");
}

int pop(Pilha *p, Musica *m) {
    if (p->topo == NULL) return 0;
    No *removido = p->topo;
    *m = removido->dado;
    p->topo = removido->proximo;
    free(removido);
    return 1;
}



void enqueue(Fila *f, Musica m) {
    No *novo = malloc(sizeof(No));
    if (novo != NULL) {
        novo->dado = m;
        novo->proximo = NULL;
        if (f->inicio == NULL) f->inicio = novo;
        else f->fim->proximo = novo;
        f->fim = novo;
    } else printf("Erro ao alocar memoria!\n");
}

int dequeue(Fila *f, Musica *m) {
    if (f->inicio == NULL) return 0;
    No *removido = f->inicio;
    *m = removido->dado;
    f->inicio = removido->proximo;
    if (f->inicio == NULL) f->fim = NULL;
    free(removido);
    return 1;
}




int compartilhaTag(Musica *a, Musica *b) {
    for (int i = 0; i < a->totalTags; i++) {
        for (int j = 0; j < b->totalTags; j++) {
            if (strcmp(a->tags[i], b->tags[j]) == 0) return 1;
        }
    }
    return 0;
}

void inserirConexao(Grafo *g, int a, int b) {
    NoAdj *n1 = malloc(sizeof(NoAdj));
    n1->indice = b;
    n1->proximo = g->adjacencias[a];
    g->adjacencias[a] = n1;

    NoAdj *n2 = malloc(sizeof(NoAdj));
    n2->indice = a;
    n2->proximo = g->adjacencias[b];
    g->adjacencias[b] = n2;
}

int inserirMusica(Grafo *g, const char *nome, const char *artista,
                  const char *tags[], int numTags) {
    if (g->totalMusicas >= MAX_MUSICAS) {
        printf("\nBiblioteca cheia!\n");
        return -1;
    }
    int idx = g->totalMusicas;
    Musica *m = &g->musicas[idx];

    strncpy(m->nome, nome, sizeof(m->nome) - 1);
    m->nome[sizeof(m->nome) - 1] = '\0';
    strncpy(m->artista, artista, sizeof(m->artista) - 1);
    m->artista[sizeof(m->artista) - 1] = '\0';

    m->totalTags = (numTags < MAX_TAGS) ? numTags : MAX_TAGS;
    for (int i = 0; i < m->totalTags; i++) {
        strncpy(m->tags[i], tags[i], sizeof(m->tags[i]) - 1);
        m->tags[i][sizeof(m->tags[i]) - 1] = '\0';
    }

    g->adjacencias[idx] = NULL;
    g->totalMusicas++;


    for (int i = 0; i < idx; i++) {
        if (compartilhaTag(&g->musicas[i], &g->musicas[idx])) {
            inserirConexao(g, i, idx);
        }
    }
    return idx;
}

void exibirGrafo(Grafo *g) {
    if (g->totalMusicas == 0) {
        printf("\nBiblioteca vazia!\n");
        return;
    }
    printf("\n----- BIBLIOTECA (GRAFO) -----\n");
    for (int i = 0; i < g->totalMusicas; i++) {
        printf("[%d] %s - %s\n", i, g->musicas[i].nome, g->musicas[i].artista);
        printf("    Tags: ");
        for (int j = 0; j < g->musicas[i].totalTags; j++) {
            printf("#%s ", g->musicas[i].tags[j]);
        }
        printf("\n    Relacionadas: ");
        NoAdj *atual = g->adjacencias[i];
        if (atual == NULL) printf("(nenhuma)");
        while (atual != NULL) {
            printf("[%s] ", g->musicas[atual->indice].nome);
            atual = atual->proximo;
        }
        printf("\n");
    }
}


void recomendarPlaylist(Grafo *g, Fila *playlist, int inicio) {
    if (inicio < 0 || inicio >= g->totalMusicas) {
        printf("\nMusica invalida!\n");
        return;
    }

    int visitado[MAX_MUSICAS] = {0};
    int filaBFS[MAX_MUSICAS];
    int frente = 0, tras = 0;

    filaBFS[tras++] = inicio;
    visitado[inicio] = 1;

    printf("\n----- GERANDO PLAYLIST A PARTIR DE: %s -----\n",
        g->musicas[inicio].nome);

    while (frente < tras) {
        int atual = filaBFS[frente++];
        printf("Adicionada: %s - %s\n",
            g->musicas[atual].nome, g->musicas[atual].artista);
        enqueue(playlist, g->musicas[atual]);

        NoAdj *adj = g->adjacencias[atual];
        while (adj != NULL) {
            if (!visitado[adj->indice]) {
                visitado[adj->indice] = 1;
                filaBFS[tras++] = adj->indice;
            }
            adj = adj->proximo;
        }
    }
}



void carregarBancoExemplo(Grafo *g) {
    /* --- Cluster metal --- */
    const char *m1[]  = {"nu metal", "rap metal", "metal"};
    const char *m2[]  = {"hard rock", "heavy metal", "power ballad", "metal"};
    const char *m3[]  = {"thrash metal", "heavy metal", "metal"};
    /* --- Cluster rock --- */
    const char *m4[]  = {"progressive rock", "math rock", "instrumental rock", "rock"};
    const char *m5[]  = {"britpop", "alternative rock", "rock"};
    const char *m6[]  = {"alternative rock", "soft rock", "rock"};
    const char *m7[]  = {"classic rock", "soft rock", "rock"};
    const char *m8[]  = {"indie rock", "progressive rock", "alternative rock", "rock"};
    /* --- Cluster pop --- */
    const char *m9[]  = {"pop", "dance pop", "electropop"};
    const char *m10[] = {"pop", "dance pop", "arena pop"};
    const char *m11[] = {"pop", "dance pop", "electropop"};
    const char *m12[] = {"pop", "dance pop", "electropop", "synth pop"};
    const char *m13[] = {"city pop", "j-pop", "synth pop"};
    const char *m14[] = {"city pop", "j-pop"};
    const char *m15[] = {"k-pop", "pop", "dance pop"};
    const char *m16[] = {"k-pop", "pop", "bedroom pop"};

    inserirMusica(g, "Break Stuff",              "Limp Bizkit",        m1,  3);
    inserirMusica(g, "Gunslinger",               "Avenged Sevenfold",  m2,  4);
    inserirMusica(g, "One",                      "Metallica",          m3,  3);
    inserirMusica(g, "Ego Death",                "Polyphia",           m4,  4);
    inserirMusica(g, "Don't Look Back in Anger", "Oasis",              m5,  3);
    inserirMusica(g, "Maybe Tomorrow",           "Stereophonics",      m6,  3);
    inserirMusica(g, "Hotel California",         "Eagles",             m7,  3);
    inserirMusica(g, "Lady Bird",                "Nouvelle Story",     m8,  4);
    inserirMusica(g, "Teenage Dream",            "Katy Perry",         m9,  3);
    inserirMusica(g, "Hot N Cold",               "Katy Perry",         m10, 3);
    inserirMusica(g, "Bad Romance",              "Lady Gaga",          m11, 3);
    inserirMusica(g, "Judas",                    "Lady Gaga",          m12, 4);
    inserirMusica(g, "Plastic Love",             "Mariya Takeuchi",    m13, 3);
    inserirMusica(g, "Stay With Me",             "Miki Matsubara",     m14, 2);
    inserirMusica(g, "Super Shy",                "NewJeans",           m15, 3);
    inserirMusica(g, "Ditto",                    "NewJeans",           m16, 3);

    printf("\nBanco carregado: 16 musicas com conexoes automaticas por tag!\n");
}



void adicionarMusicaInterativa(Grafo *g) {
    char nome[40], artista[40];
    char tagsBuf[MAX_TAGS][25];
    const char *tagsPtr[MAX_TAGS];
    int n;

    printf("\n Nome da musica: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';

    printf(" Nome do artista: ");
    fgets(artista, sizeof(artista), stdin);
    artista[strcspn(artista, "\n")] = '\0';

    printf(" Quantas tags (max %d): ", MAX_TAGS);
    scanf("%d", &n);
    getchar();
    if (n > MAX_TAGS) n = MAX_TAGS;
    if (n < 0) n = 0;

    for (int i = 0; i < n; i++) {
        printf("  Tag %d: ", i + 1);
        fgets(tagsBuf[i], sizeof(tagsBuf[i]), stdin);
        tagsBuf[i][strcspn(tagsBuf[i], "\n")] = '\0';
        tagsPtr[i] = tagsBuf[i];
    }

    inserirMusica(g, nome, artista, tagsPtr, n);
    printf("\nMusica adicionada!\n");
}



int main() {
    Pilha historico;
    Fila playlist;
    Grafo biblioteca;
    iniciaPilha(&historico);
    iniciaFila(&playlist);
    iniciaGrafo(&biblioteca);

    int opt;
    do {
        printf("\n----- SPOTIFY -----");
        printf("\n 1- Adicionar musica na biblioteca");
        printf("\n 2- Exibir biblioteca (grafo)");
        printf("\n 3- Gerar playlist a partir de uma musica");
        printf("\n 4- Tocar proxima");
        printf("\n 5- Voltar musica");
        printf("\n 6- Carregar banco de exemplo");
        printf("\n 7- Sair");
        printf("\n -------------------\n Escolha: ");
        scanf("%d", &opt);
        getchar();

        switch (opt) {
            case 1:
                adicionarMusicaInterativa(&biblioteca);
                break;
            case 2:
                exibirGrafo(&biblioteca);
                break;
            case 3: {
                int idx;
                exibirGrafo(&biblioteca);
                printf("\n Indice da musica base: ");
                scanf("%d", &idx);
                getchar();
                recomendarPlaylist(&biblioteca, &playlist, idx);
                break;
            }
            case 4: {
                Musica tocando;
                if (dequeue(&playlist, &tocando)) {
                    printf("\nTocando: %s - %s\n", tocando.nome, tocando.artista);
                    push(&historico, tocando);
                } else printf("\nFim da playlist!\n");
                break;
            }
            case 5: {
                Musica anterior;
                if (pop(&historico, &anterior))
                    printf("\nVoltando para: %s - %s\n", anterior.nome, anterior.artista);
                else
                    printf("\nNao ha musicas no historico!\n");
                break;
            }
            case 6:
                carregarBancoExemplo(&biblioteca);
                break;
            case 7:
                printf("\n...SAINDO\n");
                break;
            default:
                printf("\nOpcao invalida!\n");
                break;
        }
    } while (opt != 7);

    return 0;
}
