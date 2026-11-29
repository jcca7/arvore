typedef struct{
	int id;
    	char nome[30];
    	char tipo[20];
}Skill;

typedef struct No{
	Skill info;
    	struct No *esquerda;
    	struct No *direita;
}No;

No* inserir(No *raiz, Skill s);
No* remover(No *raiz, int id);

void preordem(No *raiz);
void emordem(No *raiz);
void posordem(No *raiz);
void exibir(No *raiz);

void mapa(No *raiz, int nivel, char *lado);
void liberararvore(No *raiz);

void salvar(No *raiz, FILE *fp);
void salvararq(No *raiz);
No* carregar();

void menu();

