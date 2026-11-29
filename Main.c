#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include "BibliotecaP2.h"

int main(void)
{
    
    Arv *Arvore = Criar_arvore();
    NoH *Vetor[M] = {NULL};
    int executando = 1;
    int opcao = 0, Id = 0, Id_Incidente = 0, gravidade = 0;
    char apelido[128];
    char resposta;
    int caractere;




    do {
        printf("\n========================================================\n");
        printf("    GERENCIADOR DE FALHAS EM EQUIPAMENTOS COMPUTACIONAIS\n");
        printf("========================================================\n");
        printf("| 1 - Cadastrar Equipamento                            |\n");
        printf("| 2 - Registrar Incidente                              |\n");
        printf("| 3 - Consultar Equipamento e Incidente                |\n");
        printf("| 4 - Listar todos os Incidentes                       |\n");
        printf("| 5 - Excluir um Incidente                             |\n");
        printf("| 6 - Excluir um Equipamento                           |\n");
        printf("| 0 - Encerrar Programa                                |\n");
        printf("========================================================\n");

        printf("Escolha uma opcao: ");
        if (scanf("%d", &opcao) != 1) {
            break;
        }

        switch (opcao) {
        case 1:
            do {
                printf("Codigo do equipamento: ");
                if (scanf("%d", &Id) != 1) {
                    executando = 0;
                    break;
                }
            } while (Id < 1000 || Id > 9999);

            if (!executando)
            {
                break;
            }

            if (procura_equipamento_Hash(Vetor, Id) != NULL) {
                printf("Equipamento ja cadastrado.\n");
                break;
            }

            while ((caractere = getchar()) != '\n' && caractere != EOF) {
                /* Descarta o restante da linha antes de ler o apelido. */
            }

            do {
                printf("Apelido (1 a 10 caracteres): ");
                if (fgets(apelido, sizeof apelido, stdin) == NULL) {
                    executando = 0;
                    break;
                }

                if (strlen(apelido) >= 1 && strlen(apelido) < 12) {
                    insercaoHash(Vetor, Id, apelido);
                    if (procura_equipamento_Hash(Vetor, Id) != NULL) {
                        printf("Equipamento cadastrado.\n");
                    } else {
                        printf("Falha ao cadastrar equipamento.\n");
                    }
                    printf("\n");
                    system("pause");
                    system("cls");
                    break;
                }
            } while (executando);

            break;

        case 2:
            do {
                printf("Codigo do equipamento: ");
                if (scanf("%d", &Id) != 1) {
                    executando = 0;
                    break;
                }
            } while (Id < 1000 || Id > 9999);

            if (!executando)
            {
                break;
            }

            do {
                printf("ID do incidente: ");
                if (scanf("%d", &Id_Incidente) != 1) {
                    executando = 0;
                    break;
                }
            } while (Id_Incidente < 10 || Id_Incidente > 99);

            if (!executando)
            {
                break;
            }

            do {
                printf("Gravidade: ");
                if (scanf("%d", &gravidade) != 1) {
                    executando = 0;
                    break;
                }
            } while (gravidade < 1 || gravidade > 3);

            if (!executando)
            {
                break;
            }

            RegistrarIncidente(Arvore, Vetor, Id, Id_Incidente, gravidade);
            printf("\n");
            system("pause");
            system("cls");
            break;

        case 3:
            do {
                printf("Codigo do equipamento: ");
                if (scanf("%d", &Id) != 1) {
                    executando = 0;
                    break;
                }
            } while (Id < 1000 || Id > 9999);

            if (!executando)
            {
                break;
            }

            ConsultarEquipamento(Arvore, Vetor, Id);
            printf("\n");
            system("pause");
            system("cls");
            break;

        case 4:
            if (ver_vazia(Arvore)) {
                printf("Nenhum incidente cadastrado.\n");
            } else {
                ImprimirCrescente(Arvore->raiz);
            }
            printf("\n");
            system("pause");
            system("cls");
            break;

        case 5:
            do {
                printf("ID do incidente: ");
                if (scanf("%d", &Id_Incidente) != 1) {
                    executando = 0;
                    break;
                }
            } while (Id_Incidente < 10 || Id_Incidente > 99);

            if (!executando)
            {
                break;
            }

            ExcluirIncidente(Arvore, Vetor, Id_Incidente);
            printf("\n");
            system("pause");
            system("cls");
            break;

        case 6: {
            do {
                printf("Codigo do equipamento: ");
                if (scanf("%d", &Id) != 1) {
                    executando = 0;
                    break;
                }
            } while (Id < 1000 || Id > 9999);

            if (!executando)
            {
                break;
            }

            NoH *equipamento = procura_equipamento_Hash(Vetor, Id);
            if (equipamento == NULL) {
                printf("Equipamento nao encontrado.\n");
                break;
            }
            remover_equipamento_Hash(Vetor, equipamento, Arvore);
            printf("Equipamento excluido.\n\n");
            system("pause");
            system("cls");
            break;
        }

        case 0:
            do {
                printf("Deseja realmente sair (S/N)? ");
                if (scanf(" %c", &resposta) != 1) {
                    executando = 0;
                    break;
                }
                if (resposta == 'S' || resposta == 's') {
                    executando = 0;
                    break;
                }
            } while (resposta != 'N' && resposta != 'n');
            break;

        default:
            printf("Opcao invalida.\n\n");
            system("pause");
            system("cls");
            break;
        }
    } while (executando);

    LiberarHash(Vetor);
    LiberarArvore(Arvore);
    printf("Programa finalizado.\n");

    return 0;
}
