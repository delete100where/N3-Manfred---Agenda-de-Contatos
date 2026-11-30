#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Aluno: Lorenzo dos Passos Broch
// Projeto Agenda de Contatos.
	
#define MAX_CONTACTS 3

// CORES (codigos ANSI, Windows, Linux e Mac):
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"

// ESTRUTURA DO CONTATO:
typedef struct {
	char name[50];
	char phone[20];
} Contact;

// Area de Funcoes:

//Adicionar Contato
int addContact(Contact contacts[], char name[], char phone[]) {
	for (int i = 0; i < MAX_CONTACTS; i++) {
		if (contacts[i].name[0] == '\0') { // Confere se a primeira do nome é o fim da string, se for, ela esta vazia.
			strcpy(contacts[i].name, name);
			strcpy(contacts[i].phone, phone);
			printf(GREEN "Contato salvo na posicao [%i] \n" RESET, i);
			return 1;
		}
	}
	return 0;
}

// listar Contato
int displayContact(Contact contacts[]) {
	int count = 0;
	
	for (int i = 0; i < MAX_CONTACTS; i++) {
		if (contacts[i].name[0] != '\0') {     // só imprime posições ocupadas
			printf("=========== \n");
			printf(" Nome: %s | Telefone: %s \n", contacts[i].name, contacts[i].phone);
			printf("=========== \n");
			count++;
		}
	}
	return count;                              // count pra retornar algo
};

// Listar por nome
int searchContactByName(Contact contacts[], char nameSearch[]) {
	int count = 0;
	
	for (int i = 0; i < MAX_CONTACTS; i++) {
		if ( contacts[i].name[0] != '\0' && strstr(contacts[i].name, nameSearch) != NULL ) { // strstr pesquisa string dentro da string no meu vetor
			printf("Contato achado na posicao %i! \n", i);
			printf("=========== \n");
			printf(" Nome: %s |", contacts[i].name);
			printf(" Telefone: %s \n", contacts[i].phone);
			printf("=========== \n");
			count ++;
		} 
	}
	return count;
};

// Checa duplicatas
int checkDup(Contact contacts[], char name[], char phone[]) {
	for (int i = 0; i < MAX_CONTACTS; i++) {
		if (strcmp(contacts[i].name, name) == 0 && strcmp(contacts[i].phone, phone) == 0) { // strcmp semelhante ao strstr, mas compara a string inteira
			return i;
		}
	}
	return -1;             
}

// Deletar
int deleteContact(Contact contacts[], char name[], char phone[]) {
	for (int i = 0; i < MAX_CONTACTS; i++) {
		if (strcmp(contacts[i].name, name) == 0 && strcmp(contacts[i].phone, phone) == 0) {
			contacts[i].name[0] = '\0';
			contacts[i].phone[0] = '\0';
			printf(GREEN "Contato excluido com sucesso! \n" RESET);
			return 1;
		}
	}
	return 0;
};
// ------------------------------------------------

// Main
int main(void){
	Contact contacts[MAX_CONTACTS] = {0}; // campos zerados do vetor, Contact é seu tipo
	char name[50];
	char phone[20];
	int choice; 
	int flag;
	
	flag = 0;

	system(""); // faz o terminal do Windows aceitar as cores ANSI

	printf(CYAN BOLD "==============================\n");
	printf("      AGENDA DE CONTATOS      \n");
	printf("==============================\n" RESET);
	
	while (flag != 1) {
		printf(YELLOW "[1]" RESET " Adicionar Contato \n");
		printf(YELLOW "[2]" RESET " Listar contatos \n");
		printf(YELLOW "[3]" RESET " Consultar Contato por nome \n");
		printf(YELLOW "[4]" RESET " Excluir Contato \n");
		printf(YELLOW "[5]" RESET " Sair do programa \n");
		printf(BOLD "Escolha uma opcao (apenas numeros): \n" RESET);
		scanf("%i", &choice);
		
		switch (choice) {
			
			case 1:
				// Cadastrar
				printf("Digite o nome do novo contato: ");
				scanf(" %49s", name);
				printf("Digite o telefone do novo contato: ");
				scanf(" %19s", phone);
				
				if (checkDup(contacts, name, phone) != -1) {
					printf(RED "Esse contato ja existe na lista de contatos! \n" RESET);
				}
				else if (!addContact(contacts, name, phone)) { 											 // Chama a função e checa o retorno, se não retornar nada (0), ou seja nenhum espaço foi preenchido pois já estavam todos ocupados, ele retorna a mensagem de erro.
					printf(RED "Agenda de Contatos cheia! Tente excluir algum contato... \n" RESET);
				}
				break;
			case 2:
				// Listar contatos
				
				if (!displayContact(contacts)) { 									
					printf(YELLOW "Agenda de Contatos vazia! Tente cadastrar algum contato... \n" RESET);
				}
				break;
			case 3:
				// Procurar por nome
				printf("Digite o nome do contato que deseja pesquisar: ");
				scanf(" %49s", name);
				
				if (!searchContactByName(contacts, name)) {
					printf(YELLOW "Nenhum contato encontrado com \"%s\". \n" RESET, name);
				}

				break;
			case 4:
				// Excluir Contato
				printf("Digite o nome do contato que deseja excluir: ");
				scanf(" %49s", name);
				printf("Digite o numero do contato que deseja excluir: ");
				scanf(" %19s", phone);
				
				if (!deleteContact(contacts, name, phone)) {
					printf(RED "Contato inexistente! Tente novamente! \n" RESET);
				}
				break;
				
			case 5:
				printf(CYAN "Encerrando o programa..." RESET);
				flag = 1;
				break;
			default:
				printf(RED "Opcao invalida! Selecione novamente! \n" RESET);
				break;
		}
	};
	return 0;	
}
