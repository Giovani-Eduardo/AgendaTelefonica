#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

typedef struct {
    int id;
    char nome[31], email[31], cpf[12], data[11];
    char telefones[10][12];
    int numTel;
} Pessoa;

Pessoa agenda[MAX];
int total = 0;

// Validações
int validarNome(char *n) { return strlen(n) > 2; }
int validarTelefone(char *t) { 
    int len = strlen(t);
    if(len != 10 && len != 11) return 0;
    for(int i = 0; i < len; i++) if(!isdigit(t[i])) return 0;
    return 1;
}
int validarEmail(char *e) { 
    return strlen(e) > 10 && strchr(e, '@') && strchr(e, '.'); 
}
int validarCPF(char *c) { 
    return strlen(c) == 11 && strspn(c, "0123456789") == 11; 
}
int validarData(char *d) { 
    return strlen(d) == 10 && d[2] == '/' && d[5] == '/'; 
}

// Buscas
Pessoa* buscarPorNome(char *nome) {
    for(int i = 0; i < total; i++) 
        if(strcmp(agenda[i].nome, nome) == 0) 
            return &agenda[i];
    return NULL;
}

Pessoa* buscarPorID(int id) {
    for(int i = 0; i < total; i++) 
        if(agenda[i].id == id) 
            return &agenda[i];
    return NULL;
}

void exibirPessoa(Pessoa *p) {
    if(!p) return;
    printf("\nID: %d\nNome: %s\nEmail: %s\nCPF: %s\nData: %s\nTelefones: ",
           p->id, p->nome, p->email, p->cpf, p->data);
    for(int i = 0; i < p->numTel; i++) printf("%s ", p->telefones[i]);
    printf("\n");
}

// Cadastrar
void cadastrarPessoa() {
    if(total >= MAX) { printf("Agenda cheia!\n"); return; }
    
    Pessoa p = {0};
    p.id = total + 1;
    
    printf("\n=== CADASTRAR PESSOA ===\n");
    
    // Nome
    do {
        printf("Nome: ");
        scanf(" %30[^\n]", p.nome);
        if(!validarNome(p.nome)) 
            printf("Nome deve ter mais de 2 caracteres!\n");
        else if(buscarPorNome(p.nome)) 
            printf("Nome já existe!\n");
        else break;
    } while(1);
    
    // Data
    do {
        printf("Data (dd/mm/aaaa): ");
        scanf("%10s", p.data);
        if(!validarData(p.data)) printf("Data inválida!\n");
        else break;
    } while(1);
    
    // CPF
    do {
        printf("CPF: ");
        scanf("%11s", p.cpf);
        if(!validarCPF(p.cpf)) printf("CPF inválido!\n");
        else break;
    } while(1);
    
    // Email
    do {
        printf("Email: ");
        scanf(" %30[^\n]", p.email);
        if(!validarEmail(p.email)) printf("Email inválido!\n");
        else break;
    } while(1);
    
    // Telefones
    char op;
    do {
        if(p.numTel >= 10) { printf("Limite de telefones!\n"); break; }
        
        do {
            printf("Telefone: ");
            scanf("%11s", p.telefones[p.numTel]);
            if(!validarTelefone(p.telefones[p.numTel])) 
                printf("Telefone inválido!\n");
            else break;
        } while(1);
        
        p.numTel++;
        printf("Adicionar outro telefone? (s/n): ");
        scanf(" %c", &op);
    } while(op == 's' || op == 'S');
    
    agenda[total++] = p;
    printf("Pessoa cadastrada! ID: %d\n", p.id);
}

void cadastrarTelefone() {
    int op;
    printf("\nBuscar por: 1-Nome 2-ID: ");
    scanf("%d", &op);
    
    Pessoa *p = NULL;
    if(op == 1) {
        char nome[31];
        printf("Nome: ");
        scanf(" %30[^\n]", nome);
        p = buscarPorNome(nome);
    } else if(op == 2) {
        int id;
        printf("ID: ");
        scanf("%d", &id);
        p = buscarPorID(id);
    }
    
    if(!p) { printf("Pessoa não encontrada!\n"); return; }
    if(p->numTel >= 10) { printf("Limite de telefones!\n"); return; }
    
    do {
        printf("Telefone: ");
        scanf("%11s", p->telefones[p->numTel]);
        if(!validarTelefone(p->telefones[p->numTel])) 
            printf("Telefone inválido!\n");
        else break;
    } while(1);
    
    p->numTel++;
    printf("Telefone adicionado!\n");
}

// Editar
void editarPessoa() {
    int op;
    printf("\nBuscar por: 1-Nome 2-ID: ");
    scanf("%d", &op);
    
    Pessoa *p = NULL;
    if(op == 1) {
        char nome[31];
        printf("Nome: ");
        scanf(" %30[^\n]", nome);
        p = buscarPorNome(nome);
    } else if(op == 2) {
        int id;
        printf("ID: ");
        scanf("%d", &id);
        p = buscarPorID(id);
    }
    
    if(!p) { printf("Pessoa não encontrada!\n"); return; }
    
    printf("\nEditar: 1-Nome 2-Email 3-CPF 4-Data: ");
    scanf("%d", &op);
    
    switch(op) {
        case 1:
            do {
                printf("Novo nome: ");
                scanf(" %30[^\n]", p->nome);
                if(!validarNome(p->nome)) printf("Nome inválido!\n");
                else break;
            } while(1);
            break;
        case 2:
            do {
                printf("Novo email: ");
                scanf(" %30[^\n]", p->email);
                if(!validarEmail(p->email)) printf("Email inválido!\n");
                else break;
            } while(1);
            break;
        case 3:
            do {
                printf("Novo CPF: ");
                scanf("%11s", p->cpf);
                if(!validarCPF(p->cpf)) printf("CPF inválido!\n");
                else break;
            } while(1);
            break;
        case 4:
            do {
                printf("Nova data: ");
                scanf("%10s", p->data);
                if(!validarData(p->data)) printf("Data inválida!\n");
                else break;
            } while(1);
            break;
    }
    printf("Dado alterado!\n");
}

// Excluir
void excluirPessoa() {
    int op;
    printf("\nBuscar por: 1-Nome 2-ID: ");
    scanf("%d", &op);
    
    Pessoa *p = NULL;
    if(op == 1) {
        char nome[31];
        printf("Nome: ");
        scanf(" %30[^\n]", nome);
        p = buscarPorNome(nome);
    } else if(op == 2) {
        int id;
        printf("ID: ");
        scanf("%d", &id);
        p = buscarPorID(id);
    }
    
    if(!p) { printf("Pessoa não encontrada!\n"); return; }
    
    exibirPessoa(p);
    printf("Confirmar exclusão? (s/n): ");
    char conf;
    scanf(" %c", &conf);
    
    if(conf == 's' || conf == 'S') {
        for(int i = 0; i < total; i++) {
            if(&agenda[i] == p) {
                for(int j = i; j < total - 1; j++) 
                    agenda[j] = agenda[j + 1];
                total--;
                printf("Pessoa excluída!\n");
                return;
            }
        }
    }
}

// Consultar
void consultarPessoa() {
    int op;
    printf("\nBuscar por: 1-Nome 2-ID: ");
    scanf("%d", &op);
    
    Pessoa *p = NULL;
    if(op == 1) {
        char nome[31];
        printf("Nome: ");
        scanf(" %30[^\n]", nome);
        p = buscarPorNome(nome);
    } else if(op == 2) {
        int id;
        printf("ID: ");
        scanf("%d", &id);
        p = buscarPorID(id);
    }
    
    if(!p) { printf("Pessoa não encontrada!\n"); return; }
    exibirPessoa(p);
}

// Menu principal
int main() {
    int opcao;
    
    do {
        printf("\n=== AGENDA TELEFÔNICA ===\n");
        printf("1. Cadastrar Pessoa\n");
        printf("2. Cadastrar Telefone\n");
        printf("3. Editar Pessoa\n");
        printf("4. Excluir Pessoa\n");
        printf("5. Consultar Pessoa\n");
        printf("6. Sair\n");
        printf("Opção: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1: cadastrarPessoa(); break;
            case 2: cadastrarTelefone(); break;
            case 3: editarPessoa(); break;
            case 4: excluirPessoa(); break;
            case 5: consultarPessoa(); break;
            case 6: printf("Saindo...\n"); break;
            default: printf("Opção inválida!\n");
        }
    } while(opcao != 6);
    
    return 0;
}