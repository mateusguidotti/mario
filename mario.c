#include<stdio.h>
#include<stdlib.h>

//struct dos personagens
typedef struct{
	char nome[50];
	int velocidade;
	int manobrabilidade;
	int poder;
}Personagem;

//função para exibir o menu de opççoes para o usuário escolher seu personagem ou personagem adversário
void menu(Personagem *char_vetor, char mensagem[100]);

//função para pegar o personagem esoclhido pelo usuário (tanto o dele quanto o adversário).
int pegar_personagem(int invalid_char);

//função que vai sortear os segmentos da pista
void rodada(int n_rodada, Personagem personagem, Personagem adversario, int *pontos_personagem, int *pontos_adversario);


//função principal (main)
int main(){
	//Vetores e variáveis
	Personagem personagens[6] = {
	{"Mario", 4, 3, 3},
	{"Peach", 3, 4, 2},
	{"Yoshi", 2, 4, 3},
	{"Bowser", 5, 2, 5},
	{"Luigi", 3, 4, 4},
	{"Donkey Kong", 2, 2, 5}
	};
	
	int i; //variavel dos for porque não dá definir ela dentro do for nesse dev c++ bugado
	int a; //variavel utilizada só para pedir um scanf na linha 50 e dar um delay para não gerar um número igual no rand em todas as rodadas;
	int personagem_selecionado;
	int adversario_selecionado;
	int pontos_personagem = 0;
	int pontos_adversario = 0;

	srand(time(NULL)); 
	
	
	
	//exibe o menu e pega o personagem e o adversário
	menu(personagens, "Selecione seu personagem: ");
	personagem_selecionado = pegar_personagem(-1);
	menu(personagens, "Selecione seu adversário: ");
	adversario_selecionado = pegar_personagem(personagem_selecionado);
	
	for(i = 1; i < 6; i++){
		rodada(i, personagens[personagem_selecionado], personagens[adversario_selecionado], &pontos_personagem, &pontos_adversario);
		
		if(i < 5) 
		{
			printf("Digite 1 para prosseguir para a próxima rodada: ");
		} else {
			printf("Digite 1 para ver o resultado final da corrida: ");
		};
		scanf("%d", &a);
	}
	
	system("cls");
	printf("RESULTADO FINAL\n==========================\n\n");
	printf("Pontos %s: %d\n", personagens[personagem_selecionado].nome, pontos_personagem);
	printf("Pontos %s: %d\n\n", personagens[adversario_selecionado].nome, pontos_adversario);
	if(pontos_personagem > pontos_adversario){
		printf("Vencedor: %s", personagens[personagem_selecionado].nome);
	} else if (pontos_personagem < pontos_adversario){
		printf("Vencedor: %s", personagens[adversario_selecionado].nome);
	} else {
		printf("O jogo empatou!");
	}
}

//função para exibir o menu de opções para o usuário escolher seu personagem ou personagem adversário
void menu(Personagem *char_vetor, char mensagem[100]){
	printf("%s\n------------------------\n", mensagem);
	
	int i;
	for(i = 0; i < 6; i++){
		printf("%d - %s\n", i+1, char_vetor[i].nome);
	}
};

//função para pegar o personagem escolhido pelo usuário (tanto o dele quanto o adversário).
int pegar_personagem(int invalid_char){
	int a;
	scanf("%d", &a);
	
	while(a < 1 || a > 6){
		printf("Personagem escolhido não existe, selecione um personagem válido:\n");
		scanf("%d", &a);
	}
	
	while(a == invalid_char+1){
		printf("\nO personagem escholido já foi selecionado, escolha outro personagem:\n");
		scanf("%d", &a);
	}
	system("cls");
	return a-1;
};

void rodada(int n_rodada, Personagem personagem, Personagem adversario, int *pontos_personagem, int *pontos_adversario){
	system("cls");
	printf("RODADA: %d\n==========================\n\n", n_rodada);
	int seg_pista = rand() % 3;    
	int pt_personagem_rodada;
	int pt_adversario_rodada;
	int i; //variável que será utilizada para armazenar o sorteio do dado pelo rand

	switch(seg_pista){
		case 0:
			{
				printf("Segmento: Reta");
				
				i = (rand() % 6) + 1;
				pt_personagem_rodada = personagem.velocidade + i;
				printf("\nPontos do seu personagem (%s): %d", personagem.nome, pt_personagem_rodada);
				
				i = (rand() % 6) + 1;
				pt_adversario_rodada = adversario.velocidade + i;
				printf("\nPontos do seu oponente (%s): %d\n\n", adversario.nome, pt_adversario_rodada);
				
				if(pt_personagem_rodada > pt_adversario_rodada) {
					printf("==========================\nGanhador: %s\n==========================", personagem.nome);
					*pontos_personagem += 1;
				} else if (pt_personagem_rodada < pt_adversario_rodada) {
					printf("==========================\nGanhador: %s\n==========================", adversario.nome);
					*pontos_adversario += 1;
				} else{
					printf("==========================\nEssa rodada empatou!\n==========================");
				}
				printf("\n\n");
				}
			break;
		case 1:
			{
				printf("Segmento: Curva");
				
				i = (rand() % 6) + 1;
				pt_personagem_rodada = personagem.manobrabilidade + i;
				printf("\nPontos do seu personagem (%s): %d", personagem.nome, pt_personagem_rodada);
				
				i = (rand() % 6) + 1;
				pt_adversario_rodada = adversario.manobrabilidade + i;
				printf("\nPontos do seu oponente (%s): %d\n\n", adversario.nome, pt_adversario_rodada);
				
				if(pt_personagem_rodada > pt_adversario_rodada) {
					printf("==========================\nGanhador: %s\n==========================", personagem.nome);
					*pontos_personagem += 1;
				} else if (pt_personagem_rodada < pt_adversario_rodada) {
					printf("==========================\nGanhador: %s\n==========================", adversario.nome);
					*pontos_adversario += 1;
				} else{
					printf("==========================\nEssa rodada empatou!\n==========================");
				}
				printf("\n\n");
			}
			break;
		case 2:
			{
				printf("Segmento: Confronto");
				
				i = (rand() % 6) + 1;
				pt_personagem_rodada = personagem.poder + i;
				printf("\nPontos do seu personagem (%s): %d", personagem.nome, pt_personagem_rodada);
				
				i= (rand() % 6) + 1;
				pt_adversario_rodada = adversario.poder + i;
				printf("\nPontos do seu oponente: (%s): %d\n\n", adversario.nome, pt_adversario_rodada);
				
				if(pt_personagem_rodada > pt_adversario_rodada){
					printf("==========================\nGanhador: %s\n==========================", personagem.nome);
					if(*pontos_adversario > 0){
						*pontos_adversario -= 1;
					}
				} else if (pt_personagem_rodada < pt_adversario_rodada){
					printf("==========================\nGanhador: %s\n==========================", adversario.nome);
					if(*pontos_personagem > 0){
						*pontos_personagem -= 1;
					}
				} else {
					printf("==========================\nEssa rodada empatou!\n==========================");
				}
				printf("\n\n");
				break;
			}
		default:
			break;
	}
};

