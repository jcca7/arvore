#include <stdio.h>
#include <stdlib.h>
#include "bib.h"

No* inserir(No *raiz, Skill s){
	if (raiz == NULL){
        	No *novo = (No*) malloc(sizeof(No));
        	novo->info = s;
        	novo->esquerda = NULL;
        	novo->direita = NULL;
        	return novo;
    	}

    	if(s.id < raiz->info.id) {
        	raiz->esquerda = inserir(raiz->esquerda, s);
    	}else if(s.id > raiz->info.id) {
        	raiz->direita = inserir(raiz->direita, s);
    	}else{
        	printf("\nAviso: Essa habilidade ja esta desbloqueada!\n");
    	}

    	return raiz;
}

No* remover(No *raiz, int id){
	if (raiz == NULL){
        	printf("\nHabilidade ID %d não encontrada!\n", id);
        	return NULL;
    	}

    	if(id < raiz->info.id) {
        	raiz->esquerda = remover(raiz->esquerda, id);
    	}else if(id > raiz->info.id) {
        	raiz->direita = remover(raiz->direita, id);
    	}else{
        	if (raiz->esquerda == NULL && raiz->direita == NULL) {
            		free(raiz);
            		return NULL;
        	}
        	if (raiz->esquerda == NULL) {
            		No *temp = raiz->direita;
            		free(raiz);
            		return temp;
        	}
        	if (raiz->direita == NULL) {
            		No *temp = raiz->esquerda;
            		free(raiz);
            		return temp;
        	}
        	No *temp = raiz->direita;
        	while (temp->esquerda != NULL) {
            	temp = temp->esquerda;
        	}
        	raiz->info = temp->info;
        	raiz->direita = remover(raiz->direita, temp->info.id);
    	}
    	return raiz;
}

void imprimirLinhaTabela(Skill s) {
    printf("| %02d | %-20s | %-13s |\n", s.id, s.nome, s.tipo);
}

void preordem(No *raiz){
	if(raiz != NULL){
        	imprimirLinhaTabela(raiz->info);
        	preordem(raiz->esquerda);
        	preordem(raiz->direita);
    	}
}

void emordem(No *raiz){
    	if(raiz != NULL){
        	emordem(raiz->esquerda);
        	imprimirLinhaTabela(raiz->info);
        	emordem(raiz->direita);
    	}
}

void posordem(No *raiz){
    	if(raiz != NULL){
        	posordem(raiz->esquerda);
        	posordem(raiz->direita);
        	imprimirLinhaTabela(raiz->info);
    	}
}

void exibir(No *raiz){
    	printf("--- PERCURSO PRE-ORDEM (RAIZ -> ESQ -> DIR) ---\n");
    	printf("+----+----------------------+---------------+\n");
    	printf("| ID | SKILL                | TIPO          |\n");
    	printf("+----+----------------------+---------------+\n");
    	preordem(raiz);
    	printf("+----+----------------------+---------------+\n\n");

    	printf("--- PERCURSO EM-ORDEM (ESQ -> RAIZ -> DIR) ---\n");
    	printf("+----+----------------------+---------------+\n");
    	printf("| ID | SKILL                | TIPO          |\n");
    	printf("+----+----------------------+---------------+\n");
    	emordem(raiz);
    	printf("+----+----------------------+---------------+\n\n");

    	printf("--- PERCURSO POS-ORDEM (ESQ -> DIR -> RAIZ) ---\n");
    	printf("+----+----------------------+---------------+\n");
    	printf("| ID | SKILL                | TIPO          |\n");
    	printf("+----+----------------------+---------------+\n");
    	posordem(raiz);
    	printf("+----+----------------------+---------------+\n");
}

void mapa(No *raiz, int nivel, char *lado){
    	if(raiz == NULL)
		return;

    	for(int i = 0; i < nivel; i++){
        	printf("    ");
    	}

    	if(nivel == 0){
        	printf("[RAIZ] (%02d: %s)\n", raiz->info.id, raiz->info.nome);
    	}else{
        	printf("└──(%s)──▶ (%02d: %s)\n", lado, raiz->info.id, raiz->info.nome);
    	}

    	mapa(raiz->esquerda, nivel + 1, "ESQ");
    	mapa(raiz->direita, nivel + 1, "DIR");
}

void liberararvore(No *raiz){
    	if (raiz != NULL) {
        	liberararvore(raiz->esquerda);
        	liberararvore(raiz->direita);
        	free(raiz);
    	}
}

void salvar(No *raiz, FILE *fp){
    	if (raiz != NULL) {
        	fwrite(&(raiz->info), sizeof(Skill), 1, fp);
        	salvar(raiz->esquerda, fp);
        	salvar(raiz->direita, fp);
    	}
}

void salvararq(No *raiz){
    	FILE *fp = fopen("skilltree.bin", "wb");
    	if (fp == NULL)
		return;
    	salvar(raiz, fp);
    	fclose(fp);
}

No* carregar(){
    	FILE *fp = fopen("skilltree.bin", "rb");
    	if (fp == NULL)
		return NULL;

    	No *raiz = NULL;
    	Skill temp;
    	while (fread(&temp, sizeof(Skill), 1, fp) == 1) {
        	raiz = inserir(raiz, temp);
    	}
    	fclose(fp);
    	return raiz;
}

void menu() {
    	Skill skills[10] = {
        	{1,  "Golpe Rapido",      "Ataque"},
        	{2,  "Dash",              "Mobilidade"},
        	{3,  "Escudo Arcano",     "Defesa"},
        	{4,  "Bola de Fogo",      "Magia"},
        	{5,  "Passo Sombrio",     "Furtividade"},
        	{6,  "Cura Rapida",       "Suporte"},
        	{7,  "Furia Berserker",   "Passiva"},
        	{8,  "Raio em Cadeia",    "Magia"},
        	{9,  "Lamina Fantasma",   "Ataque"},
        	{10, "Meteoro",           "Ultimate"}
    	};

    	No *raiz = carregar();
    	int op, escolha, idRemover;

    	do {
        	system("clear");
        	printf("╔══════════════════════════════════════════════════╗\n");
        	printf("║            SKILL TREE - ARVORE BINARIA           ║\n");
        	printf("╠══════════════════════════════════════════════════╣\n");
        	printf("║ 1. Desbloquear Skill                             ║\n");
        	printf("║ 2. Resetar Skill (Remover No)                    ║\n");
        	printf("║ 3. Listar Percursos (Pre, Em e Pos-Ordem)        ║\n");
        	printf("║ 4. Visualizar Mapa da Skill Tree                 ║\n");
        	printf("║ 0. Salvar e Sair                                 ║\n");
        	printf("╚══════════════════════════════════════════════════╝\n");
        	printf("Escolha uma Opção: ");
        	scanf("%d", &op);

        switch (op) {
            	case 1:
                	system("clear");
                	printf("╔══════════════════════════════════════════════════╗\n");
                	printf("║         HABILIDADES DISPONIVEIS NO JOGO          ║\n");
                	printf("╠══════════════════════════════════════════════════╣\n");
                	for (int i = 0; i < 10; i++) {
                    		printf("║ %2d. [ID %02d] %-19s | %-13s ║\n",
                           	i + 1,
                           	skills[i].id,
                           	skills[i].nome,
                           	skills[i].tipo);
                	}
                	printf("╚══════════════════════════════════════════════════╝\n");
                	printf("Escolha a skill (1 a 10): ");
                	scanf("%d", &escolha);

                	if (escolha < 1 || escolha > 10) {
                    		printf("\nOpcao invalida!\n");
                	}else{
                    		Skill s = skills[escolha - 1];
                    		raiz = inserir(raiz, s);
                    		printf("\nSkill '%s' processada na arvore!\n", s.nome);
                	}
                	printf("\nPressione ENTER para continuar...");
                	getchar(); getchar();
                	break;

            	case 2:
                	system("clear");
                	printf("╔══════════════════════════════════════════════════╗\n");
                	printf("║            RESETAR SKILL (REMOVER NO)            ║\n");
                	printf("╚══════════════════════════════════════════════════╝\n\n");
                	if(raiz == NULL){
                		printf("Nenhuma skill desbloqueada!\n");
                	}else{
                    		printf("+----+----------------------+---------------+\n");
                    		printf("| ID | SKILL                | TIPO          |\n");
                    		printf("+----+----------------------+---------------+\n");
                    		emordem(raiz);
                    		printf("+----+----------------------+---------------+\n");

                    		printf("\nDigite o ID (1 a 10) da skill para remover: ");
                    		scanf("%d", &idRemover);
                    		raiz = remover(raiz, idRemover);
                    		printf("Operacao concluida!\n");
                	}
                	printf("\nPressione ENTER para continuar...");
                	getchar(); getchar();
                	break;

            	case 3:
                	system("clear");
                	printf("╔══════════════════════════════════════════════════╗\n");
                	printf("║      PERCURSOS DA ARVORE (TABELAS COMPLETAS)     ║\n");
                	printf("╚══════════════════════════════════════════════════╝\n\n");
                	if(raiz == NULL){
                    		printf("Nenhuma skill desbloqueada.\n");
                	}else{
                    		exibir(raiz);
                	}
                	printf("\nPressione ENTER para continuar...");
                	getchar(); getchar();
                	break;

            	case 4:
                	system("clear");
                	printf("╔══════════════════════════════════════════════════╗\n");
                	printf("║        MAPA DE PROGRESSAO DA SKILL TREE          ║\n");
                	printf("╚══════════════════════════════════════════════════╝\n\n");
                	if (raiz == NULL) {
                		printf("Arvore vazia.\n");
                	}else{
                    		mapa(raiz, 0, "");
                	}
                	printf("\nPressione ENTER para continuar...");
                	getchar(); getchar();
                	break;

            	case 0:
                	salvararq(raiz);
                	liberararvore(raiz);
                	printf("\nSkill Tree salva em 'skilltree.bin' e memoria liberada. Saindo...\n");
                	break;

            	default:
                	printf("\nOpcao invalida!\n");
                	printf("\nPressione ENTER para continuar...");
                	getchar(); getchar();
                	break;
        	}
	}while (op != 0);
}
