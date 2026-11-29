#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// Alunos: Lorenzo dos Passos Broch, KauÃª Vexani da Silva e Pedro Henrique da Silva.
//// Projeto Agenda de Contatos.
	
// Area de Funcoes:
int addContact(char contacts[1][3][50], char name[50]) {
	for(int i = 0; i < 1; i++){
		for(int y = 0; y < 3; y++) {
			if (contacts[i][y][0] == '\0') {
                strcpy(contacts[i][y], name);
                printf("Contato salvo na posicao [%i][%i] \n", i, y);
                return 1;
			}
		}
	}
	return 0;
}

int displayContact();

int deleteContact();
// ------------------------------------------------

// Main
int main(void){
	char contacts[1][3][50] = {0};
	char name[50];
	int choice; 
	int flag;
	
	flag = 0;
	
	while (flag != 1) {
		printf("[1] Adicionar Contato \n");
		printf("[2] Consultar Contatos \n");
		printf("[3] Excluir Contato \n");
		printf("[4] Sair do programa \n");
		printf("Escolha uma opcao (apenas numeros): \n");
		scanf("%i", &choice);
		
		switch (choice) {
			
			case 1:
				printf("Digite o nome do novo contato: ");
				scanf(" %49s", name);
				
				if(!addContact(contacts, name)) { 											// Chama a função e checa o retorno, se não retornar nada, ou seja nenhum espaço foi preenchido pois já estavam todos ocupados, ele retorna a mensagem de erro.
					printf("Agenda de Contatos cheia! Tente excluir algum contato... \n");
				}
				break;
			case 2:
				// Visualizar 
			break;
			case 3:
				// Excluir linha
				break;
				
			case 4:
				printf("Encerrando o programa...");
				flag = 1;
				break;
			default:
				printf("Opcao invalida! Selecione novamente! \n");
				break;
		}
	};
	return 0;	
}
