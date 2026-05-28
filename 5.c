#include <stdio.h>
#include <stdlib.h>

struct NoDuplo {
    struct NoDuplo *anterior;
    int dado;
    struct NoDuplo *proximo;
};

void removerCpf(struct NoDuplo **head, int cpf_alvo) {
    struct NoDuplo *atual = *head;
    while (atual != NULL) {
        if (atual->dado == cpf_alvo) {
            if (atual->anterior != NULL) {
                atual->anterior->proximo = atual->proximo;
            } else {
                *head = atual->proximo;
            }
            
            if (atual->proximo != NULL) {
                atual->proximo->anterior = atual->anterior;
            }
            
            free(atual);
            return;
        }
        atual = atual->proximo;
    }
}

void imprimir(struct NoDuplo *head) {
    while (head != NULL) {
        printf("%d ", head->dado);
        head = head->proximo;
    }
    printf("\n");
}

int main() {
    struct NoDuplo *n1 = (struct NoDuplo *)malloc(sizeof(struct NoDuplo));
    struct NoDuplo *n2 = (struct NoDuplo *)malloc(sizeof(struct NoDuplo));
    struct NoDuplo *n3 = (struct NoDuplo *)malloc(sizeof(struct NoDuplo));

    n1->dado = 111; n1->anterior = NULL; n1->proximo = n2;
    n2->dado = 222; n2->anterior = n1; n2->proximo = n3;
    n3->dado = 333; n3->anterior = n2; n3->proximo = NULL;

    removerCpf(&n1, 222);
    imprimir(n1);

    removerCpf(&n1, 111);
    imprimir(n1);

    return 0;
}
